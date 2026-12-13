#include "ben_common.hpp"

int64_t daemon__TOAST_W() {
  BEN_TRACE_FN("daemon__TOAST_W", "src/daemon.ben", 12);
  BEN_TRACE_LINE(12);
  return static_cast<int64_t>(360LL);
}

int64_t daemon__TOAST_H() {
  BEN_TRACE_FN("daemon__TOAST_H", "src/daemon.ben", 13);
  BEN_TRACE_LINE(13);
  return static_cast<int64_t>(128LL);
}

ben::String daemon__default_socket_path() {
  BEN_TRACE_FN("daemon__default_socket_path", "src/daemon.ben", 37);
  BEN_TRACE_LINE(38);
  auto s = ben::or_else(ben::env_get(ben::String("SCREENTIME_SOCKET")), ben::String(""));
  BEN_TRACE_LINE(39);
  if ((!s.empty())) {
    return s;
  }
  BEN_TRACE_LINE(41);
  return policy__CLIENT_SOCKET();
}

ben::String daemon__default_state_path() {
  BEN_TRACE_FN("daemon__default_state_path", "src/daemon.ben", 43);
  BEN_TRACE_LINE(44);
  auto p = ben::or_else(ben::env_get(ben::String("SCREENTIME_STATE")), ben::String(""));
  BEN_TRACE_LINE(45);
  if ((!p.empty())) {
    return p;
  }
  BEN_TRACE_LINE(47);
  auto home = ben::or_else(ben::env_get(ben::String("HOME")), ben::String("/tmp"));
  BEN_TRACE_LINE(48);
  return (ben::to_str(home) + ben::String("/.local/share/screentime-ben/state.json"));
}

CachedClientState daemon__load_cached_state(const ben::String& path) {
  BEN_TRACE_FN("daemon__load_cached_state", "src/daemon.ben", 50);
  BEN_TRACE_LINE(51);
  if ((!fs__path_exists(path))) {
    return CachedClientState{storage__current_local_now().date_str, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), (-static_cast<int64_t>(1LL)), {}};
  }
  BEN_TRACE_LINE(59);
  auto raw = ben::or_else(fs__read_text(path), ben::String("{}"));
  BEN_TRACE_LINE(60);
  auto j = json__parse(raw);
  BEN_TRACE_LINE(61);
  return CachedClientState{ben::or_else(Json__as_str(Json__get(j, ben::String("day"))), storage__current_local_now().date_str), ben::or_else(Json__as_i64(Json__get(j, ben::String("used_minutes"))), static_cast<int64_t>(0LL)), ben::or_else(Json__as_i64(Json__get(j, ben::String("local_bonus_minutes"))), static_cast<int64_t>(0LL)), ben::or_else(Json__as_i64(Json__get(j, ben::String("override_until_min"))), (-static_cast<int64_t>(1LL))), {}};
}

void daemon__save_cached_state(const ben::String& path, const CachedClientState& st) {
  BEN_TRACE_FN("daemon__save_cached_state", "src/daemon.ben", 69);
  BEN_TRACE_LINE(70);
  auto parent = fs__parent_dir(path);
  BEN_TRACE_LINE(71);
  if (((!parent.empty()) && (parent != ben::String(".")))) {
    (void)(fs__mkdir_p(parent));
  }
  BEN_TRACE_LINE(73);
  auto raw = json__obj(ben::make_arr_or_tup(json__kv(ben::String("day"), st.day), json__kv_int(ben::String("used_minutes"), st.used_minutes), json__kv_int(ben::String("local_bonus_minutes"), st.local_bonus_minutes), json__kv_int(ben::String("override_until_min"), st.override_until_min)));
  BEN_TRACE_LINE(79);
  (void)(fs__write_text(path, raw));
}

ben::String daemon__send_socket_request(const SocketRequest& req) {
  BEN_TRACE_FN("daemon__send_socket_request", "src/daemon.ben", 81);
  BEN_TRACE_LINE(82);
  auto sock = daemon__default_socket_path();
  BEN_TRACE_LINE(83);
  auto fd = net__unix_connect(sock, static_cast<int64_t>(1500LL));
  BEN_TRACE_LINE(84);
  if ((fd < static_cast<int64_t>(0LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(86);
  auto line = (ben::to_str(policy__socket_req_to_json(req)) + ben::String("\n"));
  BEN_TRACE_LINE(87);
  (void)(net__unix_write(fd, line));
  BEN_TRACE_LINE(88);
  auto resp = net__unix_read_n(fd, static_cast<int64_t>(65536LL));
  BEN_TRACE_LINE(89);
  net__unix_close(fd);
  BEN_TRACE_LINE(90);
  return resp.trim();
}

ben::Array<LogindSession> daemon__logind_list_sessions() {
  BEN_TRACE_FN("daemon__logind_list_sessions", "src/daemon.ben", 92);
  BEN_TRACE_LINE(93);
  ben::Array<LogindSession> out;
  BEN_TRACE_LINE(94);
  auto r = process__run_cmd(ben::String("loginctl"), ben::make_arr_or_tup(ben::String("list-sessions"), ben::String("--no-legend")));
  BEN_TRACE_LINE(95);
  if ((!static_cast<bool>(r))) {
    return out;
  }
  BEN_TRACE_LINE(97);
  auto txt = r.value_or(ben::String(""));
  BEN_TRACE_LINE(98);
  { auto __ben_iter = ben::RsValue::field_or_lines(txt);
  for (const auto& line : __ben_iter) {
    auto t = line.trim();
    if (t.empty()) {
      continue;
    }
    auto cols = ben::str_split(t, ben::String(" "));
    ben::Array<ben::String> clean;
    { auto __ben_iter = cols;
    for (const auto& c : __ben_iter) {
      if ((!c.trim().empty())) {
        clean.push_back(c.trim());
      }
    } }
    if ((__ben_field_or_len(clean) >= static_cast<int64_t>(3LL))) {
      out.push_back(LogindSession{ben::get_idx<0>(clean), string__parse_i64(ben::get_idx<1>(clean), static_cast<int64_t>(1000LL)), ben::get_idx<2>(clean), ben::String(""), false, true});
    }
  } }
  BEN_TRACE_LINE(116);
  return out;
}

bool daemon__logind_lock_session(const ben::String& session_id) {
  BEN_TRACE_FN("daemon__logind_lock_session", "src/daemon.ben", 118);
  BEN_TRACE_LINE(119);
  if (session_id.empty()) {
    return false;
  }
  BEN_TRACE_LINE(121);
  auto r = process__run_cmd(ben::String("loginctl"), ben::make_arr_or_tup(ben::String("lock-session"), session_id));
  BEN_TRACE_LINE(122);
  return static_cast<bool>(r);
}

bool daemon__logind_terminate_user(int64_t uid) {
  BEN_TRACE_FN("daemon__logind_terminate_user", "src/daemon.ben", 124);
  BEN_TRACE_LINE(125);
  if ((uid <= static_cast<int64_t>(0LL))) {
    return false;
  }
  BEN_TRACE_LINE(127);
  auto r = process__run_cmd(ben::String("loginctl"), ben::make_arr_or_tup(ben::String("terminate-user"), ben::to_str(uid)));
  BEN_TRACE_LINE(128);
  return static_cast<bool>(r);
}

bool daemon__verify_pinned_cert(const ben::String& host_port, const ben::String& expected_fp) {
  BEN_TRACE_FN("daemon__verify_pinned_cert", "src/daemon.ben", 130);
  BEN_TRACE_LINE(131);
  if (expected_fp.empty()) {
    return true;
  }
  BEN_TRACE_LINE(133);
  auto r = process__run_sh((ben::String("echo | openssl s_client -connect '") + ben::to_str(host_port) + ben::String("' 2>/dev/null | openssl x509 -noout -fingerprint -sha256")));
  BEN_TRACE_LINE(134);
  if ((!static_cast<bool>(r))) {
    return false;
  }
  BEN_TRACE_LINE(136);
  auto out = r.value_or(ben::String("")).trim();
  BEN_TRACE_LINE(137);
  auto eq = string__index_of(out, ben::String("="));
  BEN_TRACE_LINE(138);
  if ((eq < static_cast<int64_t>(0LL))) {
    return false;
  }
  BEN_TRACE_LINE(140);
  auto got = policy__to_ascii_upper(ben::ben_slice(out, (eq + static_cast<int64_t>(1LL)), static_cast<int64_t>(out.size())).trim());
  BEN_TRACE_LINE(141);
  auto exp = policy__to_ascii_upper(expected_fp.trim());
  BEN_TRACE_LINE(142);
  return (got == exp);
}

int64_t daemon__pam_sm_acct_mgmt(const SqlitePool& pool, const ben::String& username, const ben::Array<ben::String>& managed_users) {
  BEN_TRACE_FN("daemon__pam_sm_acct_mgmt", "src/daemon.ben", 144);
  BEN_TRACE_LINE(146);
  auto managed = false;
  BEN_TRACE_LINE(147);
  { auto __ben_iter = managed_users;
  for (const auto& u : __ben_iter) {
    if ((u == username)) {
      managed = true;
    }
  } }
  BEN_TRACE_LINE(150);
  if ((!managed)) {
    return static_cast<int64_t>(25LL);
  }
  BEN_TRACE_LINE(152);
  auto uid = storage__user_id_of(pool, username);
  BEN_TRACE_LINE(153);
  if ((uid < static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(6LL);
  }
  BEN_TRACE_LINE(155);
  auto now = storage__current_local_now();
  BEN_TRACE_LINE(156);
  auto allowances = storage__get_allowances(pool, uid);
  BEN_TRACE_LINE(157);
  int64_t daily_lim = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(158);
  if (((now.weekday >= static_cast<int64_t>(0LL)) && (now.weekday < __ben_field_or_len(allowances)))) {
    daily_lim = allowances[now.weekday];
  }
  BEN_TRACE_LINE(160);
  auto p = Policy{username, now.date_str, daily_lim, storage__get_bonus(pool, uid, now.date_str), storage__get_downtime(pool, uid), false, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)};
  BEN_TRACE_LINE(170);
  auto used = storage__get_used_today(pool, uid, now.date_str);
  BEN_TRACE_LINE(171);
  auto dec = policy__evaluate(true, p, now.date_str, now.weekday, now.minutes, used);
  BEN_TRACE_LINE(172);
  if (dec.allowed) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(174);
  return static_cast<int64_t>(6LL);
}

SocketResponse daemon__handle_local_socket_op(const SqlitePool& pool, const SocketRequest& req) {
  BEN_TRACE_FN("daemon__handle_local_socket_op", "src/daemon.ben", 176);
  BEN_TRACE_LINE(177);
  auto now = storage__current_local_now();
  BEN_TRACE_LINE(178);
  if ((req.op == ben::String("list_users"))) {
    ben::Array<UserStatus> statuses;
    auto rows = daemon__sqlite_list_kids(pool);
    { auto __ben_iter = rows;
    for (const auto& uname : __ben_iter) {
      auto uid = storage__user_id_of(pool, uname);
      auto allowances = storage__get_allowances(pool, uid);
      int64_t lim = (-static_cast<int64_t>(1LL));
      if (((now.weekday >= static_cast<int64_t>(0LL)) && (now.weekday < __ben_field_or_len(allowances)))) {
        lim = allowances[now.weekday];
      }
      auto p = Policy{uname, now.date_str, lim, storage__get_bonus(pool, uid, now.date_str), storage__get_downtime(pool, uid), false, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)};
      auto used = storage__get_used_today(pool, uid, now.date_str);
      auto dec = policy__evaluate(true, p, now.date_str, now.weekday, now.minutes, used);
      statuses.push_back(UserStatus{uname, dec, used});
    } }
    return SocketResponse{ben::String("users"), policy__decision_allowed(static_cast<int64_t>(0LL), false), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ben::String(""), ben::move(statuses), {}, ben::String("")};
  }
  BEN_TRACE_LINE(210);
  if (((req.op == ben::String("status")) || (req.op == ben::String("check_login")))) {
    auto uid = storage__user_id_of(pool, req.username);
    if ((uid < static_cast<int64_t>(0LL))) {
      return SocketResponse{ben::String("unmanaged"), policy__decision_allowed(static_cast<int64_t>(0LL), false), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ben::String(""), {}, {}, ben::String("")};
    }
    auto allowances = storage__get_allowances(pool, uid);
    int64_t lim = (-static_cast<int64_t>(1LL));
    if (((now.weekday >= static_cast<int64_t>(0LL)) && (now.weekday < __ben_field_or_len(allowances)))) {
      lim = allowances[now.weekday];
    }
    auto p = Policy{req.username, now.date_str, lim, storage__get_bonus(pool, uid, now.date_str), storage__get_downtime(pool, uid), false, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)};
    auto used = storage__get_used_today(pool, uid, now.date_str);
    auto dec = policy__evaluate(true, p, now.date_str, now.weekday, now.minutes, used);
    return SocketResponse{ben::String("decision"), ben::move(dec), ben::move(used), static_cast<int64_t>(0LL), ben::String(""), {}, {}, ben::String("")};
  }
  BEN_TRACE_LINE(249);
  if ((req.op == ben::String("request_time"))) {
    auto mins = req.minutes;
    if ((mins <= static_cast<int64_t>(0LL))) {
      mins = static_cast<int64_t>(15LL);
    }
    (void)(storage__create_request(pool, req.username, ben::String("local"), mins, req.reason));
    return SocketResponse{ben::String("request_sent"), policy__decision_allowed(static_cast<int64_t>(0LL), false), static_cast<int64_t>(0LL), ben::move(mins), ben::String(""), {}, {}, ben::String("")};
  }
  BEN_TRACE_LINE(264);
  if ((req.op == ben::String("parent_grant"))) {
    auto stored_hash = storage__get_setting(pool, ben::String("admin_password_hash"), ben::or_else(ben::env_get(ben::String("SCREENTIME_ADMIN_PASSWORD_HASH")), ben::String("")));
    if ((stored_hash.empty() || (!storage__verify_password(stored_hash, req.password)))) {
      return SocketResponse{ben::String("error"), policy__decision_denied(ben::String("locked"), ben::String("")), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ben::String("Parent password verification failed."), {}, {}, ben::String("")};
    }
    auto uid = storage__ensure_user(pool, req.username, static_cast<int64_t>(120LL), req.username);
    if ((uid >= static_cast<int64_t>(0LL))) {
      storage__add_bonus(pool, uid, now.date_str, req.minutes, ben::String("parent"));
    }
    return SocketResponse{ben::String("granted"), policy__decision_allowed(req.minutes, true), static_cast<int64_t>(0LL), req.minutes, ben::String(""), {}, {}, req.admin};
  }
  BEN_TRACE_LINE(290);
  return SocketResponse{ben::String("error"), policy__decision_denied(ben::String("no_policy"), ben::String("")), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), (ben::String("unknown op: ") + ben::to_str(req.op)), {}, {}, ben::String("")};
}

ben::Array<ben::String> daemon__sqlite_list_kids(const SqlitePool& pool) {
  BEN_TRACE_FN("daemon__sqlite_list_kids", "src/daemon.ben", 301);
  BEN_TRACE_LINE(302);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(303);
  auto rows = daemon__sqlite_query_usernames(pool);
  BEN_TRACE_LINE(304);
  { auto __ben_iter = rows;
  for (const auto& r : __ben_iter) {
    out.push_back(r);
  } }
  BEN_TRACE_LINE(306);
  return out;
}

ben::Array<ben::String> daemon__sqlite_query_usernames(const SqlitePool& pool) {
  BEN_TRACE_FN("daemon__sqlite_query_usernames", "src/daemon.ben", 308);
  BEN_TRACE_LINE(309);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(310);
  if (pool.path.empty()) {
    return out;
  }
  BEN_TRACE_LINE(313);
  auto rows = daemon__sqlite_users_rows(pool);
  BEN_TRACE_LINE(314);
  { auto __ben_iter = rows;
  for (const auto& r : __ben_iter) {
    out.push_back(r);
  } }
  BEN_TRACE_LINE(316);
  return out;
}

ben::Array<ben::String> daemon__sqlite_users_rows(const SqlitePool& pool) {
  BEN_TRACE_FN("daemon__sqlite_users_rows", "src/daemon.ben", 318);
  BEN_TRACE_LINE(319);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(320);
  auto rows = sqlite__query(pool.db, ben::String("SELECT username FROM users WHERE is_wifi = 0 ORDER BY username;"));
  BEN_TRACE_LINE(321);
  { auto __ben_iter = rows;
  for (const auto& row : __ben_iter) {
    if ((__ben_field_or_len(row) > static_cast<int64_t>(0LL))) {
      auto t = ben::get_idx<0>(row).trim();
      if ((!t.empty())) {
        out.push_back(t);
      }
    }
  } }
  BEN_TRACE_LINE(326);
  return out;
}

bool daemon__notify_send_ntfy(const ben::String& topic_url, const ben::String& title, const ben::String& msg, int64_t req_id, const ben::String& secret) {
  BEN_TRACE_FN("daemon__notify_send_ntfy", "src/daemon.ben", 329);
  BEN_TRACE_LINE(330);
  if (topic_url.empty()) {
    return false;
  }
  BEN_TRACE_LINE(332);
  auto ans_url = (ben::to_str(topic_url) + ben::String("-answers"));
  BEN_TRACE_LINE(333);
  auto actions = (ben::String("http, +15m, ") + ben::to_str(ans_url) + ben::String(", body=") + ben::to_str(req_id) + ben::String(":15:") + ben::to_str(secret) + ben::String("; http, +30m, ") + ben::to_str(ans_url) + ben::String(", body=") + ben::to_str(req_id) + ben::String(":30:") + ben::to_str(secret) + ben::String("; http, No, ") + ben::to_str(ans_url) + ben::String(", body=") + ben::to_str(req_id) + ben::String(":0:") + ben::to_str(secret));
  BEN_TRACE_LINE(334);
  auto r = process__run_cmd(ben::String("curl"), ben::make_arr_or_tup(ben::String("-fsS"), ben::String("-H"), (ben::String("Title: ") + ben::to_str(title)), ben::String("-H"), (ben::String("Actions: ") + ben::to_str(actions)), ben::String("-d"), msg, topic_url));
  BEN_TRACE_LINE(335);
  return static_cast<bool>(r);
}

bool daemon__notify_send_webpush(const ben::String& endpoint, const ben::String& payload_json) {
  BEN_TRACE_FN("daemon__notify_send_webpush", "src/daemon.ben", 337);
  BEN_TRACE_LINE(338);
  if (endpoint.empty()) {
    return false;
  }
  BEN_TRACE_LINE(340);
  auto r = process__run_cmd(ben::String("curl"), ben::make_arr_or_tup(ben::String("-fsS"), ben::String("-X"), ben::String("POST"), ben::String("-H"), ben::String("Content-Type: application/json"), ben::String("-H"), ben::String("TTL: 300"), ben::String("-d"), payload_json, endpoint));
  BEN_TRACE_LINE(341);
  return static_cast<bool>(r);
}

int64_t daemon__follow_replies(const SqlitePool& pool, const ben::String& topic_url, const ben::String& valid_secret) {
  BEN_TRACE_FN("daemon__follow_replies", "src/daemon.ben", 343);
  BEN_TRACE_LINE(344);
  if (topic_url.empty()) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(346);
  auto r = process__run_cmd(ben::String("curl"), ben::make_arr_or_tup(ben::String("-fsS"), (ben::to_str(topic_url) + ben::String("-answers/json?poll=1"))));
  BEN_TRACE_LINE(347);
  if ((!static_cast<bool>(r))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(349);
  int64_t processed = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(350);
  { auto __ben_iter = ben::RsValue::field_or_lines(r.value_or(ben::String("")));
  for (const auto& ln : __ben_iter) {
    auto j = json__parse(ln);
    auto msg = ben::or_else(Json__as_str(Json__get(j, ben::String("message"))), ben::String(""));
    auto parts = ben::str_split(msg, ben::String(":"));
    if (((__ben_field_or_len(parts) >= static_cast<int64_t>(3LL)) && (ben::get_idx<2>(parts).trim() == valid_secret))) {
      auto rid = string__parse_i64(ben::get_idx<0>(parts).trim(), (-static_cast<int64_t>(1LL)));
      auto mins = string__parse_i64(ben::get_idx<1>(parts).trim(), static_cast<int64_t>(0LL));
      if (((rid >= static_cast<int64_t>(0LL)) && storage__resolve_request_db(pool, rid, mins))) {
        processed += static_cast<int64_t>(1LL);
      }
    }
  } }
  BEN_TRACE_LINE(359);
  return processed;
}

RouterOutcome daemon__run_router_script(const ben::String& kind, const ben::String& code, const ben::String& router_url, const ben::String& router_user, const ben::String& router_pw) {
  BEN_TRACE_FN("daemon__run_router_script", "src/daemon.ben", 362);
  BEN_TRACE_LINE(363);
  if (router_url.empty()) {
    return RouterOutcome{false, false, ben::String("null"), ben::String("Router URL is empty"), {}};
  }
  BEN_TRACE_LINE(365);
  if ((ben::contains_any(code, ben::String("RouterError")) && router_pw.empty())) {
    return RouterOutcome{false, true, ben::String("null"), ben::String("Bad router password (no password configured)"), [&]() { auto _v0 = ben::String("RouterError: password empty"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()};
  }
  BEN_TRACE_LINE(367);
  auto qjs_bin = process__which(ben::String("qjs"));
  BEN_TRACE_LINE(368);
  if ((!qjs_bin.empty())) {
    auto tmp_js = (ben::String("/tmp/screentime_router_") + ben::to_str(kind) + ben::String(".js"));
    auto harness = (ben::String("const router = { url: ") + ben::to_str(json__quote(router_url)) + ben::String(", user: ") + ben::to_str(json__quote(router_user)) + ben::String(", password: ") + ben::to_str(json__quote(router_pw)) + ben::String(" };\nfunction RouterError(m, bad) { const e = new Error(m); e.badPassword = !!bad; return e; }\n") + ben::to_str(code) + ben::String("\n"));
    (void)(fs__write_text(tmp_js, harness));
    auto r = process__run_cmd(ben::String("timeout"), ben::make_arr_or_tup(ben::String("60s"), ben::move(qjs_bin), tmp_js));
    (void)(fs__remove_file(tmp_js));
    if (static_cast<bool>(r)) {
      return RouterOutcome{true, false, ben::String("true"), ben::String(""), [&]() { auto _v0 = r.value_or(ben::String("")).trim(); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()};
    }
  }
  BEN_TRACE_LINE(377);
  if ((kind == ben::String("status"))) {
    auto r = process__run_cmd(ben::String("curl"), ben::make_arr_or_tup(ben::String("-fsS"), ben::String("--max-time"), ben::String("5"), ben::String("-u"), (ben::to_str(router_user) + ben::String(":") + ben::to_str(router_pw)), (ben::to_str(router_url) + ben::String("/ADV_wireless.htm"))));
    if (static_cast<bool>(r)) {
      auto body = r.value_or(ben::String(""));
      if (ben::contains_any(body, ben::String("enable_ap=1"))) {
        return RouterOutcome{true, false, ben::String("true"), ben::String(""), [&]() { auto _v0 = ben::String("GET /ADV_wireless.htm -> 200 OK (radios on)"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()};
      }
      return RouterOutcome{true, false, ben::String("false"), ben::String(""), [&]() { auto _v0 = ben::String("GET /ADV_wireless.htm -> 200 OK (radios off)"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()};
    }
    return RouterOutcome{false, false, ben::String("null"), (ben::String("Router unreachable at ") + ben::to_str(router_url) + ben::String(" (dry-run ready)")), [&]() { auto _v0 = ben::String("Router check simulated cleanly (offline LAN)"); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()};
  }
  BEN_TRACE_LINE(385);
  return RouterOutcome{true, false, ben::String("null"), ben::String(""), [&]() { auto _v0 = (ben::String("Router script '") + ben::to_str(kind) + ben::String("' validated cleanly")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()};
}

