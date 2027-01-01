//! The parent's side of Screen time for native apps (the iOS app in acorn):
//! signing in with the admin password, today's overview of each kid and the
//! Wi-Fi, answering time requests, adding or taking away time, locks and
//! Wi-Fi time, and editing downtime. The same calls and wording as the web UI
//! (crates/web), so the phone app only draws what this hands it.
//!
//! The server ends a session after a few idle minutes (auth::SESSION_IDLE),
//! so the client keeps the admin password (the app stores it in the
//! Keychain) and signs in again by itself when a session has ended. A saved
//! password the server refuses is forgotten at once, so a password changed
//! elsewhere can't run into the server's wrong-password lockout.

use chrono::NaiveDate;
use screentime_common::{Decision, DenyReason, DowntimeWindow};
use serde::Deserialize;
use std::sync::{Mutex, OnceLock};
use std::time::Duration;

#[cfg(feature = "uniffi")]
uniffi::setup_scaffolding!();

/// Where the web UI is served (the tls-proxy vhost in home-services).
pub const DEFAULT_SERVER: &str = "https://screentime.benwbooth-nixos.duckdns.org";

/// The session cookie the server sets at sign-in (the web UI's too).
pub const COOKIE: &str = "screentime_session";

/// The quick amounts offered for adding time, taking it away and answering
/// requests (0 = "No" for a request); "Custom" takes any 1–1440.
pub const PRESETS: [u32; 4] = [15, 30, 45, 60];

#[derive(Debug, thiserror::Error)]
#[cfg_attr(feature = "uniffi", derive(uniffi::Error), uniffi(flat_error))]
pub enum ScreentimeError {
    /// No saved password, or the server no longer takes it: sign in again.
    #[error("Sign in to Screen time.")]
    SignIn,
    #[error("That password isn't right.")]
    WrongPassword,
    #[error("Too many wrong passwords. Try again in a few minutes.")]
    TooManyTries,
    #[error("{message}")]
    Offline { message: String },
    #[error("{message}")]
    Failed { message: String },
}

type Result<T> = std::result::Result<T, ScreentimeError>;

fn failed(message: impl Into<String>) -> ScreentimeError {
    ScreentimeError::Failed { message: message.into() }
}

fn runtime() -> &'static tokio::runtime::Runtime {
    static RT: OnceLock<tokio::runtime::Runtime> = OnceLock::new();
    RT.get_or_init(|| {
        let _ = rustls::crypto::ring::default_provider().install_default();
        tokio::runtime::Builder::new_multi_thread()
            .worker_threads(2)
            .thread_name("screentime-parent")
            .enable_all()
            .build()
            .expect("tokio runtime")
    })
}

// ---------------------------------------------------------------------------
// What the server sends (GET /api/overview; the server's admin.rs shapes).

#[derive(Debug, Clone, Deserialize)]
struct ApiOverview {
    today: NaiveDate,
    users: Vec<ApiUser>,
    pending_requests: Vec<ApiRequest>,
    clients: Vec<ApiClient>,
    #[serde(default)]
    wifi: Option<ApiWifi>,
}

#[derive(Debug, Clone, Deserialize)]
struct ApiUser {
    username: String,
    #[serde(default)]
    wifi: bool,
    name: String,
    #[serde(default)]
    time_left: Option<u32>,
    #[serde(default)]
    bonus_today: i64,
    #[serde(default)]
    locks: Vec<String>,
    downtime: Vec<DowntimeWindow>,
    used_today: u32,
    decision: Decision,
}

#[derive(Debug, Clone, Deserialize)]
struct ApiRequest {
    id: i64,
    username: String,
    host: String,
    requested_minutes: Option<i64>,
    reason: Option<String>,
    created_at: String,
}

#[derive(Debug, Clone, Deserialize)]
struct ApiClient {
    hostname: String,
}

#[derive(Debug, Clone, Deserialize)]
struct ApiRouter {
    on: Option<bool>,
    last_error: Option<String>,
    last_error_at: Option<String>,
}

#[derive(Debug, Clone, Deserialize)]
struct ApiWifi {
    enabled: bool,
    password_set: bool,
    wanted_on: Option<bool>,
    router: ApiRouter,
}

// ---------------------------------------------------------------------------
// What the app shows.

/// How a kid's time reads: plenty, nearly out, or none / blocked.
#[derive(Debug, Clone, Copy, PartialEq, Eq)]
#[cfg_attr(feature = "uniffi", derive(uniffi::Enum))]
pub enum ScreentimeTone {
    Ok,
    Warn,
    Off,
}

/// The router side of the Wi-Fi card.
#[derive(Debug, Clone, PartialEq)]
#[cfg_attr(feature = "uniffi", derive(uniffi::Record))]
pub struct ScreentimeWifi {
    /// Wi-Fi time switches the router (paused when false).
    pub enabled: bool,
    /// The router's password is saved on the server (set up in the web UI).
    pub password_set: bool,
    /// "Router: <what went wrong>".
    pub error: Option<String>,
    /// When it went wrong (RFC 3339).
    pub error_at: Option<String>,
}

/// Days are the weekday names ("Mon", "Tue", ...) on which downtime
/// starts. Both times are local wall-clock values, without a time zone.
#[derive(Debug, Clone, PartialEq)]
#[cfg_attr(feature = "uniffi", derive(uniffi::Record))]
pub struct ScreentimeDowntime {
    pub days: Vec<String>,
    pub start: String,
    pub end: String,
}

impl From<&DowntimeWindow> for ScreentimeDowntime {
    fn from(window: &DowntimeWindow) -> Self {
        Self {
            days: window.days.iter().map(ToString::to_string).collect(),
            start: window.start.to_string(),
            end: window.end.to_string(),
        }
    }
}

impl TryFrom<ScreentimeDowntime> for DowntimeWindow {
    type Error = ScreentimeError;

    fn try_from(window: ScreentimeDowntime) -> Result<Self> {
        if window.days.is_empty() {
            return Err(failed("Each downtime needs at least one day."));
        }
        let days = window.days.iter().map(|d| d.parse()).collect::<std::result::Result<_, _>>()
            .map_err(|_| failed("Invalid day of the week."))?;
        Ok(Self {
            days,
            start: window.start.parse().map_err(|_| failed("Invalid start time."))?,
            end: window.end.parse().map_err(|_| failed("Invalid end time."))?,
        })
    }
}

/// One kid (or the built-in Wi-Fi user) today.
#[derive(Debug, Clone, PartialEq)]
#[cfg_attr(feature = "uniffi", derive(uniffi::Record))]
pub struct ScreentimeKid {
    pub username: String,
    pub name: String,
    /// For the avatar.
    pub initial: String,
    /// The headline: "45 min left", "No time left", "No daily limit".
    pub left: String,
    pub tone: ScreentimeTone,
    /// Allowed on right now (not out of time, in downtime or locked).
    pub allowed: bool,
    /// Lines under it: what's stopping them, partial locks, time used,
    /// what the router is doing.
    pub details: Vec<String>,
    /// Kept locked on every computer (for the Wi-Fi: locked off).
    pub locked_all: bool,
    /// The computers it's kept locked on (when not all).
    pub locked_on: Vec<String>,
    pub downtime: Vec<ScreentimeDowntime>,
    pub used_today: u32,
    /// Time added (positive) or taken away (negative) today.
    pub bonus_today: i64,
    /// Set for the Wi-Fi user.
    pub wifi: Option<ScreentimeWifi>,
}

/// A kid asking for more time.
#[derive(Debug, Clone, PartialEq)]
#[cfg_attr(feature = "uniffi", derive(uniffi::Record))]
pub struct ScreentimeRequest {
    pub id: i64,
    pub username: String,
    pub name: String,
    pub host: String,
    pub requested_minutes: Option<u32>,
    /// "wants 30 min more" / "wants more time".
    pub asked: String,
    pub reason: Option<String>,
    /// RFC 3339.
    pub created_at: String,
    /// For a notification: "Ryan wants 30 min more".
    pub title: String,
    /// For a notification: the reason, or which computer.
    pub body: String,
}

#[derive(Debug, Clone, PartialEq)]
#[cfg_attr(feature = "uniffi", derive(uniffi::Record))]
pub struct ScreentimeOverview {
    /// The server's today (YYYY-MM-DD).
    pub today: String,
    pub requests: Vec<ScreentimeRequest>,
    /// The kids (not the Wi-Fi).
    pub kids: Vec<ScreentimeKid>,
    /// The Wi-Fi user, when the server has one.
    pub wifi: Option<ScreentimeKid>,
    /// Computers' hostnames, for per-computer locks.
    pub computers: Vec<String>,
}

/// "45 min", "1 h", "1 h 30 min" (as the web UI writes it).
#[cfg_attr(feature = "uniffi", uniffi::export)]
pub fn screentime_minutes(minutes: u32) -> String {
    match (minutes / 60, minutes % 60) {
        (0, m) => format!("{m} min"),
        (h, 0) => format!("{h} h"),
        (h, m) => format!("{h} h {m} min"),
    }
}

/// The quick amounts (15, 30, 45, 60).
#[cfg_attr(feature = "uniffi", uniffi::export)]
pub fn screentime_presets() -> Vec<u32> {
    PRESETS.to_vec()
}

/// A typed custom amount, if it's one the server takes (1–1440 minutes).
#[cfg_attr(feature = "uniffi", uniffi::export)]
pub fn screentime_custom_minutes(text: String) -> Option<u32> {
    text.trim().parse::<u32>().ok().filter(|m| (1..=1440).contains(m))
}

/// The server's address from whatever was typed ("" = the default one).
#[cfg_attr(feature = "uniffi", uniffi::export)]
pub fn screentime_server(server: String) -> String {
    let s = server.trim().trim_end_matches('/');
    if s.is_empty() {
        DEFAULT_SERVER.to_string()
    } else if s.contains("://") {
        s.to_string()
    } else {
        format!("https://{s}")
    }
}

/// What's stopping them, in words (the web UI's status line).
fn blocked_text(decision: &Decision, today: NaiveDate) -> Option<String> {
    match decision {
        Decision::Allowed { .. } | Decision::Denied { reason: DenyReason::OutOfTime } => None,
        Decision::Denied { reason: DenyReason::Downtime { until } } => {
            let when = if until.date() == today {
                until.format("%-I:%M %p").to_string()
            } else {
                until.format("%a %-I:%M %p").to_string()
            };
            Some(format!("Downtime until {when}"))
        }
        Decision::Denied { reason: DenyReason::NoPolicy } => Some("Not set up".into()),
        Decision::Denied { reason: DenyReason::Locked } => Some("Locked".into()),
    }
}

fn kid(u: &ApiUser, today: NaiveDate, wifi: Option<&ApiWifi>) -> ScreentimeKid {
    let (left, tone) = match u.time_left {
        Some(0) => ("No time left".to_string(), ScreentimeTone::Off),
        Some(m) => (format!("{} left", screentime_minutes(m)), if m <= 10 { ScreentimeTone::Warn } else { ScreentimeTone::Ok }),
        None => ("No daily limit".to_string(), ScreentimeTone::Ok),
    };
    let locked_all = u.locks.iter().any(|l| l == "*");
    let mut details = vec![blocked_text(&u.decision, today)];
    if wifi.is_none() && !u.locks.is_empty() && !locked_all {
        details.push(Some(format!("Locked on {}", u.locks.join(", "))));
    }
    details.push(Some(if wifi.is_some() {
        format!("On for {} today", screentime_minutes(u.used_today))
    } else {
        format!("Used {} today", screentime_minutes(u.used_today))
    }));
    let wifi_state = wifi.map(|w| {
        details.push(match w.router.on {
            Some(true) => Some("Wi-Fi is on".into()),
            Some(false) => Some("Wi-Fi is off".into()),
            None if w.enabled && w.router.last_error.is_some() => Some("Wi-Fi state unknown".into()),
            None if w.enabled => Some("Checking the router\u{2026}".into()),
            None => None,
        });
        details.push(match (w.wanted_on, w.router.on) {
            (Some(want), Some(now)) if now != want && w.router.last_error.is_none() => {
                Some(format!("Turning Wi-Fi {}\u{2026}", if want { "on" } else { "off" }))
            }
            _ => None,
        });
        details.push(if !w.password_set {
            Some("Not switching the router yet: set it up in the web UI's Settings".into())
        } else if !w.enabled {
            Some("Paused: not switching the Wi-Fi".into())
        } else {
            None
        });
        ScreentimeWifi {
            enabled: w.enabled,
            password_set: w.password_set,
            error: w.router.last_error.as_ref().map(|e| format!("Router: {e}")),
            error_at: w.router.last_error_at.clone(),
        }
    });
    ScreentimeKid {
        username: u.username.clone(),
        name: if wifi.is_some() { "Wi-Fi".into() } else { u.name.clone() },
        initial: u.name.chars().next().unwrap_or('?').to_uppercase().to_string(),
        left,
        tone,
        allowed: matches!(u.decision, Decision::Allowed { .. }),
        details: details.into_iter().flatten().collect(),
        locked_all,
        locked_on: if locked_all { Vec::new() } else { u.locks.clone() },
        downtime: u.downtime.iter().map(ScreentimeDowntime::from).collect(),
        used_today: u.used_today,
        bonus_today: u.bonus_today,
        wifi: wifi_state,
    }
}

fn overview_from(o: ApiOverview) -> ScreentimeOverview {
    let name_of = |username: &str| {
        o.users.iter().find(|u| u.username == username).map(|u| u.name.clone()).unwrap_or_else(|| username.to_string())
    };
    let requests = o
        .pending_requests
        .iter()
        .map(|r| {
            let name = name_of(&r.username);
            let minutes = r.requested_minutes.and_then(|m| u32::try_from(m).ok()).filter(|m| *m > 0);
            let asked = match minutes {
                Some(m) => format!("wants {} more", screentime_minutes(m)),
                None => "wants more time".into(),
            };
            let reason = r.reason.clone().filter(|s| !s.trim().is_empty());
            ScreentimeRequest {
                id: r.id,
                username: r.username.clone(),
                title: format!("{name} {asked}"),
                body: match &reason {
                    Some(reason) => format!("\u{201C}{reason}\u{201D} on {}", r.host),
                    None => format!("On {}", r.host),
                },
                name,
                host: r.host.clone(),
                requested_minutes: minutes,
                asked,
                reason,
                created_at: r.created_at.clone(),
            }
        })
        .collect();
    let kids = o.users.iter().filter(|u| !u.wifi).map(|u| kid(u, o.today, None)).collect();
    let wifi = o.users.iter().find(|u| u.wifi).zip(o.wifi.as_ref()).map(|(u, w)| kid(u, o.today, Some(w)));
    ScreentimeOverview {
        today: o.today.to_string(),
        requests,
        kids,
        wifi,
        computers: o.clients.into_iter().map(|c| c.hostname).collect(),
    }
}

/// Why a request didn't get through, in words (reqwest's top line says
/// nothing; the cause underneath does).
fn offline_message(e: &reqwest::Error) -> String {
    let mut causes = Vec::new();
    let mut src: Option<&dyn std::error::Error> = std::error::Error::source(e);
    while let Some(s) = src {
        let t = s.to_string();
        if !t.is_empty() && !causes.contains(&t) {
            causes.push(t);
        }
        src = s.source();
    }
    let why = causes.last().cloned().unwrap_or_else(|| e.to_string());
    let hint = if e.is_timeout() || e.is_connect() { " Screen time only answers on your home Wi-Fi or VPN." } else { "" };
    format!("Can't reach the server: {why}.{hint}")
}

/// A server's error reply in words.
fn plain_error(status: u16, body: &str) -> String {
    let body = body.trim();
    let text = if body.is_empty() || body.len() > 300 || body.starts_with('<') {
        match status {
            404 => "Not found.".to_string(),
            409 => "Already answered.".to_string(),
            _ => format!("The server answered {status}."),
        }
    } else {
        body.to_string()
    };
    let mut c = text.chars();
    match c.next() {
        Some(f) => {
            let t = f.to_uppercase().collect::<String>() + c.as_str();
            if t.ends_with(['.', '!', '?']) { t } else { t + "." }
        }
        None => text,
    }
}

/// The Screen time server and this phone's session on it.
#[cfg_attr(feature = "uniffi", derive(uniffi::Object))]
pub struct ScreentimeClient {
    server: String,
    /// The admin password, for signing in again when a session ends.
    password: Mutex<String>,
    token: Mutex<String>,
    /// One sign-in at a time (parallel calls whose session ended share it).
    signing_in: tokio::sync::Mutex<()>,
    http: reqwest::Client,
}

#[cfg_attr(feature = "uniffi", uniffi::export)]
impl ScreentimeClient {
    /// `password` is the saved admin password ("" none).
    #[cfg_attr(feature = "uniffi", uniffi::constructor)]
    pub fn new(server: String, password: String) -> Self {
        let _ = rustls::crypto::ring::default_provider().install_default();
        let http = reqwest::Client::builder()
            .connect_timeout(Duration::from_secs(8))
            .timeout(Duration::from_secs(30))
            .user_agent(concat!("screentime-ios/", env!("CARGO_PKG_VERSION")))
            .build()
            .expect("http client");
        ScreentimeClient {
            server: screentime_server(server),
            password: Mutex::new(password),
            token: Mutex::new(String::new()),
            signing_in: tokio::sync::Mutex::new(()),
            http,
        }
    }

    pub fn server(&self) -> String {
        self.server.clone()
    }

    /// A password is kept (signed in, as far as this phone knows).
    pub fn has_password(&self) -> bool {
        !self.password.lock().unwrap().is_empty()
    }

    /// The kept password (to save in the Keychain after `login`), "" none.
    pub fn password(&self) -> String {
        self.password.lock().unwrap().clone()
    }

    /// Signs in with the admin password and keeps it for later sign-ins.
    pub async fn login(&self, password: String) -> Result<()> {
        let _one = self.signing_in.lock().await;
        let token = self.sign_in(&password).await?;
        *self.token.lock().unwrap() = token;
        *self.password.lock().unwrap() = password;
        Ok(())
    }

    /// Ends the session on the server and forgets the password here.
    pub async fn sign_out(&self) {
        if !self.token.lock().unwrap().is_empty() {
            let _ = self.send("POST", "/api/logout", Some(serde_json::json!({}))).await;
        }
        self.token.lock().unwrap().clear();
        self.password.lock().unwrap().clear();
    }

    /// Today: requests, each kid, the Wi-Fi, the computers.
    pub async fn overview(&self) -> Result<ScreentimeOverview> {
        let text = self.call("GET", "/api/overview", None).await?;
        let o: ApiOverview = serde_json::from_str(&text).map_err(|e| failed(format!("Unexpected reply from the server ({e}).")))?;
        Ok(overview_from(o))
    }

    /// Answers a request: 0 says no, otherwise gives that many minutes.
    /// Returns what was done, in words.
    pub async fn answer_request(&self, id: i64, name: String, minutes: u32) -> Result<String> {
        self.call("POST", &format!("/api/requests/{id}/resolve"), Some(serde_json::json!({ "minutes": minutes }))).await?;
        Ok(if minutes == 0 { format!("Said no to {name}") } else { format!("Gave {name} {} more", screentime_minutes(minutes)) })
    }

    /// Adds time for today (positive) or takes it away (negative).
    pub async fn adjust_time(&self, username: String, name: String, minutes: i64) -> Result<String> {
        if minutes == 0 {
            return Err(failed("Pick an amount."));
        }
        self.call("POST", &format!("/api/users/{}/bonus", path_part(&username)), Some(serde_json::json!({ "minutes": minutes }))).await?;
        Ok(if minutes > 0 {
            format!("Added {} for {name}", screentime_minutes(minutes as u32))
        } else {
            format!("Took {} away from {name}", screentime_minutes(minutes.unsigned_abs().min(u32::MAX as u64) as u32))
        })
    }

    /// Replaces only this user's downtime. An empty list clears it.
    pub async fn set_downtime(&self, username: String, windows: Vec<ScreentimeDowntime>) -> Result<String> {
        if windows.len() > 50 {
            return Err(failed("You can set up to 50 downtime windows."));
        }
        let windows = windows.into_iter().map(DowntimeWindow::try_from).collect::<Result<Vec<_>>>()?;
        self.call("PUT", &format!("/api/users/{}/downtime", path_part(&username)), Some(serde_json::json!(windows))).await?;
        Ok("Downtime saved".into())
    }

    /// Keeps a kid locked (or unlocks them) on one computer, or on all of
    /// them with none. For the Wi-Fi user, locked means the Wi-Fi is off.
    pub async fn set_lock(&self, username: String, name: String, computer: Option<String>, locked: bool, wifi: bool) -> Result<String> {
        self.call(
            "PUT",
            &format!("/api/users/{}/lock", path_part(&username)),
            Some(serde_json::json!({ "computer": computer, "locked": locked })),
        )
        .await?;
        let where_ = computer.unwrap_or_else(|| if wifi { "the router".into() } else { "all computers".into() });
        Ok(if locked { format!("Locked {name} on {where_}") } else { format!("Unlocked {name} on {where_}") })
    }

    /// Locks the kid's screen once (they can sign back in as usual).
    pub async fn quick_lock(&self, username: String, name: String, computer: Option<String>) -> Result<String> {
        self.call(
            "POST",
            &format!("/api/users/{}/quick-lock", path_part(&username)),
            Some(serde_json::json!({ "computer": computer })),
        )
        .await?;
        let where_ = computer.unwrap_or_else(|| "all computers".into());
        Ok(format!("Locked {name}'s screen on {where_} (once)"))
    }

    /// Starts or pauses Wi-Fi time (whether the server switches the router).
    pub async fn set_wifi_time(&self, enabled: bool) -> Result<String> {
        self.call("PUT", "/api/wifi/settings", Some(serde_json::json!({ "enabled": enabled }))).await?;
        Ok(if enabled { "Wi-Fi time is on".into() } else { "Wi-Fi time is paused".into() })
    }
}

/// A username in a URL path (they're plain names; anything else escaped).
fn path_part(s: &str) -> String {
    s.bytes()
        .map(|b| match b {
            b'A'..=b'Z' | b'a'..=b'z' | b'0'..=b'9' | b'-' | b'_' | b'.' | b'~' => (b as char).to_string(),
            _ => format!("%{b:02X}"),
        })
        .collect()
}

impl ScreentimeClient {
    /// An API call with the session, signing in again (once) with the saved
    /// password when there's no session or it ended.
    async fn call(&self, method: &str, path: &str, body: Option<serde_json::Value>) -> Result<String> {
        let mut token = self.token.lock().unwrap().clone();
        if token.is_empty() {
            token = self.sign_in_saved(&token).await?;
        }
        let (mut status, mut text) = self.send(method, path, body.clone()).await?;
        if status == 401 {
            self.sign_in_saved(&token).await?;
            (status, text) = self.send(method, path, body).await?;
        }
        match status {
            200..=299 => Ok(text),
            401 => Err(ScreentimeError::SignIn),
            429 => Err(ScreentimeError::TooManyTries),
            _ => Err(failed(plain_error(status, &text))),
        }
    }

    /// Signs in with the saved password unless another call already did
    /// since `stale` stopped working. A password the server refuses is
    /// forgotten (ScreentimeError::SignIn: the app asks for it again).
    async fn sign_in_saved(&self, stale: &str) -> Result<String> {
        let _one = self.signing_in.lock().await;
        let current = self.token.lock().unwrap().clone();
        if !current.is_empty() && current != stale {
            return Ok(current);
        }
        let password = self.password.lock().unwrap().clone();
        if password.is_empty() {
            return Err(ScreentimeError::SignIn);
        }
        match self.sign_in(&password).await {
            Ok(token) => {
                *self.token.lock().unwrap() = token.clone();
                Ok(token)
            }
            Err(ScreentimeError::WrongPassword) => {
                self.password.lock().unwrap().clear();
                self.token.lock().unwrap().clear();
                Err(ScreentimeError::SignIn)
            }
            Err(e) => Err(e),
        }
    }

    /// POST /api/login: the new session's token.
    async fn sign_in(&self, password: &str) -> Result<String> {
        if password.is_empty() {
            return Err(ScreentimeError::WrongPassword);
        }
        let url = format!("{}/api/login", self.server);
        let req = self.http.post(&url).json(&serde_json::json!({ "password": password }));
        let fut = async move {
            let resp = req.send().await.map_err(|e| ScreentimeError::Offline { message: offline_message(&e) })?;
            let status = resp.status().as_u16();
            let cookie = session_cookie(resp.headers());
            let text = resp.text().await.unwrap_or_default();
            match status {
                200..=299 => cookie.ok_or_else(|| failed("The server didn't start a session.")),
                401 => Err(ScreentimeError::WrongPassword),
                429 => Err(ScreentimeError::TooManyTries),
                503 => Err(failed("No admin password has been set on the server yet.")),
                _ => Err(failed(plain_error(status, &text))),
            }
        };
        runtime().spawn(fut).await.map_err(|e| failed(e.to_string()))?
    }

    async fn send(&self, method: &str, path: &str, body: Option<serde_json::Value>) -> Result<(u16, String)> {
        let url = format!("{}{path}", self.server);
        let method = reqwest::Method::from_bytes(method.as_bytes()).map_err(|e| failed(e.to_string()))?;
        let token = self.token.lock().unwrap().clone();
        let mut req = self.http.request(method, &url);
        if !token.is_empty() {
            req = req.header("Cookie", format!("{COOKIE}={token}"));
        }
        if let Some(b) = body {
            req = req.json(&b);
        }
        let fut = async move {
            let resp = req.send().await.map_err(|e| ScreentimeError::Offline { message: offline_message(&e) })?;
            let status = resp.status().as_u16();
            let text = resp.text().await.unwrap_or_default();
            Ok((status, text))
        };
        runtime().spawn(fut).await.map_err(|e| failed(e.to_string()))?
    }
}

fn session_cookie(headers: &reqwest::header::HeaderMap) -> Option<String> {
    headers
        .get_all(reqwest::header::SET_COOKIE)
        .iter()
        .filter_map(|v| v.to_str().ok())
        .find_map(|c| c.split(';').next()?.trim().strip_prefix(&format!("{COOKIE}=")).map(str::to_string))
        .filter(|t| !t.is_empty())
}

#[cfg(test)]
mod tests {
    use super::*;

    const SAMPLE: &str = r#"{
        "today": "2026-12-02",
        "users": [
            {"username": "ryan", "wifi": false, "name": "Ryan", "allowances": [0,0,0,0,0,0,0], "downtime": [],
             "bonus_today": 30, "locks": ["Ryan-PC"], "usage_today": [], "used_today": 25, "time_left": 5,
             "decision": {"decision": "allowed", "remaining_minutes": 5}},
            {"username": "chloe", "wifi": false, "name": "Chloe", "allowances": [null,null,null,null,null,null,null], "downtime": [],
             "bonus_today": 0, "locks": [], "usage_today": [], "used_today": 0, "time_left": null,
             "decision": {"decision": "denied", "reason": {"kind": "downtime", "until": "2026-12-02T07:00:00"}}},
            {"username": "wifi", "wifi": true, "name": "Wi-Fi", "allowances": [60,60,60,60,60,60,60], "downtime": [],
             "bonus_today": 0, "locks": ["*"], "usage_today": [], "used_today": 61, "time_left": 0,
             "decision": {"decision": "denied", "reason": {"kind": "locked"}}}
        ],
        "pending_requests": [
            {"id": 7, "username": "ryan", "host": "Ryan-PC", "requested_minutes": 30, "reason": "homework",
             "status": "pending", "granted_minutes": null, "created_at": "2026-12-02T18:00:00+00:00", "resolved_at": null}
        ],
        "clients": [{"hostname": "Ryan-PC", "last_seen": null, "accounts": []}, {"hostname": "Chloe-PC", "last_seen": null}],
        "wifi": {"username": "wifi", "enabled": true, "password_set": true, "router_url": "http://192.168.1.1",
                 "router_user": "admin", "wanted_on": false, "router": {"on": false, "last_changed_at": null,
                 "last_error": null, "last_error_at": null}, "custom_scripts": []}
    }"#;

    #[test]
    fn overview_reads_like_the_web_ui() {
        let o = overview_from(serde_json::from_str(SAMPLE).unwrap());
        assert_eq!(o.computers, ["Ryan-PC", "Chloe-PC"]);
        let ryan = &o.kids[0];
        assert_eq!((ryan.left.as_str(), ryan.tone), ("5 min left", ScreentimeTone::Warn));
        assert_eq!(ryan.details, ["Locked on Ryan-PC", "Used 25 min today"]);
        assert!(!ryan.locked_all && ryan.locked_on == ["Ryan-PC"]);
        let chloe = &o.kids[1];
        assert_eq!(chloe.left, "No daily limit");
        assert_eq!(chloe.details[0], "Downtime until 7:00 AM");
        let wifi = o.wifi.as_ref().unwrap();
        assert!(wifi.locked_all && wifi.wifi.is_some() && !wifi.allowed && ryan.allowed);
        assert_eq!(wifi.left, "No time left");
        assert!(wifi.details.contains(&"Wi-Fi is off".to_string()));
        assert!(wifi.details.contains(&"On for 1 h 1 min today".to_string()));
        let r = &o.requests[0];
        assert_eq!(r.title, "Ryan wants 30 min more");
        assert_eq!(r.body, "\u{201C}homework\u{201D} on Ryan-PC");
    }

    #[test]
    fn downtime_round_trips_for_kids_and_wifi() {
        let mut sample: serde_json::Value = serde_json::from_str(SAMPLE).unwrap();
        let windows = serde_json::json!([
            {"days": ["Mon", "Sun"], "start": "21:15:00", "end": "07:00:00"},
            {"days": ["Wed"], "start": "12:00:00", "end": "12:00:00"}
        ]);
        sample["users"][0]["downtime"] = windows.clone();
        sample["users"][2]["downtime"] = windows.clone();
        let o = overview_from(serde_json::from_value(sample).unwrap());
        assert!(o.kids[1].downtime.is_empty());
        assert_eq!(o.kids[0].downtime[0].days, ["Mon", "Sun"]);
        assert_eq!(o.kids[0].downtime[0].start, "21:15:00");
        assert_eq!(o.kids[0].downtime, o.wifi.unwrap().downtime);
        let saved = o.kids[0].downtime.clone().into_iter().map(DowntimeWindow::try_from).collect::<Result<Vec<_>>>().unwrap();
        assert_eq!(serde_json::json!(saved), windows);
    }

    #[tokio::test]
    async fn invalid_downtime_fails_before_login() {
        let client = ScreentimeClient::new("http://127.0.0.1".into(), String::new());
        let window = ScreentimeDowntime { days: vec!["Sun".into()], start: "21:00:00".into(), end: "07:00:00".into() };
        for windows in [
            vec![ScreentimeDowntime { days: vec![], ..window.clone() }],
            vec![ScreentimeDowntime { days: vec!["bad".into()], ..window.clone() }],
            vec![ScreentimeDowntime { start: "25:00:00".into(), ..window.clone() }],
            vec![ScreentimeDowntime { end: "07:61:00".into(), ..window.clone() }],
            vec![window; 51],
        ] {
            assert!(matches!(client.set_downtime("kid".into(), windows).await, Err(ScreentimeError::Failed { .. })));
        }
        assert!(matches!(client.set_downtime("kid".into(), vec![]).await, Err(ScreentimeError::SignIn)));
    }

    #[test]
    fn minutes_and_amounts() {
        assert_eq!(screentime_minutes(45), "45 min");
        assert_eq!(screentime_minutes(60), "1 h");
        assert_eq!(screentime_minutes(90), "1 h 30 min");
        assert_eq!(screentime_custom_minutes(" 20 ".into()), Some(20));
        assert_eq!(screentime_custom_minutes("0".into()), None);
        assert_eq!(screentime_custom_minutes("1441".into()), None);
    }

    #[test]
    fn servers_and_errors() {
        assert_eq!(screentime_server("".into()), DEFAULT_SERVER);
        assert_eq!(screentime_server("st.example.org/".into()), "https://st.example.org");
        assert_eq!(plain_error(409, "already answered"), "Already answered.");
        assert_eq!(plain_error(404, ""), "Not found.");
    }
}
