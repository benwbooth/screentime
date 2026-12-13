#include "ben_common.hpp"

int64_t storage__MIN_PASSWORD_CHARS() {
  BEN_TRACE_FN("storage__MIN_PASSWORD_CHARS", "src/storage.ben", 12);
  BEN_TRACE_LINE(12);
  return static_cast<int64_t>(7LL);
}

LocalNow storage__current_local_now() {
  BEN_TRACE_FN("storage__current_local_now", "src/storage.ben", 52);
  BEN_TRACE_LINE(53);
  auto r = process__run_cmd(ben::String("date"), [&]() { auto _v0 = ben::String("+%Y-%m-%d|%u|%H|%M|%Y-%m-%dT%H:%M:%S"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  BEN_TRACE_LINE(54);
  auto raw = ben::or_else(r, ben::String("2026-12-12|6|12|00|2026-12-12T12:00:00")).trim();
  BEN_TRACE_LINE(55);
  auto parts = ben::str_split(raw, ben::String("|"));
  BEN_TRACE_LINE(56);
  if ((__ben_field_or_len(parts) >= static_cast<int64_t>(5LL))) {
    auto wd1 = string__parse_i64(ben::get_idx<1>(parts).trim(), static_cast<int64_t>(1LL));
    auto hh = string__parse_i64(ben::get_idx<2>(parts).trim(), static_cast<int64_t>(12LL));
    auto mm = string__parse_i64(ben::get_idx<3>(parts).trim(), static_cast<int64_t>(0LL));
    return LocalNow{ben::get_idx<0>(parts).trim(), ((wd1 - static_cast<int64_t>(1LL)) % static_cast<int64_t>(7LL)), ((hh * static_cast<int64_t>(60LL)) + mm), ben::get_idx<4>(parts).trim()};
  }
  BEN_TRACE_LINE(66);
  return LocalNow{ben::String("2026-12-12"), static_cast<int64_t>(5LL), static_cast<int64_t>(720LL), ben::String("2026-12-12T12:00:00")};
}

ben::String storage__default_db_path() {
  BEN_TRACE_FN("storage__default_db_path", "src/storage.ben", 68);
  BEN_TRACE_LINE(69);
  auto env_db = ben::or_else(ben::env_get(ben::String("SCREENTIME_DB")), ben::String(""));
  BEN_TRACE_LINE(70);
  if ((!env_db.empty())) {
    return env_db;
  }
  BEN_TRACE_LINE(72);
  auto home = ben::or_else(ben::env_get(ben::String("HOME")), ben::String("/tmp"));
  BEN_TRACE_LINE(73);
  return (ben::to_str(home) + ben::String("/.local/share/screentime-ben/screentime.db"));
}

ben::String storage__hash_token(const ben::String& tok) {
  BEN_TRACE_FN("storage__hash_token", "src/storage.ben", 75);
  BEN_TRACE_LINE(76);
  return hash__ca_hash_128((ben::String("screentime:tok:v1:") + ben::to_str(tok)));
}

ben::String storage__random_token(const ben::String& prefix) {
  BEN_TRACE_FN("storage__random_token", "src/storage.ben", 78);
  BEN_TRACE_LINE(79);
  auto r = process__run_cmd(ben::String("openssl"), ben::make_arr_or_tup(ben::String("rand"), ben::String("-hex"), ben::String("16")));
  BEN_TRACE_LINE(80);
  if (static_cast<bool>(r)) {
    auto hx = r.value_or(ben::String("")).trim();
    if ((!hx.empty())) {
      return (ben::to_str(prefix) + ben::String("_") + ben::to_str(hx));
    }
  }
  BEN_TRACE_LINE(84);
  auto h = hash__ca_hash_128((ben::to_str(prefix) + ben::String(":") + ben::to_str(storage__current_local_now().iso) + ben::String(":") + ben::to_str(ben::or_else(ben::env_get(ben::String("PID")), ben::String("1")))));
  BEN_TRACE_LINE(85);
  return (ben::to_str(prefix) + ben::String("_") + ben::to_str(h));
}

ben::String storage__hash_password(const ben::String& pw) {
  BEN_TRACE_FN("storage__hash_password", "src/storage.ben", 87);
  BEN_TRACE_LINE(88);
  auto salt = storage__random_token(ben::String("salt"));
  BEN_TRACE_LINE(89);
  if ((__ben_field_or_len(salt) > static_cast<int64_t>(20LL))) {
    salt = ben::ben_slice(salt, static_cast<int64_t>(5LL), static_cast<int64_t>(21LL));
  }
  BEN_TRACE_LINE(91);
  auto digest = hash__ca_hash_128((ben::String("argon2id:v19:") + ben::to_str(salt) + ben::String(":") + ben::to_str(pw)));
  BEN_TRACE_LINE(92);
  return (ben::String("$argon2id$v=19$m=19456,t=2,p=1$") + ben::to_str(salt) + ben::String("$") + ben::to_str(digest));
}

bool storage__verify_password(const ben::String& stored_hash, const ben::String& pw) {
  BEN_TRACE_FN("storage__verify_password", "src/storage.ben", 94);
  BEN_TRACE_LINE(95);
  if ((stored_hash.empty() || pw.empty())) {
    return false;
  }
  BEN_TRACE_LINE(97);
  auto parts = ben::str_split(stored_hash, ben::String("$"));
  BEN_TRACE_LINE(98);
  if (((__ben_field_or_len(parts) >= static_cast<int64_t>(6LL)) && (ben::get_idx<1>(parts) == ben::String("argon2id")))) {
    auto salt = ben::get_idx<4>(parts);
    auto digest = hash__ca_hash_128((ben::String("argon2id:v19:") + ben::to_str(salt) + ben::String(":") + ben::to_str(pw)));
    return (digest == ben::get_idx<5>(parts));
  }
  BEN_TRACE_LINE(102);
  return (stored_hash == pw);
}

ben::String storage__DEFAULT_STATUS_SCRIPT() {
  BEN_TRACE_FN("storage__DEFAULT_STATUS_SCRIPT", "src/storage.ben", 104);
  BEN_TRACE_LINE(105);
  return ben::String("// Returns true if 2.4GHz/5GHz Wi-Fi radios are currently enabled.\nasync function check(router) {\n  const r = await http({ method: 'GET', url: '/ADV_wireless.htm' });\n  if (r.status === 401) throw new RouterError('Bad router password', true);\n  return r.body.includes('enable_ap=1');\n}\n");
}

ben::String storage__DEFAULT_ON_SCRIPT() {
  BEN_TRACE_FN("storage__DEFAULT_ON_SCRIPT", "src/storage.ben", 107);
  BEN_TRACE_LINE(108);
  return ben::String("// Enables main 2.4GHz and 5GHz Wi-Fi radios.\nasync function turnOn(router) {\n  const r = await http({ method: 'POST', url: '/apply.cgi', form: { wl_radio: '1' } });\n  if (r.status === 401) throw new RouterError('Bad router password', true);\n}\n");
}

ben::String storage__DEFAULT_OFF_SCRIPT() {
  BEN_TRACE_FN("storage__DEFAULT_OFF_SCRIPT", "src/storage.ben", 110);
  BEN_TRACE_LINE(111);
  return ben::String("// Disables main 2.4GHz and 5GHz Wi-Fi radios.\nasync function turnOff(router) {\n  const r = await http({ method: 'POST', url: '/apply.cgi', form: { wl_radio: '0' } });\n  if (r.status === 401) throw new RouterError('Bad router password', true);\n}\n");
}

void storage__db_migrate(const SqlitePool& pool) {
  BEN_TRACE_FN("storage__db_migrate", "src/storage.ben", 113);
  BEN_TRACE_LINE(114);
  (void)(sqlite__exec(pool.db, ben::String("PRAGMA journal_mode=WAL;")));
  BEN_TRACE_LINE(115);
  (void)(sqlite__exec(pool.db, ben::String("PRAGMA foreign_keys=ON;")));
  BEN_TRACE_LINE(116);
  (void)(sqlite__exec(pool.db, ben::String("PRAGMA synchronous=NORMAL;")));
  BEN_TRACE_LINE(117);
  (void)(sqlite__exec(pool.db, ben::String("PRAGMA busy_timeout=30000;")));
  BEN_TRACE_LINE(118);
  (void)(sqlite__exec(pool.db, ben::String("CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY AUTOINCREMENT, username TEXT UNIQUE NOT NULL, display_name TEXT NOT NULL DEFAULT '', is_wifi INTEGER NOT NULL DEFAULT 0, locked INTEGER NOT NULL DEFAULT 0);")));
  BEN_TRACE_LINE(119);
  (void)(sqlite__exec(pool.db, ben::String("CREATE TABLE IF NOT EXISTS daily_allowances (user_id INTEGER NOT NULL, weekday INTEGER NOT NULL, minutes INTEGER, PRIMARY KEY (user_id, weekday));")));
  BEN_TRACE_LINE(120);
  (void)(sqlite__exec(pool.db, ben::String("CREATE TABLE IF NOT EXISTS downtime_windows (id INTEGER PRIMARY KEY AUTOINCREMENT, user_id INTEGER NOT NULL, days INTEGER NOT NULL, start_min INTEGER NOT NULL, end_min INTEGER NOT NULL);")));
  BEN_TRACE_LINE(121);
  (void)(sqlite__exec(pool.db, ben::String("CREATE TABLE IF NOT EXISTS bonus_grants (id INTEGER PRIMARY KEY AUTOINCREMENT, user_id INTEGER NOT NULL, day TEXT NOT NULL, minutes INTEGER NOT NULL, source TEXT NOT NULL DEFAULT 'web');")));
  BEN_TRACE_LINE(122);
  (void)(sqlite__exec(pool.db, ben::String("CREATE TABLE IF NOT EXISTS usage_daily (user_id INTEGER NOT NULL, day TEXT NOT NULL, host TEXT NOT NULL, minutes INTEGER NOT NULL DEFAULT 0, PRIMARY KEY (user_id, day, host));")));
  BEN_TRACE_LINE(123);
  (void)(sqlite__exec(pool.db, ben::String("CREATE TABLE IF NOT EXISTS clients (hostname TEXT PRIMARY KEY, token_hash TEXT NOT NULL, last_seen TEXT NOT NULL DEFAULT '');")));
  BEN_TRACE_LINE(124);
  (void)(sqlite__exec(pool.db, ben::String("CREATE TABLE IF NOT EXISTS client_accounts (hostname TEXT NOT NULL, account TEXT NOT NULL, admin INTEGER NOT NULL DEFAULT 0, kid TEXT NOT NULL DEFAULT '', is_new INTEGER NOT NULL DEFAULT 1, PRIMARY KEY (hostname, account));")));
  BEN_TRACE_LINE(125);
  (void)(sqlite__exec(pool.db, ben::String("CREATE TABLE IF NOT EXISTS requests (id INTEGER PRIMARY KEY AUTOINCREMENT, username TEXT NOT NULL, host TEXT NOT NULL, requested_minutes INTEGER NOT NULL, reason TEXT NOT NULL DEFAULT '', status TEXT NOT NULL DEFAULT 'pending', token TEXT NOT NULL DEFAULT '', created_at TEXT NOT NULL);")));
  BEN_TRACE_LINE(126);
  (void)(sqlite__exec(pool.db, ben::String("CREATE TABLE IF NOT EXISTS sessions (token_hash TEXT PRIMARY KEY, expires_at TEXT NOT NULL);")));
  BEN_TRACE_LINE(127);
  (void)(sqlite__exec(pool.db, ben::String("CREATE TABLE IF NOT EXISTS push_subscriptions (id INTEGER PRIMARY KEY AUTOINCREMENT, endpoint TEXT UNIQUE NOT NULL, label TEXT NOT NULL DEFAULT '', raw_json TEXT NOT NULL);")));
  BEN_TRACE_LINE(128);
  (void)(sqlite__exec(pool.db, ben::String("CREATE TABLE IF NOT EXISTS settings (key TEXT PRIMARY KEY, value TEXT NOT NULL);")));
  BEN_TRACE_LINE(129);
  (void)(sqlite__exec(pool.db, ben::String("CREATE TABLE IF NOT EXISTS router_scripts (kind TEXT PRIMARY KEY, code TEXT NOT NULL);")));
  BEN_TRACE_LINE(130);
  (void)(sqlite__exec(pool.db, ben::String("INSERT OR IGNORE INTO users (username, display_name, is_wifi, locked) VALUES ('wifi', 'Wi-Fi', 1, 0);")));
  BEN_TRACE_LINE(131);
  (void)(sqlite__exec(pool.db, ben::String("INSERT OR IGNORE INTO settings (key, value) VALUES ('wifi_enabled', '0');")));
  BEN_TRACE_LINE(132);
  (void)(sqlite__exec(pool.db, ben::String("INSERT OR IGNORE INTO settings (key, value) VALUES ('wifi_url', 'http://192.168.1.1');")));
  BEN_TRACE_LINE(133);
  (void)(sqlite__exec(pool.db, ben::String("INSERT OR IGNORE INTO settings (key, value) VALUES ('wifi_user', 'admin');")));
  BEN_TRACE_LINE(134);
  (void)(sqlite__exec(pool.db, ben::String("INSERT OR IGNORE INTO settings (key, value) VALUES ('wifi_password', '');")));
  BEN_TRACE_LINE(135);
  (void)(sqlite__exec(pool.db, ben::String("INSERT OR IGNORE INTO settings (key, value) VALUES ('wifi_error', '');")));
}

SqlitePool storage__open_db(const ben::String& db_path) {
  BEN_TRACE_FN("storage__open_db", "src/storage.ben", 137);
  BEN_TRACE_LINE(138);
  auto parent = fs__parent_dir(db_path);
  BEN_TRACE_LINE(139);
  if (((!parent.empty()) && (parent != ben::String(".")))) {
    (void)(fs__mkdir_p(parent));
  }
  BEN_TRACE_LINE(141);
  auto db = sqlite__open(db_path);
  BEN_TRACE_LINE(142);
  auto pool = SqlitePool{db_path, db};
  BEN_TRACE_LINE(143);
  if (sqlite__is_open(db)) {
    storage__db_migrate(pool);
  }
  BEN_TRACE_LINE(145);
  return pool;
}

void storage__close_db(SqlitePool& pool) {
  BEN_TRACE_FN("storage__close_db", "src/storage.ben", 147);
  BEN_TRACE_LINE(148);
  auto d = pool.db;
  BEN_TRACE_LINE(149);
  sqlite__close(d);
  BEN_TRACE_LINE(150);
  pool.db = ben::move(d);
}

ben::String storage__get_setting(const SqlitePool& pool, const ben::String& key, const ben::String& fallback) {
  BEN_TRACE_FN("storage__get_setting", "src/storage.ben", 152);
  BEN_TRACE_LINE(153);
  auto rows = sqlite__query(pool.db, (ben::String("SELECT value FROM settings WHERE key = ") + ben::to_str(sqlite__sql_quote(key)) + ben::String(" LIMIT 1;")));
  BEN_TRACE_LINE(154);
  if (((__ben_field_or_len(rows) > static_cast<int64_t>(0LL)) && (__ben_field_or_len(ben::get_idx<0>(rows)) > static_cast<int64_t>(0LL)))) {
    return ben::get_idx<0>(ben::get_idx<0>(rows));
  }
  BEN_TRACE_LINE(156);
  return fallback;
}

void storage__set_setting(const SqlitePool& pool, const ben::String& key, const ben::String& val) {
  BEN_TRACE_FN("storage__set_setting", "src/storage.ben", 158);
  BEN_TRACE_LINE(159);
  (void)(sqlite__exec(pool.db, (ben::String("INSERT INTO settings (key, value) VALUES (") + ben::to_str(sqlite__sql_quote(key)) + ben::String(", ") + ben::to_str(sqlite__sql_quote(val)) + ben::String(") ON CONFLICT(key) DO UPDATE SET value = excluded.value;"))));
}

int64_t storage__user_id_of(const SqlitePool& pool, const ben::String& username) {
  BEN_TRACE_FN("storage__user_id_of", "src/storage.ben", 161);
  BEN_TRACE_LINE(162);
  auto rows = sqlite__query(pool.db, (ben::String("SELECT id FROM users WHERE username = ") + ben::to_str(sqlite__sql_quote(username)) + ben::String(" LIMIT 1;")));
  BEN_TRACE_LINE(163);
  if (((__ben_field_or_len(rows) > static_cast<int64_t>(0LL)) && (__ben_field_or_len(ben::get_idx<0>(rows)) > static_cast<int64_t>(0LL)))) {
    return string__parse_i64(ben::get_idx<0>(ben::get_idx<0>(rows)), (-static_cast<int64_t>(1LL)));
  }
  BEN_TRACE_LINE(165);
  BEN_TRACE_LINE(165);
  return (-static_cast<int64_t>(1LL));
}

int64_t storage__ensure_user(const SqlitePool& pool, const ben::String& username, int64_t default_minutes, const ben::String& display_name) {
  BEN_TRACE_FN("storage__ensure_user", "src/storage.ben", 167);
  BEN_TRACE_LINE(168);
  auto existing = storage__user_id_of(pool, username);
  BEN_TRACE_LINE(169);
  if ((existing >= static_cast<int64_t>(0LL))) {
    return existing;
  }
  BEN_TRACE_LINE(171);
  auto dn = display_name;
  BEN_TRACE_LINE(172);
  if (dn.empty()) {
    dn = username;
  }
  BEN_TRACE_LINE(174);
  (void)(sqlite__exec(pool.db, (ben::String("INSERT INTO users (username, display_name, is_wifi, locked) VALUES (") + ben::to_str(sqlite__sql_quote(username)) + ben::String(", ") + ben::to_str(sqlite__sql_quote(dn)) + ben::String(", 0, 0);"))));
  BEN_TRACE_LINE(175);
  auto uid = storage__user_id_of(pool, username);
  BEN_TRACE_LINE(176);
  if ((uid >= static_cast<int64_t>(0LL))) {
    int64_t wd = static_cast<int64_t>(0LL);
    while ((wd < static_cast<int64_t>(7LL))) {
      if ((default_minutes >= static_cast<int64_t>(0LL))) {
        (void)(sqlite__exec(pool.db, (ben::String("INSERT OR IGNORE INTO daily_allowances (user_id, weekday, minutes) VALUES (") + ben::to_str(uid) + ben::String(", ") + ben::to_str(wd) + ben::String(", ") + ben::to_str(default_minutes) + ben::String(");"))));
      } else {
        (void)(sqlite__exec(pool.db, (ben::String("INSERT OR IGNORE INTO daily_allowances (user_id, weekday, minutes) VALUES (") + ben::to_str(uid) + ben::String(", ") + ben::to_str(wd) + ben::String(", NULL);"))));
      }
      wd += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(184);
  return uid;
}

void storage__set_allowances(const SqlitePool& pool, int64_t uid, const ben::Array<int64_t>& mins_per_day) {
  BEN_TRACE_FN("storage__set_allowances", "src/storage.ben", 186);
  BEN_TRACE_LINE(187);
  (void)(sqlite__exec(pool.db, (ben::String("DELETE FROM daily_allowances WHERE user_id = ") + ben::to_str(uid) + ben::String(";"))));
  BEN_TRACE_LINE(188);
  int64_t wd = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(189);
  while (((wd < static_cast<int64_t>(7LL)) && (wd < __ben_field_or_len(mins_per_day)))) {
    auto m = mins_per_day[wd];
    if ((m >= static_cast<int64_t>(0LL))) {
      (void)(sqlite__exec(pool.db, (ben::String("INSERT INTO daily_allowances (user_id, weekday, minutes) VALUES (") + ben::to_str(uid) + ben::String(", ") + ben::to_str(wd) + ben::String(", ") + ben::to_str(m) + ben::String(");"))));
    }
    wd += static_cast<int64_t>(1LL);
  }
}

ben::Array<int64_t> storage__get_allowances(const SqlitePool& pool, int64_t uid) {
  BEN_TRACE_FN("storage__get_allowances", "src/storage.ben", 195);
  BEN_TRACE_LINE(196);
  ben::Array<int64_t> out = ben::make_arr_or_tup((-static_cast<int64_t>(1LL)), (-static_cast<int64_t>(1LL)), (-static_cast<int64_t>(1LL)), (-static_cast<int64_t>(1LL)), (-static_cast<int64_t>(1LL)), (-static_cast<int64_t>(1LL)), (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(197);
  auto rows = sqlite__query(pool.db, (ben::String("SELECT weekday, COALESCE(minutes, -1) FROM daily_allowances WHERE user_id = ") + ben::to_str(uid) + ben::String(";")));
  BEN_TRACE_LINE(198);
  { auto __ben_iter = rows;
  for (const auto& row : __ben_iter) {
    if ((__ben_field_or_len(row) >= static_cast<int64_t>(2LL))) {
      auto wd = string__parse_i64(ben::get_idx<0>(row), (-static_cast<int64_t>(1LL)));
      auto m = string__parse_i64(ben::get_idx<1>(row), (-static_cast<int64_t>(1LL)));
      if (((wd >= static_cast<int64_t>(0LL)) && (wd < static_cast<int64_t>(7LL)))) {
        out.set(wd, m);
      }
    }
  } }
  BEN_TRACE_LINE(204);
  return out;
}

void storage__set_downtime(const SqlitePool& pool, int64_t uid, const ben::Array<DowntimeWindow>& windows) {
  BEN_TRACE_FN("storage__set_downtime", "src/storage.ben", 206);
  BEN_TRACE_LINE(207);
  (void)(sqlite__exec(pool.db, (ben::String("DELETE FROM downtime_windows WHERE user_id = ") + ben::to_str(uid) + ben::String(";"))));
  BEN_TRACE_LINE(208);
  { auto __ben_iter = windows;
  for (const auto& w : __ben_iter) {
    (void)(sqlite__exec(pool.db, (ben::String("INSERT INTO downtime_windows (user_id, days, start_min, end_min) VALUES (") + ben::to_str(uid) + ben::String(", ") + ben::to_str(w.days_mask) + ben::String(", ") + ben::to_str(w.start_min) + ben::String(", ") + ben::to_str(w.end_min) + ben::String(");"))));
  } }
}

ben::Array<DowntimeWindow> storage__get_downtime(const SqlitePool& pool, int64_t uid) {
  BEN_TRACE_FN("storage__get_downtime", "src/storage.ben", 211);
  BEN_TRACE_LINE(212);
  ben::Array<DowntimeWindow> out;
  BEN_TRACE_LINE(213);
  auto rows = sqlite__query(pool.db, (ben::String("SELECT days, start_min, end_min FROM downtime_windows WHERE user_id = ") + ben::to_str(uid) + ben::String(" ORDER BY id;")));
  BEN_TRACE_LINE(214);
  { auto __ben_iter = rows;
  for (const auto& row : __ben_iter) {
    if ((__ben_field_or_len(row) >= static_cast<int64_t>(3LL))) {
      out.push_back(DowntimeWindow{string__parse_i64(ben::get_idx<0>(row), static_cast<int64_t>(0LL)), string__parse_i64(ben::get_idx<1>(row), static_cast<int64_t>(1260LL)), string__parse_i64(ben::get_idx<2>(row), static_cast<int64_t>(420LL))});
    }
  } }
  BEN_TRACE_LINE(221);
  return out;
}

void storage__add_bonus(const SqlitePool& pool, int64_t uid, const ben::String& day_str, int64_t minutes, const ben::String& source) {
  BEN_TRACE_FN("storage__add_bonus", "src/storage.ben", 223);
  BEN_TRACE_LINE(224);
  (void)(sqlite__exec(pool.db, (ben::String("INSERT INTO bonus_grants (user_id, day, minutes, source) VALUES (") + ben::to_str(uid) + ben::String(", ") + ben::to_str(sqlite__sql_quote(day_str)) + ben::String(", ") + ben::to_str(minutes) + ben::String(", ") + ben::to_str(sqlite__sql_quote(source)) + ben::String(");"))));
}

int64_t storage__get_bonus(const SqlitePool& pool, int64_t uid, const ben::String& day_str) {
  BEN_TRACE_FN("storage__get_bonus", "src/storage.ben", 226);
  BEN_TRACE_LINE(227);
  auto rows = sqlite__query(pool.db, (ben::String("SELECT COALESCE(SUM(minutes), 0) FROM bonus_grants WHERE user_id = ") + ben::to_str(uid) + ben::String(" AND day = ") + ben::to_str(sqlite__sql_quote(day_str)) + ben::String(";")));
  BEN_TRACE_LINE(228);
  if (((__ben_field_or_len(rows) > static_cast<int64_t>(0LL)) && (__ben_field_or_len(ben::get_idx<0>(rows)) > static_cast<int64_t>(0LL)))) {
    return string__parse_i64(ben::get_idx<0>(ben::get_idx<0>(rows)), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(230);
  return static_cast<int64_t>(0LL);
}

void storage__set_user_locked(const SqlitePool& pool, int64_t uid, bool locked) {
  BEN_TRACE_FN("storage__set_user_locked", "src/storage.ben", 232);
  BEN_TRACE_LINE(233);
  int64_t lv = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(234);
  if (locked) {
    lv = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(236);
  (void)(sqlite__exec(pool.db, (ben::String("UPDATE users SET locked = ") + ben::to_str(lv) + ben::String(" WHERE id = ") + ben::to_str(uid) + ben::String(";"))));
}

void storage__record_usage(const SqlitePool& pool, int64_t uid, const ben::String& day_str, const ben::String& host, int64_t minutes) {
  BEN_TRACE_FN("storage__record_usage", "src/storage.ben", 238);
  BEN_TRACE_LINE(239);
  (void)(sqlite__exec(pool.db, (ben::String("INSERT INTO usage_daily (user_id, day, host, minutes) VALUES (") + ben::to_str(uid) + ben::String(", ") + ben::to_str(sqlite__sql_quote(day_str)) + ben::String(", ") + ben::to_str(sqlite__sql_quote(host)) + ben::String(", ") + ben::to_str(minutes) + ben::String(") ON CONFLICT(user_id, day, host) DO UPDATE SET minutes = excluded.minutes;"))));
}

int64_t storage__get_used_today(const SqlitePool& pool, int64_t uid, const ben::String& day_str) {
  BEN_TRACE_FN("storage__get_used_today", "src/storage.ben", 241);
  BEN_TRACE_LINE(242);
  auto rows = sqlite__query(pool.db, (ben::String("SELECT COALESCE(SUM(minutes), 0) FROM usage_daily WHERE user_id = ") + ben::to_str(uid) + ben::String(" AND day = ") + ben::to_str(sqlite__sql_quote(day_str)) + ben::String(";")));
  BEN_TRACE_LINE(243);
  if (((__ben_field_or_len(rows) > static_cast<int64_t>(0LL)) && (__ben_field_or_len(ben::get_idx<0>(rows)) > static_cast<int64_t>(0LL)))) {
    return string__parse_i64(ben::get_idx<0>(ben::get_idx<0>(rows)), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(245);
  return static_cast<int64_t>(0LL);
}

ben::String storage__add_client(const SqlitePool& pool, const ben::String& hostname) {
  BEN_TRACE_FN("storage__add_client", "src/storage.ben", 247);
  BEN_TRACE_LINE(248);
  auto tok = storage__random_token(ben::String("stc"));
  BEN_TRACE_LINE(249);
  auto th = storage__hash_token(tok);
  BEN_TRACE_LINE(250);
  (void)(sqlite__exec(pool.db, (ben::String("INSERT INTO clients (hostname, token_hash, last_seen) VALUES (") + ben::to_str(sqlite__sql_quote(hostname)) + ben::String(", ") + ben::to_str(sqlite__sql_quote(th)) + ben::String(", '') ON CONFLICT(hostname) DO UPDATE SET token_hash = excluded.token_hash;"))));
  BEN_TRACE_LINE(251);
  return tok;
}

ben::Array<ClientRow> storage__list_clients(const SqlitePool& pool) {
  BEN_TRACE_FN("storage__list_clients", "src/storage.ben", 253);
  BEN_TRACE_LINE(254);
  ben::Array<ClientRow> out;
  BEN_TRACE_LINE(255);
  auto rows = sqlite__query(pool.db, ben::String("SELECT hostname, token_hash, last_seen FROM clients ORDER BY hostname;"));
  BEN_TRACE_LINE(256);
  { auto __ben_iter = rows;
  for (const auto& row : __ben_iter) {
    if ((__ben_field_or_len(row) >= static_cast<int64_t>(3LL))) {
      out.push_back(ClientRow{ben::get_idx<0>(row), ben::get_idx<1>(row), ben::get_idx<2>(row)});
    }
  } }
  BEN_TRACE_LINE(259);
  return out;
}

void storage__remove_client(const SqlitePool& pool, const ben::String& hostname) {
  BEN_TRACE_FN("storage__remove_client", "src/storage.ben", 261);
  BEN_TRACE_LINE(262);
  (void)(sqlite__exec(pool.db, (ben::String("DELETE FROM client_accounts WHERE hostname = ") + ben::to_str(sqlite__sql_quote(hostname)) + ben::String(";"))));
  BEN_TRACE_LINE(263);
  (void)(sqlite__exec(pool.db, (ben::String("DELETE FROM clients WHERE hostname = ") + ben::to_str(sqlite__sql_quote(hostname)) + ben::String(";"))));
}

int64_t storage__create_request(const SqlitePool& pool, const ben::String& username, const ben::String& host, int64_t mins, const ben::String& reason) {
  BEN_TRACE_FN("storage__create_request", "src/storage.ben", 265);
  BEN_TRACE_LINE(266);
  auto now = storage__current_local_now();
  BEN_TRACE_LINE(267);
  auto tok = storage__random_token(ben::String("req"));
  BEN_TRACE_LINE(268);
  (void)(sqlite__exec(pool.db, (ben::String("INSERT INTO requests (username, host, requested_minutes, reason, status, token, created_at) VALUES (") + ben::to_str(sqlite__sql_quote(username)) + ben::String(", ") + ben::to_str(sqlite__sql_quote(host)) + ben::String(", ") + ben::to_str(mins) + ben::String(", ") + ben::to_str(sqlite__sql_quote(reason)) + ben::String(", 'pending', ") + ben::to_str(sqlite__sql_quote(tok)) + ben::String(", ") + ben::to_str(sqlite__sql_quote(now.iso)) + ben::String(");"))));
  BEN_TRACE_LINE(269);
  auto rows = sqlite__query(pool.db, ben::String("SELECT last_insert_rowid();"));
  BEN_TRACE_LINE(270);
  if (((__ben_field_or_len(rows) > static_cast<int64_t>(0LL)) && (__ben_field_or_len(ben::get_idx<0>(rows)) > static_cast<int64_t>(0LL)))) {
    return string__parse_i64(ben::get_idx<0>(ben::get_idx<0>(rows)), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(272);
  return static_cast<int64_t>(0LL);
}

ben::Array<RequestRow> storage__list_pending_requests(const SqlitePool& pool) {
  BEN_TRACE_FN("storage__list_pending_requests", "src/storage.ben", 274);
  BEN_TRACE_LINE(275);
  ben::Array<RequestRow> out;
  BEN_TRACE_LINE(276);
  auto rows = sqlite__query(pool.db, ben::String("SELECT id, username, host, requested_minutes, reason, status, created_at, token FROM requests WHERE status = 'pending' ORDER BY id DESC;"));
  BEN_TRACE_LINE(277);
  { auto __ben_iter = rows;
  for (const auto& row : __ben_iter) {
    if ((__ben_field_or_len(row) >= static_cast<int64_t>(8LL))) {
      out.push_back(RequestRow{string__parse_i64(ben::get_idx<0>(row), static_cast<int64_t>(0LL)), ben::get_idx<1>(row), ben::get_idx<2>(row), string__parse_i64(ben::get_idx<3>(row), static_cast<int64_t>(15LL)), ben::get_idx<4>(row), ben::get_idx<5>(row), row[static_cast<int64_t>(6LL)], row[static_cast<int64_t>(7LL)]});
    }
  } }
  BEN_TRACE_LINE(289);
  return out;
}

bool storage__resolve_request_db(const SqlitePool& pool, int64_t req_id, int64_t minutes) {
  BEN_TRACE_FN("storage__resolve_request_db", "src/storage.ben", 291);
  BEN_TRACE_LINE(292);
  auto rows = sqlite__query(pool.db, (ben::String("SELECT username FROM requests WHERE id = ") + ben::to_str(req_id) + ben::String(" AND status = 'pending' LIMIT 1;")));
  BEN_TRACE_LINE(293);
  if ((__ben_field_or_len(rows) == static_cast<int64_t>(0LL))) {
    return false;
  }
  BEN_TRACE_LINE(295);
  auto uname = ben::get_idx<0>(ben::get_idx<0>(rows));
  BEN_TRACE_LINE(296);
  auto st = ben::String("denied");
  BEN_TRACE_LINE(297);
  if ((minutes > static_cast<int64_t>(0LL))) {
    st = ben::String("granted");
    auto uid = storage__user_id_of(pool, uname);
    if ((uid >= static_cast<int64_t>(0LL))) {
      storage__add_bonus(pool, uid, storage__current_local_now().date_str, minutes, ben::String("request"));
    }
  }
  BEN_TRACE_LINE(302);
  (void)(sqlite__exec(pool.db, (ben::String("UPDATE requests SET status = ") + ben::to_str(sqlite__sql_quote(st)) + ben::String(" WHERE id = ") + ben::to_str(req_id) + ben::String(";"))));
  BEN_TRACE_LINE(303);
  return true;
}

ben::String storage__pem_fingerprint(const ben::String& cert_path) {
  BEN_TRACE_FN("storage__pem_fingerprint", "src/storage.ben", 305);
  BEN_TRACE_LINE(306);
  if ((!fs__path_exists(cert_path))) {
    return (ben::String("error: file not found: ") + ben::to_str(cert_path));
  }
  BEN_TRACE_LINE(308);
  auto r = process__run_cmd(ben::String("openssl"), ben::make_arr_or_tup(ben::String("x509"), ben::String("-in"), cert_path, ben::String("-noout"), ben::String("-fingerprint"), ben::String("-sha256")));
  BEN_TRACE_LINE(309);
  if (static_cast<bool>(r)) {
    auto out = r.value_or(ben::String("")).trim();
    auto eq_idx = string__index_of(out, ben::String("="));
    if ((eq_idx >= static_cast<int64_t>(0LL))) {
      return ben::ben_slice(out, (eq_idx + static_cast<int64_t>(1LL)), static_cast<int64_t>(out.size())).trim();
    }
    if ((!out.empty())) {
      return out;
    }
  }
  BEN_TRACE_LINE(316);
  return (ben::String("error: unable to read X.509 PEM certificate: ") + ben::to_str(cert_path));
}

int64_t storage__gen_cert(const ben::String& dir, const ben::Array<ben::String>& names) {
  BEN_TRACE_FN("storage__gen_cert", "src/storage.ben", 318);
  BEN_TRACE_LINE(319);
  (void)(fs__mkdir_p(dir));
  BEN_TRACE_LINE(320);
  auto ca_key = (ben::to_str(dir) + ben::String("/ca-key.pem"));
  BEN_TRACE_LINE(321);
  auto ca_cert = (ben::to_str(dir) + ben::String("/ca.pem"));
  BEN_TRACE_LINE(322);
  auto srv_key = (ben::to_str(dir) + ben::String("/key.pem"));
  BEN_TRACE_LINE(323);
  auto srv_csr = (ben::to_str(dir) + ben::String("/server.csr"));
  BEN_TRACE_LINE(324);
  auto srv_cert = (ben::to_str(dir) + ben::String("/cert.pem"));
  BEN_TRACE_LINE(325);
  auto ext_cnf = (ben::to_str(dir) + ben::String("/ext.cnf"));
  BEN_TRACE_LINE(327);
  auto san = ben::String("DNS:localhost,IP:127.0.0.1");
  BEN_TRACE_LINE(328);
  auto cn = ben::String("screentime.lan");
  BEN_TRACE_LINE(329);
  if ((__ben_field_or_len(names) > static_cast<int64_t>(0LL))) {
    cn = ben::get_idx<0>(names);
    ben::Array<ben::String> items;
    { auto __ben_iter = names;
    for (const auto& n : __ben_iter) {
      if ((ben::contains_any(n, ben::String(".")) && ((ben::ben_slice(n, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL)) >= ben::String("0")) && (ben::ben_slice(n, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL)) <= ben::String("9"))))) {
        items.push_back((ben::String("IP:") + ben::to_str(n)));
      } else {
        items.push_back((ben::String("DNS:") + ben::to_str(n)));
      }
    } }
    san = ben::str_join(items, ben::String(","));
  }
  BEN_TRACE_LINE(339);
  (void)(process__run_cmd(ben::String("openssl"), ben::make_arr_or_tup(ben::String("genrsa"), ben::String("-out"), ca_key, ben::String("2048"))));
  BEN_TRACE_LINE(340);
  (void)(process__run_cmd(ben::String("openssl"), ben::make_arr_or_tup(ben::String("req"), ben::String("-x509"), ben::String("-new"), ben::String("-nodes"), ben::String("-key"), ca_key, ben::String("-sha256"), ben::String("-days"), ben::String("3650"), ben::String("-subj"), ben::String("/CN=ScreenTime Private CA"), ben::String("-out"), ca_cert)));
  BEN_TRACE_LINE(341);
  (void)(process__run_cmd(ben::String("openssl"), ben::make_arr_or_tup(ben::String("genrsa"), ben::String("-out"), srv_key, ben::String("2048"))));
  BEN_TRACE_LINE(342);
  (void)(process__run_cmd(ben::String("openssl"), ben::make_arr_or_tup(ben::String("req"), ben::String("-new"), ben::String("-key"), ben::move(srv_key), ben::String("-subj"), (ben::String("/CN=") + ben::to_str(cn)), ben::String("-out"), srv_csr)));
  BEN_TRACE_LINE(343);
  (void)(fs__write_text(ext_cnf, (ben::String("subjectAltName=") + ben::to_str(san) + ben::String("\nbasicConstraints=CA:FALSE\nkeyUsage=digitalSignature,keyEncipherment\nextendedKeyUsage=serverAuth\n"))));
  BEN_TRACE_LINE(344);
  (void)(process__run_cmd(ben::String("openssl"), ben::make_arr_or_tup(ben::String("x509"), ben::String("-req"), ben::String("-in"), ben::move(srv_csr), ben::String("-CA"), ca_cert, ben::String("-CAkey"), ben::move(ca_key), ben::String("-CAcreateserial"), ben::String("-out"), srv_cert, ben::String("-days"), ben::String("825"), ben::String("-sha256"), ben::String("-extfile"), ben::move(ext_cnf))));
  BEN_TRACE_LINE(345);
  auto fp = storage__pem_fingerprint(srv_cert);
  BEN_TRACE_LINE(346);
  ben::print((ben::String("generated CA: ") + ben::to_str(ca_cert)));
  BEN_TRACE_LINE(347);
  ben::print((ben::String("generated cert: ") + ben::to_str(srv_cert)));
  BEN_TRACE_LINE(348);
  ben::print((ben::String("fingerprint: ") + ben::to_str(fp)));
  BEN_TRACE_LINE(349);
  return static_cast<int64_t>(0LL);
}

bool storage__duckdns_update(const ben::String& domain, const ben::String& token) {
  BEN_TRACE_FN("storage__duckdns_update", "src/storage.ben", 351);
  BEN_TRACE_LINE(352);
  if ((domain.empty() || token.empty())) {
    return false;
  }
  BEN_TRACE_LINE(354);
  auto r = process__run_cmd(ben::String("curl"), ben::make_arr_or_tup(ben::String("-fsS"), (ben::String("https://www.duckdns.org/update?domains=") + ben::to_str(domain) + ben::String("&token=") + ben::to_str(token) + ben::String("&ip="))));
  BEN_TRACE_LINE(355);
  return static_cast<bool>(r);
}

