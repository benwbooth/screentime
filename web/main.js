// Screen Time Admin Web App — Pure ES Module UI matching crates/web/src/lib.rs & styles.css.
const TABS = [
  { id: "today", label: "Today", icon: "M12 7v5l3 2M12 3a9 9 0 1 0 0 18 9 9 0 0 0 0-18z" },
  { id: "history", label: "History", icon: "M4 20V11M10 20V5M16 20v-6M2 20h20" },
  { id: "schedules", label: "Schedules", icon: "M4 6h16M4 12h16M4 18h10M8 3v6M16 3v6" },
  { id: "machines", label: "Computers", icon: "M3 5h18v11H3zM8 20h8M12 16v4" },
  { id: "account", label: "Account", icon: "M12 12a4 4 0 1 0 0-8 4 4 0 0 0 0 8zM4 21a8 8 0 0 1 16 0" },
  { id: "settings", label: "Settings", icon: "M12 15a3 3 0 1 0 0-6 3 3 0 0 0 0 6zM19.4 15a1.65 1.65 0 0 0 .33 1.82l.06.06a2 2 0 1 1-2.83 2.83l-.06-.06a1.65 1.65 0 0 0-1.82-.33 1.65 1.65 0 0 0-1 1.51V21a2 2 0 0 1-4 0v-.09A1.65 1.65 0 0 0 9 19.4a1.65 1.65 0 0 0-1.82.33l-.06.06a2 2 0 1 1-2.83-2.83l.06-.06a1.65 1.65 0 0 0 .33-1.82 1.65 1.65 0 0 0-1.51-1H3a2 2 0 0 1 0-4h.09A1.65 1.65 0 0 0 4.6 9a1.65 1.65 0 0 0-.33-1.82l-.06-.06a2 2 0 1 1 2.83-2.83l.06.06a1.65 1.65 0 0 0 1.82.33H9a1.65 1.65 0 0 0 1-1.51V3a2 2 0 0 1 4 0v.09a1.65 1.65 0 0 0 1 1.51 1.65 1.65 0 0 0 1.82-.33l.06-.06a2 2 0 1 1 2.83 2.83l-.06.06a1.65 1.65 0 0 0-.33 1.82V9a1.65 1.65 0 0 0 1.51 1H21a2 2 0 0 1 0 4h-.09a1.65 1.65 0 0 0-1.51 1z" },
];
const WEEKDAYS = ["Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"];
const PRESETS = [15, 30, 45, 60];

const state = {
  auth: "checking",
  tab: "today",
  overview: null,
  history: null,
  toast: null,
  newClientToken: null,
  loginError: "",
};

async function api(method, path, body, extraHeaders = {}) {
  const opts = { method, credentials: "same-origin", headers: { ...extraHeaders } };
  if (body !== undefined) {
    opts.headers["Content-Type"] = "application/json";
    opts.body = JSON.stringify(body);
  }
  const res = await fetch(path, opts);
  if (res.status === 401) {
    state.auth = "signed_out";
    render();
    throw new Error("Please sign in again.");
  }
  if (!res.ok) {
    const txt = (await res.text()).trim();
    throw new Error(txt || `HTTP ${res.status}`);
  }
  if (res.status === 204) return null;
  const ct = res.headers.get("content-type") || "";
  return ct.includes("application/json") ? res.json() : res.text();
}

function showToast(msg, bad = false) {
  state.toast = { msg, bad };
  render();
  setTimeout(() => {
    if (state.toast && state.toast.msg === msg) {
      state.toast = null;
      render();
    }
  }, 3500);
}

async function refresh(background = false) {
  try {
    const hdrs = background ? { "x-screentime-background": "1" } : {};
    state.overview = await api("GET", "/api/overview", undefined, hdrs);
    state.auth = "signed_in";
    if (state.tab === "history") {
      state.history = await api("GET", "/api/history?days=14", undefined, hdrs);
    }
  } catch (e) {
    if (state.auth !== "signed_out" && !background) showToast(e.message, true);
  }
  render();
}

function fmtMins(m) {
  if (m == null) return "No limit";
  if (m < 60) return `${m}m`;
  const h = Math.floor(m / 60), r = m % 60;
  return r ? `${h}h ${r}m` : `${h}h`;
}

function decisionSummary(u) {
  const d = u.decision || {};
  if (d.Allowed) {
    const rem = d.Allowed.remaining_minutes;
    if (rem == null) return { cls: "ok", text: "No limit" };
    return { cls: rem <= 10 ? "warn" : "ok", text: `${fmtMins(rem)} left` };
  }
  const r = d.Denied ? d.Denied.reason : null;
  if (r === "Locked") return { cls: "off", text: "Locked" };
  if (r === "OutOfTime") return { cls: "off", text: "Out of time" };
  if (r && r.Downtime) return { cls: "off", text: `Downtime until ${r.Downtime.until}` };
  return { cls: "off", text: "Not allowed" };
}

function el(tag, attrs = {}, ...children) {
  const node = document.createElement(tag);
  for (const [k, v] of Object.entries(attrs)) {
    if (k === "class") node.className = v;
    else if (k.startsWith("on") && typeof v === "function") node.addEventListener(k.slice(2), v);
    else if (v !== false && v != null) node.setAttribute(k, v === true ? "" : String(v));
  }
  for (const c of children.flat()) {
    if (c == null || c === false) continue;
    node.appendChild(typeof c === "string" ? document.createTextNode(c) : c);
  }
  return node;
}

function svgIcon(d, cls = "") {
  const s = document.createElementNS("http://www.w3.org/2000/svg", "svg");
  s.setAttribute("viewBox", "0 0 24 24");
  if (cls) s.setAttribute("class", cls);
  const p = document.createElementNS("http://www.w3.org/2000/svg", "path");
  p.setAttribute("d", d);
  s.appendChild(p);
  return s;
}

function renderLogin() {
  const pwInput = el("input", { type: "password", placeholder: "Admin password", autocomplete: "current-password", required: true });
  const form = el("form", {
    class: "card login-card",
    onsubmit: async (ev) => {
      ev.preventDefault();
      state.loginError = "";
      try {
        await api("POST", "/api/login", { password: pwInput.value });
        await refresh(false);
      } catch (e) {
        state.loginError = e.message || "Wrong password.";
        render();
      }
    }
  },
    el("img", { src: "/icon.svg", alt: "", class: "logo" }),
    el("h1", {}, "Screen time"),
    pwInput,
    state.loginError ? el("p", { class: "error" }, state.loginError) : null,
    el("button", { type: "submit", class: "primary" }, "Sign in")
  );
  return el("div", { class: "login" }, form);
}

function renderToday(ov) {
  const frag = el("div", { class: "stack" });
  frag.appendChild(el("div", { class: "page-head" }, el("h1", {}, "Today"), el("p", { class: "muted small" }, ov.today || "")));

  if (ov.pending_requests && ov.pending_requests.length) {
    const reqSec = el("section", { class: "stack" }, el("h2", {}, "Requests"));
    for (const r of ov.pending_requests) {
      reqSec.appendChild(el("div", { class: "card request" },
        el("div", { class: "request-head" }, el("strong", {}, `${r.username} on ${r.host}`), r.requested_minutes ? ` asked for ${r.requested_minutes}m` : " asked for more time"),
        r.reason ? el("blockquote", {}, r.reason) : null,
        el("div", { class: "picker" },
          ...PRESETS.map(m => el("button", {
            class: `chip${r.requested_minutes === m ? " suggested" : ""}`,
            onclick: async () => { await api("POST", `/api/requests/${r.id}/resolve`, { minutes: m }); showToast(`Gave ${m}m to ${r.username}`); refresh(); }
          }, `+${m}m`)),
          el("button", {
            class: "chip no",
            onclick: async () => { await api("POST", `/api/requests/${r.id}/resolve`, { minutes: 0 }); showToast("Request denied"); refresh(); }
          }, "No")
        )
      ));
    }
    frag.appendChild(reqSec);
  }

  const grid = el("div", { class: "grid" });
  const wifiOv = ov.wifi || null;
  for (const u of (ov.users || [])) {
    const st = decisionSummary(u);
    const locked = u.locks && u.locks.length > 0;
    const routerInfo = u.wifi && wifiOv ? wifiOv.router : null;
    const routerStateText = routerInfo
      ? (routerInfo.on === true ? "Router: Wi-Fi on" : routerInfo.on === false ? "Router: Wi-Fi off" : "Router: status unknown")
      : null;
    grid.appendChild(el("div", { class: "card" },
      el("div", { class: "kid-head" },
        el("div", { class: "avatar" }, (u.name || u.username || "?")[0].toUpperCase()),
        el("div", {}, el("h3", {}, u.name || u.username), el("div", { class: `status big ${st.cls}` }, st.text))
      ),
      el("ul", { class: "facts" },
        el("li", {}, `Used ${fmtMins(u.used_today || 0)}`),
        u.bonus_today ? el("li", {}, `Bonus ${u.bonus_today > 0 ? "+" : ""}${u.bonus_today}m`) : null,
        locked ? el("li", {}, `Locked (${u.locks.join(", ")})`) : null,
        routerStateText ? el("li", {}, routerStateText) : null
      ),
      routerInfo && routerInfo.last_error ? el("p", { class: "error" }, routerInfo.last_error) : null,
      el("div", { class: "label" }, "Add time"),
      el("div", { class: "picker" },
        ...PRESETS.map(m => el("button", {
          class: "chip",
          onclick: async () => { await api("POST", `/api/users/${encodeURIComponent(u.username)}/bonus`, { minutes: m }); showToast(`Added ${m}m to ${u.name}`); refresh(); }
        }, `+${m}m`)),
        el("button", {
          class: "chip no",
          onclick: async () => { await api("POST", `/api/users/${encodeURIComponent(u.username)}/bonus`, { minutes: -15 }); showToast(`Took 15m from ${u.name}`); refresh(); }
        }, "-15m")
      ),
      el("div", { class: "picker spaced" },
        el("button", {
          class: locked ? "primary" : "danger",
          onclick: async () => {
            await api("PUT", `/api/users/${encodeURIComponent(u.username)}/lock`, { computer: null, locked: !locked });
            showToast(locked ? `Unlocked ${u.name}` : `Locked ${u.name}`);
            refresh();
          }
        }, locked ? "Unlock" : "Lock"),
        !u.wifi ? el("button", {
          class: "ghost",
          onclick: async () => {
            await api("POST", `/api/users/${encodeURIComponent(u.username)}/quick-lock`, { computer: null });
            showToast(`Sent Lock now for ${u.name}`);
            refresh();
          }
        }, "Lock now") : null
      )
    ));
  }
  frag.appendChild(grid);
  return frag;
}

function renderSchedules(ov) {
  const frag = el("div", { class: "stack" }, el("div", { class: "page-head" }, el("h1", {}, "Schedules")));
  for (const u of (ov.users || [])) {
    const inputs = WEEKDAYS.map((_, idx) => {
      const val = u.allowances && u.allowances[idx] != null ? String(u.allowances[idx]) : "";
      return el("input", { type: "number", min: "0", max: "1440", placeholder: "None", value: val, class: "minutes" });
    });
    const card = el("div", { class: "card schedule" },
      el("h3", {}, u.name || u.username),
      el("div", { class: "limits" },
        ...WEEKDAYS.map((day, idx) => el("div", { class: "limit-row" }, el("span", { class: "day" }, day), inputs[idx], el("span", { class: "muted small" }, "min")))
      ),
      el("div", { class: "save-row" },
        el("button", {
          class: "primary",
          onclick: async () => {
            const allowances = inputs.map(inp => inp.value === "" ? null : parseInt(inp.value, 10));
            await api("PUT", `/api/users/${encodeURIComponent(u.username)}/allowances`, allowances);
            showToast(`Saved schedule for ${u.name}`);
            refresh();
          }
        }, "Save limits")
      )
    );
    frag.appendChild(card);
  }
  const newName = el("input", { type: "text", placeholder: "kid username (lowercase)" });
  frag.appendChild(el("div", { class: "card add-row" },
    el("h3", {}, "Add kid"),
    el("div", { class: "row" },
      newName,
      el("button", {
        class: "primary",
        onclick: async () => {
          if (!newName.value.trim()) return;
          await api("POST", "/api/users", { username: newName.value.trim() });
          newName.value = "";
          showToast("Added kid");
          refresh();
        }
      }, "Add")
    )
  ));
  return frag;
}

function renderHistory() {
  const frag = el("div", { class: "stack" }, el("div", { class: "page-head" }, el("h1", {}, "History")));
  const kids = Array.isArray(state.history) ? state.history : [];
  const rows = [];
  for (const k of kids) {
    for (const d of (k.days || [])) {
      if (d.minutes > 0) rows.push({ day: d.day, name: k.name || k.username, minutes: d.minutes });
    }
  }
  rows.sort((a, b) => b.day.localeCompare(a.day) || a.name.localeCompare(b.name));
  if (!rows.length) {
    frag.appendChild(el("div", { class: "card" }, el("p", { class: "empty" }, "No recorded usage yet.")));
    return frag;
  }
  const list = el("div", { class: "card list" });
  for (const row of rows) {
    list.appendChild(el("div", { class: "list-row" }, el("strong", {}, `${row.day} — ${row.name}`), el("span", {}, fmtMins(row.minutes))));
  }
  frag.appendChild(list);
  return frag;
}

function renderMachines(ov) {
  const frag = el("div", { class: "stack" }, el("div", { class: "page-head" }, el("h1", {}, "Computers")));
  const list = el("div", { class: "card list" });
  const clients = ov.clients || [];
  if (!clients.length) list.appendChild(el("p", { class: "empty" }, "No computers registered yet."));
  for (const c of clients) {
    list.appendChild(el("div", { class: "computer" },
      el("div", { class: "list-row" },
        el("div", {}, el("strong", {}, c.hostname), el("div", { class: "muted small" }, c.last_seen ? `Last seen ${c.last_seen}` : "Never connected")),
        el("button", {
          class: "danger ghost",
          onclick: async () => {
            await api("DELETE", `/api/clients/${encodeURIComponent(c.hostname)}`);
            showToast(`Removed ${c.hostname}`);
            refresh();
          }
        }, "Remove")
      )
    ));
  }
  frag.appendChild(list);

  const hostInput = el("input", { type: "text", placeholder: "Hostname (e.g. kids-laptop)" });
  frag.appendChild(el("div", { class: "card add-row" },
    el("h3", {}, "Add computer"),
    el("div", { class: "row" },
      hostInput,
      el("button", {
        class: "primary",
        onclick: async () => {
          if (!hostInput.value.trim()) return;
          const res = await api("POST", "/api/clients", { hostname: hostInput.value.trim() });
          state.newClientToken = res;
          hostInput.value = "";
          refresh();
        }
      }, "Register")
    )
  ));
  if (state.newClientToken) {
    frag.appendChild(el("div", { class: "card token" },
      el("strong", {}, `Client token for ${state.newClientToken.hostname}`),
      el("code", { class: "token-value" }, state.newClientToken.token)
    ));
  }
  return frag;
}

function renderAccount() {
  const cur = el("input", { type: "password", placeholder: "Current password" });
  const nxt = el("input", { type: "password", placeholder: "New password (7+ chars)" });
  return el("div", { class: "stack" },
    el("div", { class: "page-head" }, el("h1", {}, "Account")),
    el("div", { class: "card form" },
      el("h3", {}, "Change admin password"),
      cur, nxt,
      el("div", { class: "row" },
        el("button", {
          class: "primary",
          onclick: async () => {
            await api("POST", "/api/password", { current: cur.value, new: nxt.value });
            cur.value = ""; nxt.value = "";
            showToast("Password updated");
          }
        }, "Update password"),
        el("button", {
          class: "ghost",
          onclick: async () => {
            await api("POST", "/api/logout");
            state.auth = "signed_out";
            state.overview = null;
            render();
          }
        }, "Sign out")
      )
    )
  );
}

function renderSettings(ov) {
  const w = ov.wifi || { enabled: false, router_url: "http://192.168.1.1", router_user: "admin", password_set: false, router: {} };
  const r = w.router || {};
  const en = el("input", { type: "checkbox", checked: !!w.enabled });
  const url = el("input", { type: "text", value: w.router_url || "" });
  const usr = el("input", { type: "text", value: w.router_user || "" });
  const pw = el("input", { type: "password", placeholder: w.password_set ? "Password set (leave blank to keep)" : "Router password" });
  const statusLine = r.on === true ? "Router reports Wi-Fi is ON" : r.on === false ? "Router reports Wi-Fi is OFF" : "Router state not yet checked";
  async function runTest(which, confirmMsg) {
    if (confirmMsg && !window.confirm(confirmMsg)) return;
    try {
      const out = await api("POST", "/api/wifi/test", { script: which });
      if (out && out.ok) {
        const extra = which === "status" ? (out.value === true ? " (Wi-Fi is on)" : out.value === false ? " (Wi-Fi is off)" : " (unknown)") : "";
        showToast(`Router ${which} succeeded${extra}`);
      } else {
        showToast((out && out.message) || `Router ${which} failed`, true);
      }
      refresh();
    } catch (e) {
      showToast(e.message, true);
    }
  }
  return el("div", { class: "stack" },
    el("div", { class: "page-head" }, el("h1", {}, "Settings")),
    el("div", { class: "card form" },
      el("h3", {}, "Wi-Fi router control"),
      el("p", { class: "muted small" }, statusLine),
      r.last_error ? el("p", { class: "error" }, r.last_error) : null,
      el("label", { class: "switch wide" }, en, "Enable Wi-Fi schedule enforcement"),
      el("div", { class: "label" }, "Router URL"), url,
      el("div", { class: "label" }, "Router username"), usr,
      el("div", { class: "label" }, "Router password"), pw,
      el("div", { class: "row" },
        el("button", {
          class: "primary",
          onclick: async () => {
            try {
              const payload = { enabled: en.checked, router_url: url.value, router_user: usr.value };
              if (pw.value !== "") payload.router_password = pw.value;
              await api("PUT", "/api/wifi/settings", payload);
              pw.value = "";
              showToast("Saved Wi-Fi settings");
              refresh();
            } catch (e) {
              showToast(e.message, true);
            }
          }
        }, "Save"),
        el("button", { class: "ghost", onclick: () => runTest("status", null) }, "Check router"),
        el("button", { class: "ghost", onclick: () => runTest("on", "Turn the router Wi-Fi ON now?") }, "Turn Wi-Fi on"),
        el("button", { class: "danger ghost", onclick: () => runTest("off", "Turn the router Wi-Fi OFF now?") }, "Turn Wi-Fi off")
      )
    )
  );
}

function render() {
  document.body.innerHTML = "";
  if (state.auth === "checking") {
    document.body.appendChild(el("div", { class: "splash" }, el("img", { src: "/icon.svg", class: "logo" })));
    return;
  }
  if (state.auth === "signed_out") {
    document.body.appendChild(renderLogin());
    return;
  }
  const ov = state.overview || { today: "", users: [], pending_requests: [], clients: [] };
  const pendingCount = (ov.pending_requests || []).length;
  const nav = el("nav", { class: "nav" },
    el("div", { class: "brand" }, el("img", { src: "/icon.svg", class: "logo" }), el("strong", {}, "Screen time")),
    ...TABS.map(t => el("button", {
      class: `nav-item${state.tab === t.id ? " active" : ""}`,
      onclick: async () => {
        state.tab = t.id;
        if (t.id === "history") await refresh(false);
        else render();
      }
    }, svgIcon(t.icon), el("span", {}, t.label), (t.id === "today" && pendingCount > 0) ? el("span", { class: "dot" }, String(pendingCount)) : null))
  );
  let body = null;
  if (state.tab === "today") body = renderToday(ov);
  else if (state.tab === "history") body = renderHistory();
  else if (state.tab === "schedules") body = renderSchedules(ov);
  else if (state.tab === "machines") body = renderMachines(ov);
  else if (state.tab === "account") body = renderAccount();
  else body = renderSettings(ov);

  const shell = el("div", { class: "shell" }, nav, el("main", { class: "content" }, body));
  document.body.appendChild(shell);
  if (state.toast) {
    document.body.appendChild(el("div", { class: `toast${state.toast.bad ? " bad" : ""}` }, state.toast.msg));
  }
}

refresh(false);
setInterval(() => { if (state.auth === "signed_in") refresh(true); }, 15000);
