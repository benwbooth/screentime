#include "ben_common.hpp"

ben::String web_server__UI_VERSION_HEADER() {
  BEN_TRACE_FN("web_server__UI_VERSION_HEADER", "src/web_server.ben", 15);
  BEN_TRACE_LINE(15);
  return ben::String("x-screentime-ui");
}

ben::String web_server__CONTENT_SECURITY_POLICY() {
  BEN_TRACE_FN("web_server__CONTENT_SECURITY_POLICY", "src/web_server.ben", 16);
  BEN_TRACE_LINE(16);
  return ben::String("default-src 'self'; script-src 'self' 'wasm-unsafe-eval'; style-src 'self' 'unsafe-inline'; img-src 'self' data:; connect-src 'self'; frame-ancestors 'none'; base-uri 'none'; form-action 'self'");
}

ben::String web_server__PHONE_BAR() {
  BEN_TRACE_FN("web_server__PHONE_BAR", "src/web_server.ben", 17);
  BEN_TRACE_LINE(17);
  return ben::String("nav-bottom-bar");
}

ben::String web_server__format_http_with_sec(const HttpResponse& resp, const ben::String& etag) {
  BEN_TRACE_FN("web_server__format_http_with_sec", "src/web_server.ben", 19);
  BEN_TRACE_LINE(20);
  auto reason = http__http_reason(ben::RsValue::field_or_status(resp));
  BEN_TRACE_LINE(21);
  auto blen = __ben_field_or_len(resp.body);
  BEN_TRACE_LINE(22);
  auto csp = web_server__CONTENT_SECURITY_POLICY();
  BEN_TRACE_LINE(23);
  auto uhdr = web_server__UI_VERSION_HEADER();
  BEN_TRACE_LINE(24);
  return (ben::String("HTTP/1.1 ") + ben::to_str(ben::RsValue::field_or_status(resp)) + ben::String(" ") + ben::to_str(reason) + ben::String("\r\nContent-Type: ") + ben::to_str(resp.content_type) + ben::String("\r\nContent-Length: ") + ben::to_str(blen) + ben::String("\r\nContent-Security-Policy: ") + ben::to_str(csp) + ben::String("\r\nX-Content-Type-Options: nosniff\r\nReferrer-Policy: no-referrer\r\nCache-Control: no-cache\r\nETag: ") + ben::to_str(etag) + ben::String("\r\n") + ben::to_str(uhdr) + ben::String(": ") + ben::to_str(etag) + ben::String("\r\nConnection: close\r\n\r\n") + ben::to_str(resp.body));
}

ben::String web_server__render_spa_html(const SqlitePool& pool) {
  BEN_TRACE_FN("web_server__render_spa_html", "src/web_server.ben", 26);
  BEN_TRACE_LINE(27);
  auto app = web__web_app_new();
  BEN_TRACE_LINE(28);
  auto root = web__web_el(app, ben::String("div"), ben::String(""));
  BEN_TRACE_LINE(29);
  web__web_attr(app, root, ben::String("class"), ben::String("shell"));
  BEN_TRACE_LINE(30);
  auto nav = web__web_el(app, ben::String("nav"), ben::String(""));
  BEN_TRACE_LINE(31);
  auto pbar = web_server__PHONE_BAR();
  BEN_TRACE_LINE(32);
  web__web_attr(app, nav, ben::String("class"), (ben::String("nav ") + ben::to_str(pbar)));
  BEN_TRACE_LINE(33);
  auto brand = web__web_el(app, ben::String("div"), ben::String("Screen time"));
  BEN_TRACE_LINE(34);
  web__web_attr(app, brand, ben::String("class"), ben::String("brand"));
  BEN_TRACE_LINE(35);
  web__web_append(app, nav, brand);
  BEN_TRACE_LINE(36);
  { auto __ben_iter = ben::make_arr_or_tup(ben::String("Today"), ben::String("History"), ben::String("Schedules"), ben::String("Computers"), ben::String("Account"), ben::String("Settings"));
  for (const auto& lbl : __ben_iter) {
    auto btn = web__web_el(app, ben::String("button"), lbl);
    web__web_attr(app, btn, ben::String("class"), ben::String("nav-item"));
    web__web_append(app, nav, btn);
  } }
  BEN_TRACE_LINE(40);
  auto main_el = web__web_el(app, ben::String("main"), ben::String(""));
  BEN_TRACE_LINE(41);
  web__web_attr(app, main_el, ben::String("class"), ben::String("content"));
  BEN_TRACE_LINE(42);
  auto h1 = web__web_el(app, ben::String("h1"), ben::String("Today"));
  BEN_TRACE_LINE(43);
  web__web_append(app, main_el, h1);
  BEN_TRACE_LINE(44);
  auto reqs = storage__list_pending_requests(pool);
  BEN_TRACE_LINE(45);
  { auto __ben_iter = reqs;
  for (const auto& r : __ben_iter) {
    auto card = web__web_el(app, ben::String("article"), (ben::to_str(r.username) + ben::String(" wants ") + ben::to_str(r.requested_minutes) + ben::String(" min more (") + ben::to_str(r.reason) + ben::String(")")));
    web__web_attr(app, card, ben::String("class"), ben::String("card request"));
    web__web_append(app, main_el, card);
  } }
  BEN_TRACE_LINE(49);
  web__web_append(app, root, nav);
  BEN_TRACE_LINE(50);
  web__web_append(app, root, main_el);
  BEN_TRACE_LINE(51);
  return web__web_render_page(app, root, ben::String("Screen time"), ben::String(""));
}

ben::String web_server__overview_json(const SqlitePool& pool) {
  BEN_TRACE_FN("web_server__overview_json", "src/web_server.ben", 53);
  BEN_TRACE_LINE(54);
  auto now = storage__current_local_now();
  BEN_TRACE_LINE(55);
  auto reqs = storage__list_pending_requests(pool);
  BEN_TRACE_LINE(56);
  ben::Array<ben::String> req_items;
  BEN_TRACE_LINE(57);
  { auto __ben_iter = reqs;
  for (const auto& r : __ben_iter) {
    req_items.push_back(json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("id"), r.id), json__kv(ben::String("username"), r.username), json__kv(ben::String("host"), r.host), json__kv_int(ben::String("requested_minutes"), r.requested_minutes), json__kv(ben::String("reason"), r.reason), json__kv(ben::String("created_at"), r.created_at))));
  } }
  BEN_TRACE_LINE(66);
  auto kids = daemon__sqlite_list_kids(pool);
  BEN_TRACE_LINE(67);
  ben::Array<ben::String> user_items;
  BEN_TRACE_LINE(68);
  { auto __ben_iter = kids;
  for (const auto& uname : __ben_iter) {
    auto uid = storage__user_id_of(pool, uname);
    auto allowances = storage__get_allowances(pool, uid);
    int64_t lim = (-static_cast<int64_t>(1LL));
    if (((now.weekday >= static_cast<int64_t>(0LL)) && (now.weekday < __ben_field_or_len(allowances)))) {
      lim = allowances[now.weekday];
    }
    auto bonus = storage__get_bonus(pool, uid, now.date_str);
    auto used = storage__get_used_today(pool, uid, now.date_str);
    auto p = Policy{uname, now.date_str, lim, bonus, storage__get_downtime(pool, uid), false, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)};
    auto dec = policy__evaluate(true, p, now.date_str, now.weekday, now.minutes, used);
    int64_t left_val = (-static_cast<int64_t>(1LL));
    if (dec.has_limit) {
      left_val = dec.remaining_minutes;
    }
    user_items.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("username"), uname), json__kv(ben::String("name"), uname), json__kv_int(ben::String("used_today"), used), json__kv_int(ben::String("bonus"), bonus), json__kv_int(ben::String("time_left"), left_val), (ben::String("\"decision\":") + ben::to_str(policy__decision_to_json(dec))))));
  } }
  BEN_TRACE_LINE(98);
  auto clients = storage__list_clients(pool);
  BEN_TRACE_LINE(99);
  ben::Array<ben::String> cl_items;
  BEN_TRACE_LINE(100);
  { auto __ben_iter = clients;
  for (const auto& c : __ben_iter) {
    cl_items.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("hostname"), c.hostname), json__kv(ben::String("last_seen"), c.last_seen))));
  } }
  BEN_TRACE_LINE(105);
  auto wifi_en = (storage__get_setting(pool, ben::String("wifi_enabled"), ben::String("0")) == ben::String("1"));
  BEN_TRACE_LINE(106);
  auto wifi_url = storage__get_setting(pool, ben::String("wifi_url"), ben::String("http://192.168.1.1"));
  BEN_TRACE_LINE(107);
  auto wifi_user = storage__get_setting(pool, ben::String("wifi_user"), ben::String("admin"));
  BEN_TRACE_LINE(108);
  auto wifi_pw = storage__get_setting(pool, ben::String("wifi_password"), ben::String(""));
  BEN_TRACE_LINE(109);
  auto wifi_json = json__obj(ben::make_arr_or_tup(json__kv_bool(ben::String("enabled"), wifi_en), json__kv(ben::String("router_url"), wifi_url), json__kv(ben::String("router_user"), wifi_user), json__kv_bool(ben::String("password_set"), (!wifi_pw.empty()))));
  BEN_TRACE_LINE(115);
  return json__obj(ben::make_arr_or_tup(json__kv(ben::String("today"), now.date_str), (ben::String("\"pending_requests\":") + ben::to_str(json__arr(req_items))), (ben::String("\"users\":") + ben::to_str(json__arr(user_items))), (ben::String("\"clients\":") + ben::to_str(json__arr(cl_items))), (ben::String("\"wifi\":") + ben::to_str(wifi_json))));
}

HttpResponse web_server__handle_request(const SqlitePool& pool, const HttpRequest& req) {
  BEN_TRACE_FN("web_server__handle_request", "src/web_server.ben", 123);
  BEN_TRACE_LINE(124);
  auto p = req.path;
  BEN_TRACE_LINE(125);
  auto m = req.method;
  BEN_TRACE_LINE(126);
  if ((p == ben::String("/healthz"))) {
    return http__http_text(static_cast<int64_t>(200LL), ben::String("ok"));
  }
  BEN_TRACE_LINE(128);
  if (((p == ben::String("/api/login")) && (m == ben::String("POST")))) {
    auto j = json__parse(req.body);
    auto pw = ben::or_else(Json__as_str(Json__get(j, ben::String("password"))), ben::String(""));
    auto stored = storage__get_setting(pool, ben::String("admin_password_hash"), ben::or_else(ben::env_get(ben::String("SCREENTIME_ADMIN_PASSWORD_HASH")), ben::String("")));
    if (((!stored.empty()) && storage__verify_password(stored, pw))) {
      return http__http_json(static_cast<int64_t>(200LL), ben::String("{\"ok\":true}"));
    }
    return http__http_json(static_cast<int64_t>(401LL), ben::String("{\"error\":\"unauthorized\"}"));
  }
  BEN_TRACE_LINE(135);
  if (((p == ben::String("/api/logout")) && (m == ben::String("POST")))) {
    return http__http_json(static_cast<int64_t>(204LL), ben::String(""));
  }
  BEN_TRACE_LINE(137);
  if (((p == ben::String("/api/password")) && (m == ben::String("POST")))) {
    auto j = json__parse(req.body);
    auto new_pw = ben::or_else(Json__as_str(Json__get(j, ben::String("new"))), ben::String(""));
    if ((__ben_field_or_len(new_pw) < storage__MIN_PASSWORD_CHARS())) {
      return http__http_json(static_cast<int64_t>(400LL), ben::String("{\"error\":\"password too short\"}"));
    }
    storage__set_setting(pool, ben::String("admin_password_hash"), storage__hash_password(new_pw));
    return http__http_json(static_cast<int64_t>(200LL), ben::String("{\"ok\":true}"));
  }
  BEN_TRACE_LINE(144);
  if ((p == ben::String("/api/keepalive"))) {
    return http__http_json(static_cast<int64_t>(204LL), ben::String(""));
  }
  BEN_TRACE_LINE(146);
  if ((p == ben::String("/api/overview"))) {
    return http__http_json(static_cast<int64_t>(200LL), web_server__overview_json(pool));
  }
  BEN_TRACE_LINE(148);
  if ((p == ben::String("/api/history"))) {
    return http__http_json(static_cast<int64_t>(200LL), ben::String("{\"days\":[]}"));
  }
  BEN_TRACE_LINE(150);
  if (((p == ben::String("/api/users")) && (m == ben::String("POST")))) {
    auto j = json__parse(req.body);
    auto uname = ben::or_else(Json__as_str(Json__get(j, ben::String("username"))), ben::String(""));
    if (uname.empty()) {
      return http__http_json(static_cast<int64_t>(400LL), ben::String("{\"error\":\"missing username\"}"));
    }
    (void)(storage__ensure_user(pool, uname, static_cast<int64_t>(120LL), uname));
    return http__http_json(static_cast<int64_t>(200LL), ben::String("{\"ok\":true}"));
  }
  BEN_TRACE_LINE(157);
  if (((p == ben::String("/api/requests")) && (m == ben::String("GET")))) {
    auto reqs = storage__list_pending_requests(pool);
    ben::Array<ben::String> arr;
    { auto __ben_iter = reqs;
    for (const auto& r : __ben_iter) {
      arr.push_back(json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("id"), r.id), json__kv(ben::String("username"), r.username), json__kv_int(ben::String("requested_minutes"), r.requested_minutes), json__kv(ben::String("reason"), r.reason))));
    } }
    return http__http_json(static_cast<int64_t>(200LL), json__arr(arr));
  }
  BEN_TRACE_LINE(163);
  if ((ben::str_starts_with(p, ben::String("/api/requests/")) && ben::str_ends_with(p, ben::String("/resolve")))) {
    auto segs = ben::str_split(p, ben::String("/"));
    if ((__ben_field_or_len(segs) >= static_cast<int64_t>(4LL))) {
      auto rid = string__parse_i64(ben::get_idx<3>(segs), (-static_cast<int64_t>(1LL)));
      auto j = json__parse(req.body);
      auto mins = ben::or_else(Json__as_i64(Json__get(j, ben::String("minutes"))), static_cast<int64_t>(0LL));
      if (((rid >= static_cast<int64_t>(0LL)) && storage__resolve_request_db(pool, rid, mins))) {
        return http__http_json(static_cast<int64_t>(200LL), ben::String("{\"ok\":true}"));
      }
    }
    return http__http_json(static_cast<int64_t>(404LL), ben::String("{\"error\":\"request not found\"}"));
  }
  BEN_TRACE_LINE(172);
  if (((p == ben::String("/api/clients")) && (m == ben::String("GET")))) {
    auto cls = storage__list_clients(pool);
    ben::Array<ben::String> arr;
    { auto __ben_iter = cls;
    for (const auto& c : __ben_iter) {
      arr.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("hostname"), c.hostname), json__kv(ben::String("last_seen"), c.last_seen))));
    } }
    return http__http_json(static_cast<int64_t>(200LL), json__arr(arr));
  }
  BEN_TRACE_LINE(178);
  if (((p == ben::String("/api/clients")) && (m == ben::String("POST")))) {
    auto j = json__parse(req.body);
    auto host = ben::or_else(Json__as_str(Json__get(j, ben::String("hostname"))), ben::String(""));
    if (host.empty()) {
      return http__http_json(static_cast<int64_t>(400LL), ben::String("{\"error\":\"missing hostname\"}"));
    }
    auto tok = storage__add_client(pool, host);
    return http__http_json(static_cast<int64_t>(200LL), json__obj(ben::make_arr_or_tup(json__kv(ben::String("hostname"), host), json__kv(ben::String("token"), tok))));
  }
  BEN_TRACE_LINE(185);
  if ((p == ben::String("/api/client/policy"))) {
    auto j = json__parse(req.body);
    auto uname = ben::or_else(Json__as_str(Json__get(j, ben::String("username"))), ben::String(""));
    auto uid = storage__user_id_of(pool, uname);
    if ((uid < static_cast<int64_t>(0LL))) {
      return http__http_json(static_cast<int64_t>(404LL), ben::String("{\"error\":\"unknown user\"}"));
    }
    auto now = storage__current_local_now();
    auto allowances = storage__get_allowances(pool, uid);
    int64_t lim = (-static_cast<int64_t>(1LL));
    if (((now.weekday >= static_cast<int64_t>(0LL)) && (now.weekday < __ben_field_or_len(allowances)))) {
      lim = allowances[now.weekday];
    }
    auto bonus = storage__get_bonus(pool, uid, now.date_str);
    return http__http_json(static_cast<int64_t>(200LL), json__obj(ben::make_arr_or_tup(json__kv(ben::String("username"), uname), json__kv(ben::String("day"), now.date_str), json__kv_int(ben::String("daily_allowance_minutes"), lim), json__kv_int(ben::String("bonus_minutes"), bonus))));
  }
  BEN_TRACE_LINE(203);
  if (((p == ben::String("/api/client/usage")) && (m == ben::String("POST")))) {
    auto j = json__parse(req.body);
    auto uname = ben::or_else(Json__as_str(Json__get(j, ben::String("username"))), ben::String(""));
    auto host = ben::or_else(Json__as_str(Json__get(j, ben::String("host"))), ben::String("unknown"));
    auto day = ben::or_else(Json__as_str(Json__get(j, ben::String("day"))), storage__current_local_now().date_str);
    auto mins = ben::or_else(Json__as_i64(Json__get(j, ben::String("active_minutes"))), static_cast<int64_t>(0LL));
    auto uid = storage__ensure_user(pool, uname, static_cast<int64_t>(120LL), uname);
    if ((uid >= static_cast<int64_t>(0LL))) {
      storage__record_usage(pool, uid, day, host, mins);
    }
    return http__http_json(static_cast<int64_t>(200LL), ben::String("{\"ok\":true}"));
  }
  BEN_TRACE_LINE(213);
  if ((p == ben::String("/api/client/accounts"))) {
    return http__http_json(static_cast<int64_t>(200LL), ben::String("{\"limited\":[]}"));
  }
  BEN_TRACE_LINE(215);
  if (((p == ben::String("/api/push/subscribe")) && (m == ben::String("POST")))) {
    auto j = json__parse(req.body);
    auto ep = ben::or_else(Json__as_str(Json__get(j, ben::String("endpoint"))), ben::String(""));
    auto lbl = ben::or_else(Json__as_str(Json__get(j, ben::String("label"))), ben::String("Browser"));
    if ((!ep.empty())) {
      (void)(sqlite__exec(pool.db, (ben::String("INSERT INTO push_subscriptions (endpoint, label, raw_json) VALUES (") + ben::to_str(sqlite__sql_quote(ep)) + ben::String(", ") + ben::to_str(sqlite__sql_quote(lbl)) + ben::String(", ") + ben::to_str(sqlite__sql_quote(req.body)) + ben::String(") ON CONFLICT(endpoint) DO UPDATE SET raw_json = excluded.raw_json;"))));
    }
    return http__http_json(static_cast<int64_t>(200LL), ben::String("{\"ok\":true}"));
  }
  BEN_TRACE_LINE(222);
  if ((p == ben::String("/api/wifi"))) {
    auto en = (storage__get_setting(pool, ben::String("wifi_enabled"), ben::String("0")) == ben::String("1"));
    auto u = storage__get_setting(pool, ben::String("wifi_url"), ben::String("http://192.168.1.1"));
    auto usr = storage__get_setting(pool, ben::String("wifi_user"), ben::String("admin"));
    return http__http_json(static_cast<int64_t>(200LL), json__obj(ben::make_arr_or_tup(json__kv_bool(ben::String("enabled"), en), json__kv(ben::String("router_url"), u), json__kv(ben::String("router_user"), usr))));
  }
  BEN_TRACE_LINE(227);
  if (((p == ben::String("/api/wifi/test")) && (m == ben::String("POST")))) {
    auto u = storage__get_setting(pool, ben::String("wifi_url"), ben::String("http://192.168.1.1"));
    auto usr = storage__get_setting(pool, ben::String("wifi_user"), ben::String("admin"));
    auto pw = storage__get_setting(pool, ben::String("wifi_password"), ben::String(""));
    auto res = daemon__run_router_script(ben::String("status"), storage__DEFAULT_STATUS_SCRIPT(), u, usr, pw);
    return http__http_json(static_cast<int64_t>(200LL), json__obj(ben::make_arr_or_tup(json__kv_bool(ben::String("ok"), res.ok), json__kv(ben::String("message"), __ben_field_or_msg(res)))));
  }
  BEN_TRACE_LINE(233);
  if (ben::str_starts_with(p, ben::String("/r/"))) {
    return http__http_html(static_cast<int64_t>(200LL), ben::String("<!doctype html><html><body><h1>Screen time request</h1><p>Grant +15 / +30 / +45 / +60 / No</p></body></html>"));
  }
  BEN_TRACE_LINE(235);
  if (ben::str_starts_with(p, ben::String("/act/"))) {
    auto segs = ben::str_split(p, ben::String("/"));
    if ((__ben_field_or_len(segs) >= static_cast<int64_t>(5LL))) {
      auto rid = string__parse_i64(ben::get_idx<2>(segs), (-static_cast<int64_t>(1LL)));
      auto mins = string__parse_i64(ben::get_idx<4>(segs), static_cast<int64_t>(0LL));
      if ((rid >= static_cast<int64_t>(0LL))) {
        (void)(storage__resolve_request_db(pool, rid, mins));
        return http__http_html(static_cast<int64_t>(200LL), (ben::String("<!doctype html><html><body><h1>Done</h1><p>Updated request ") + ben::to_str(rid) + ben::String(" (") + ben::to_str(mins) + ben::String(" min)</p></body></html>")));
      }
    }
    return http__http_html(static_cast<int64_t>(404LL), ben::String("Not found"));
  }
  BEN_TRACE_LINE(244);
  if (((p == ben::String("/")) || (p == ben::String("/screentime/login")))) {
    return http__http_html(static_cast<int64_t>(200LL), web_server__render_spa_html(pool));
  }
  BEN_TRACE_LINE(246);
  return http__http_json(static_cast<int64_t>(404LL), ben::String("{\"error\":\"not found\"}"));
}

int64_t web_server__serve_http(const SqlitePool& pool, const ben::String& host, int64_t port, bool once) {
  BEN_TRACE_FN("web_server__serve_http", "src/web_server.ben", 248);
  BEN_TRACE_LINE(249);
  auto lfd = ben::or_else(net__net_listen(host, port), (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(250);
  if ((lfd < static_cast<int64_t>(0LL))) {
    ben::print((ben::String("screentime-server: failed to listen on ") + ben::to_str(host) + ben::String(":") + ben::to_str(port)));
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(253);
  ben::print((ben::String("screentime-server: listening on http://") + ben::to_str(host) + ben::String(":") + ben::to_str(port)));
  BEN_TRACE_LINE(254);
  auto etag = (ben::String("\"") + ben::to_str(hash__ca_hash_str(ben::String("screentime-ui-v1"))) + ben::String("\""));
  BEN_TRACE_LINE(255);
  while (true) {
    auto cfd = ben::or_else(net__net_accept(lfd), (-static_cast<int64_t>(1LL)));
    if ((cfd < static_cast<int64_t>(0LL))) {
      break;
    }
    auto raw = net__net_read(cfd, static_cast<int64_t>(65536LL));
    if ((!raw.empty())) {
      auto req = http__http_parse_request(raw);
      auto resp = web_server__handle_request(pool, req);
      auto wire = web_server__format_http_with_sec(resp, etag);
      (void)(net__net_write(cfd, wire));
    }
    net__net_close(cfd);
    if (once) {
      break;
    }
  }
  BEN_TRACE_LINE(268);
  net__net_close(lfd);
  BEN_TRACE_LINE(269);
  return static_cast<int64_t>(0LL);
}

