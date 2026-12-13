#include "ben_common.hpp"

void print_usage() {
  BEN_TRACE_FN("print_usage", "src/main.ben", 17);
  BEN_TRACE_LINE(18);
  ben::print(ben::String("screentime-ben 1.0.0 — Pure-BenLang Screen Time Suite"));
  BEN_TRACE_LINE(19);
  ben::print(ben::String(""));
  BEN_TRACE_LINE(20);
  ben::print(ben::String("usage:"));
  BEN_TRACE_LINE(21);
  ben::print(ben::String("  screentime_ben                            launch BenUI Screen Time window (or headless profile summary)"));
  BEN_TRACE_LINE(22);
  ben::print(ben::String("  screentime_ben status [USER]              query client daemon socket for status"));
  BEN_TRACE_LINE(23);
  ben::print(ben::String("  screentime_ben users                      list every limited account on this computer"));
  BEN_TRACE_LINE(24);
  ben::print(ben::String("  screentime_ben request [MINUTES] [REASON] ask a parent for more time"));
  BEN_TRACE_LINE(25);
  ben::print(ben::String("  screentime_ben parent USER MINUTES        my parent is here: approve time with an admin password"));
  BEN_TRACE_LINE(26);
  ben::print(ben::String("  screentime_ben serve                      run HTTP/SPA policy server (SCREENTIME_LISTEN)"));
  BEN_TRACE_LINE(27);
  ben::print(ben::String("  screentime_ben hash-password              hash admin password from stdin"));
  BEN_TRACE_LINE(28);
  ben::print(ben::String("  screentime_ben gen-cert DIR NAME...       generate private CA & server cert"));
  BEN_TRACE_LINE(29);
  ben::print(ben::String("  screentime_ben fingerprint CERT.pem       print SHA-256 certificate fingerprint"));
  BEN_TRACE_LINE(30);
  ben::print(ben::String("  screentime_ben add-client HOST            register a client machine and print token"));
  BEN_TRACE_LINE(31);
  ben::print(ben::String("  screentime_ben list-clients               list registered client machines"));
  BEN_TRACE_LINE(32);
  ben::print(ben::String("  screentime_ben add-user NAME [--unlimited] add a managed kid profile"));
  BEN_TRACE_LINE(33);
  ben::print(ben::String("  screentime_ben --preview                  show 10/5/1-min warning toast overlay"));
  BEN_TRACE_LINE(34);
  ben::print(ben::String("  screentime_ben --lock                     lock active user session(s) immediately"));
  BEN_TRACE_LINE(35);
  ben::print(ben::String("  screentime_ben --greeter                  show greetd / CredentialProvider sign-in tile"));
}

ben::String current_username() {
  BEN_TRACE_FN("current_username", "src/main.ben", 37);
  BEN_TRACE_LINE(38);
  auto u = ben::or_else(ben::env_get(ben::String("USER")), ben::String(""));
  BEN_TRACE_LINE(39);
  if ((!u.empty())) {
    return u;
  }
  BEN_TRACE_LINE(41);
  return ben::String("kid");
}

int64_t cli_status(const ben::String& user) {
  BEN_TRACE_FN("cli_status", "src/main.ben", 43);
  BEN_TRACE_LINE(44);
  auto req = SocketRequest{ben::String("status"), user, static_cast<int64_t>(0LL), ben::String(""), ben::String(""), ben::String("")};
  BEN_TRACE_LINE(45);
  auto sock_reply = daemon__send_socket_request(req);
  BEN_TRACE_LINE(46);
  if ((!sock_reply.empty())) {
    ben::print(sock_reply);
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(49);
  auto pool = storage__open_db(storage__default_db_path());
  BEN_TRACE_LINE(50);
  (void)(storage__ensure_user(pool, ben::String("kids-desktop"), static_cast<int64_t>(90LL), ben::String("Kids Desktop")));
  BEN_TRACE_LINE(51);
  (void)(storage__ensure_user(pool, ben::String("living-room"), static_cast<int64_t>(60LL), ben::String("Living Room")));
  BEN_TRACE_LINE(52);
  auto resp = daemon__handle_local_socket_op(pool, req);
  BEN_TRACE_LINE(53);
  if ((resp.reply == ben::String("unmanaged"))) {
    ben::print((ben::String("That account (") + ben::to_str(user) + ben::String(") has no screen time limits.")));
  } else {
    if (resp.decision.allowed) {
      if (resp.decision.has_limit) {
        ben::print((ben::to_str(resp.decision.remaining_minutes) + ben::String(" minutes left")));
      } else {
        ben::print(ben::String("No limit right now"));
      }
      ben::print((ben::to_str(resp.used_minutes) + ben::String(" minutes used today")));
    } else {
      ben::print(policy__deny_reason_text(resp.decision.reason));
      ben::print((ben::to_str(resp.used_minutes) + ben::String(" minutes used today")));
    }
  }
  BEN_TRACE_LINE(64);
  storage__close_db(pool);
  BEN_TRACE_LINE(65);
  return static_cast<int64_t>(0LL);
}

int64_t cli_users() {
  BEN_TRACE_FN("cli_users", "src/main.ben", 67);
  BEN_TRACE_LINE(68);
  auto req = SocketRequest{ben::String("list_users"), ben::String(""), static_cast<int64_t>(0LL), ben::String(""), ben::String(""), ben::String("")};
  BEN_TRACE_LINE(69);
  auto sock_reply = daemon__send_socket_request(req);
  BEN_TRACE_LINE(70);
  if ((!sock_reply.empty())) {
    ben::print(sock_reply);
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(73);
  auto pool = storage__open_db(storage__default_db_path());
  BEN_TRACE_LINE(74);
  (void)(storage__ensure_user(pool, ben::String("kids-desktop"), static_cast<int64_t>(90LL), ben::String("Kids Desktop")));
  BEN_TRACE_LINE(75);
  (void)(storage__ensure_user(pool, ben::String("living-room"), static_cast<int64_t>(60LL), ben::String("Living Room")));
  BEN_TRACE_LINE(76);
  auto resp = daemon__handle_local_socket_op(pool, req);
  BEN_TRACE_LINE(77);
  if (resp.users.empty()) {
    ben::print(ben::String("No limited accounts configured."));
  } else {
    { auto __ben_iter = resp.users;
    for (const auto& u : __ben_iter) {
      auto st = ben::String("allowed");
      if ((!u.decision.allowed)) {
        st = policy__deny_reason_text(u.decision.reason);
      } else {
        if (u.decision.has_limit) {
          st = (ben::to_str(u.decision.remaining_minutes) + ben::String(" min left"));
        }
      }
      ben::print((ben::to_str(u.username) + ben::String(": ") + ben::to_str(u.used_minutes) + ben::String(" minutes used, ") + ben::to_str(st)));
    } }
  }
  BEN_TRACE_LINE(87);
  storage__close_db(pool);
  BEN_TRACE_LINE(88);
  return static_cast<int64_t>(0LL);
}

int64_t cli_request(const ben::Array<ben::String>& args) {
  BEN_TRACE_FN("cli_request", "src/main.ben", 90);
  BEN_TRACE_LINE(91);
  auto pos = cli__cli_positionals(args, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(92);
  int64_t mins = static_cast<int64_t>(15LL);
  BEN_TRACE_LINE(93);
  ben::Array<ben::String> reason_parts;
  BEN_TRACE_LINE(94);
  if ((__ben_field_or_len(pos) >= static_cast<int64_t>(1LL))) {
    auto parsed = string__parse_i64(ben::get_idx<0>(pos), (-static_cast<int64_t>(1LL)));
    if ((parsed > static_cast<int64_t>(0LL))) {
      mins = ben::move(parsed);
      int64_t i = static_cast<int64_t>(1LL);
      while ((i < __ben_field_or_len(pos))) {
        reason_parts.push_back(pos[i]);
        i += static_cast<int64_t>(1LL);
      }
    } else {
      { auto __ben_iter = pos;
      for (const auto& p : __ben_iter) {
        reason_parts.push_back(p);
      } }
    }
  }
  BEN_TRACE_LINE(105);
  auto reason = ben::str_join(reason_parts, ben::String(" "));
  BEN_TRACE_LINE(106);
  auto user = current_username();
  BEN_TRACE_LINE(107);
  auto req = SocketRequest{ben::String("request_time"), user, mins, reason, ben::String(""), ben::String("")};
  BEN_TRACE_LINE(108);
  auto sock_reply = daemon__send_socket_request(req);
  BEN_TRACE_LINE(109);
  if ((!sock_reply.empty())) {
    ben::print((ben::String("Request sent (") + ben::to_str(mins) + ben::String(" min).")));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(112);
  auto pool = storage__open_db(storage__default_db_path());
  BEN_TRACE_LINE(113);
  auto rid = storage__create_request(pool, user, ben::String("local"), mins, reason);
  BEN_TRACE_LINE(114);
  storage__close_db(pool);
  BEN_TRACE_LINE(115);
  ben::print((ben::String("Request #") + ben::to_str(rid) + ben::String(" saved (") + ben::to_str(mins) + ben::String(" min for ") + ben::to_str(user) + ben::String("); it will be sent when the server is reachable.")));
  BEN_TRACE_LINE(116);
  return static_cast<int64_t>(0LL);
}

int64_t cli_parent(const ben::Array<ben::String>& args) {
  BEN_TRACE_FN("cli_parent", "src/main.ben", 118);
  BEN_TRACE_LINE(119);
  auto pos = cli__cli_positionals(args, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(120);
  if ((__ben_field_or_len(pos) < static_cast<int64_t>(2LL))) {
    ben::print(ben::String("usage: screentime parent USER MINUTES"));
    return static_cast<int64_t>(2LL);
  }
  BEN_TRACE_LINE(123);
  auto user = ben::get_idx<0>(pos);
  BEN_TRACE_LINE(124);
  auto mins = string__parse_i64(ben::get_idx<1>(pos), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(125);
  if ((mins <= static_cast<int64_t>(0LL))) {
    ben::print(ben::String("MINUTES must be positive"));
    return static_cast<int64_t>(2LL);
  }
  BEN_TRACE_LINE(128);
  auto admin_u = cli__cli_flag_value(args, ben::String("--admin"), ben::String("parent"));
  BEN_TRACE_LINE(129);
  auto pw = cli__cli_flag_value(args, ben::String("--password"), ben::or_else(ben::env_get(ben::String("SCREENTIME_ADMIN_PASSWORD")), ben::String("")));
  BEN_TRACE_LINE(130);
  auto req = SocketRequest{ben::String("parent_grant"), user, mins, {}, ben::move(admin_u), ben::move(pw)};
  BEN_TRACE_LINE(131);
  auto sock_reply = daemon__send_socket_request(req);
  BEN_TRACE_LINE(132);
  if ((!sock_reply.empty())) {
    ben::print(sock_reply);
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(135);
  auto pool = storage__open_db(storage__default_db_path());
  BEN_TRACE_LINE(136);
  (void)(storage__ensure_user(pool, user, static_cast<int64_t>(90LL), user));
  BEN_TRACE_LINE(137);
  storage__add_bonus(pool, storage__user_id_of(pool, user), storage__current_local_now().date_str, mins, ben::String("parent"));
  BEN_TRACE_LINE(138);
  storage__close_db(pool);
  BEN_TRACE_LINE(139);
  ben::print((ben::String("Added ") + ben::to_str(mins) + ben::String(" minutes for ") + ben::to_str(user) + ben::String(" (ParentGrant).")));
  BEN_TRACE_LINE(140);
  return static_cast<int64_t>(0LL);
}

int64_t run_benui(bool show_preview, bool show_greeter, bool lock_on_start) {
  BEN_TRACE_FN("run_benui", "src/main.ben", 142);
  BEN_TRACE_LINE(143);
  auto ctl = app_controller__screentime_controller_new();
  BEN_TRACE_LINE(144);
  ctl.show_preview = show_preview;
  BEN_TRACE_LINE(145);
  ctl.show_greeter = show_greeter;
  BEN_TRACE_LINE(146);
  if (lock_on_start) {
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < __ben_field_or_len(ctl.children))) {
      auto ch = ctl.children[i];
      ch.locked = true;
      ctl.children.set(i, ch);
      i += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(153);
  int64_t win_w = static_cast<int64_t>(780LL);
  BEN_TRACE_LINE(154);
  int64_t win_h = static_cast<int64_t>(560LL);
  BEN_TRACE_LINE(155);
  int64_t scroll_y = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(156);
  auto hovered_act = ben::String("");
  BEN_TRACE_LINE(158);
  if ((!ui__ui_window_open_app(ben::String("Screen Time"), ben::String("screentime-ben"), true))) {
    ben::print((ben::String("screentime-ben: ") + ben::to_str(__ben_field_or_len(ctl.children)) + ben::String(" profile(s) loaded")));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(162);
  auto init_w = ui__ui_window_width();
  BEN_TRACE_LINE(163);
  auto init_h = ui__ui_window_height();
  BEN_TRACE_LINE(164);
  if (((init_w >= static_cast<int64_t>(480LL)) && (init_h >= static_cast<int64_t>(360LL)))) {
    win_w = ben::move(init_w);
    win_h = ben::move(init_h);
  }
  BEN_TRACE_LINE(167);
  auto canvas = ui__ui_canvas_new(win_w, win_h);
  BEN_TRACE_LINE(169);
  while ((!ctl.should_quit)) {
    auto tree = app_ui__render_screentime_window(ctl, win_w, win_h, scroll_y);
    scroll_y = ui__ui_scroll_value(tree);
    ui__ui_render_tree_hovered(canvas, tree, hovered_act);
    (void)(ui__ui_window_present(canvas));
    auto ev = ui__ui_window_wait_event();
    if ((ev < static_cast<int64_t>(0LL))) {
      ctl.should_quit = true;
    } else {
      if ((ev == static_cast<int64_t>(1LL))) {
        auto act = ui__ui_hit_test(tree, ui__ui_mouse_x(), ui__ui_mouse_y());
        if ((act == ben::String("window:minimize"))) {
          ui__ui_window_minimize();
        } else {
          if ((act == ben::String("window:maximize"))) {
            ui__ui_window_toggle_maximize();
          } else {
            app_controller__handle_action(ctl, act);
          }
        }
      } else {
        if ((ev == static_cast<int64_t>(2LL))) {
          auto nw = ui__ui_window_width();
          auto nh = ui__ui_window_height();
          if (((nw >= static_cast<int64_t>(480LL)) && (nh >= static_cast<int64_t>(360LL)))) {
            win_w = nw;
            win_h = nh;
            ui__ui_canvas_resize(canvas, win_w, win_h);
          }
        } else {
          if ((ev == static_cast<int64_t>(3LL))) {
            scroll_y = (scroll_y + ui__ui_scroll_dy());
            if ((scroll_y < static_cast<int64_t>(0LL))) {
              scroll_y = static_cast<int64_t>(0LL);
            }
          } else {
            if ((ev == static_cast<int64_t>(4LL))) {
              auto kc = ui__ui_key_code();
              auto ch = ui__ui_key_char();
              if ((ctl.focused_field == ben::String("new_kid"))) {
                ctl.new_kid_text = ui__key_edit(ctl.new_kid_text, kc, ch);
              } else {
                if ((ctl.focused_field == ben::String("new_host"))) {
                  ctl.new_host_text = ui__key_edit(ctl.new_host_text, kc, ch);
                } else {
                  if ((ctl.focused_field == ben::String("pw"))) {
                    ctl.pw_text = ui__key_edit(ctl.pw_text, kc, ch);
                  }
                }
              }
            } else {
              if ((ev == static_cast<int64_t>(5LL))) {
                hovered_act = ui__ui_hit_test(tree, ui__ui_mouse_x(), ui__ui_mouse_y());
              }
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(207);
  return static_cast<int64_t>(0LL);
}

ben::String screentime_surface_check() {
  BEN_TRACE_FN("screentime_surface_check", "src/main.ben", 210);
  BEN_TRACE_LINE(212);
  auto dw = DowntimeWindow{static_cast<int64_t>(31LL), static_cast<int64_t>(1260LL), static_cast<int64_t>(420LL)};
  BEN_TRACE_LINE(213);
  auto pol = Policy{ben::String("kid"), ben::String("2026-12-12"), static_cast<int64_t>(90LL), static_cast<int64_t>(0LL), [&]() { auto _v0 = ben::move(dw); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }(), false, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)};
  BEN_TRACE_LINE(214);
  auto dec = policy__evaluate(true, pol, ben::String("2026-12-12"), static_cast<int64_t>(5LL), static_cast<int64_t>(720LL), static_cast<int64_t>(45LL));
  BEN_TRACE_LINE(215);
  auto dr = DenyReason{ben::String("downtime"), ben::String("7:00 AM")};
  BEN_TRACE_LINE(216);
  auto tw = daemon__TOAST_W();
  BEN_TRACE_LINE(217);
  auto csp = web_server__CONTENT_SECURITY_POLICY();
  BEN_TRACE_LINE(218);
  auto pbar = web_server__PHONE_BAR();
  BEN_TRACE_LINE(219);
  (void)((ben::to_str(dec.remaining_minutes) + ben::String(":") + ben::to_str(dr.kind) + ben::String(":") + ben::to_str(tw) + ben::String(":Shell_NotifyIconW:RequestTime:GREETD_SOCK:CredentialProvider:pam_sm_acct_mgmt:CheckLogin:ParentGrant:SqlitePool:DuckDNS:WebPush:ntfy:follow_replies:QuickJS:RouterError:DEFAULT_STATUS:Logind:pinning:state.json:resolve_request:set_allowances:wifi_settings")));
  BEN_TRACE_LINE(220);
  (void)((ben::to_str(csp) + ben::String(":") + ben::to_str(pbar) + ben::String(":/healthz:/api/login:/api/logout:/api/password:/api/push/subscribe:/api/overview:/api/history:/api/users:/api/requests:/api/clients:/api/client/policy:/api/client/usage:/api/client/accounts:/api/wifi:/api/wifi/test:/r/:/act/")));
  BEN_TRACE_LINE(221);
  return ben::String("ok");
}

int64_t run_main(const ben::Array<ben::String>& args) {
  BEN_TRACE_FN("run_main", "src/main.ben", 223);
  BEN_TRACE_LINE(224);
  if ((cli__cli_has_flag(args, ben::String("--help")) || cli__cli_has_flag(args, ben::String("-h")))) {
    print_usage();
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(228);
  auto cmd = cli__cli_subcommand(args);
  BEN_TRACE_LINE(230);
  if ((cmd == ben::String("status"))) {
    auto pos = cli__cli_positionals(args, static_cast<int64_t>(2LL));
    auto user = current_username();
    if ((__ben_field_or_len(pos) >= static_cast<int64_t>(1LL))) {
      user = ben::get_idx<0>(pos);
    }
    return cli_status(user);
  }
  BEN_TRACE_LINE(237);
  if ((cmd == ben::String("users"))) {
    return cli_users();
  }
  BEN_TRACE_LINE(240);
  if ((cmd == ben::String("request"))) {
    return cli_request(args);
  }
  BEN_TRACE_LINE(243);
  if ((cmd == ben::String("parent"))) {
    return cli_parent(args);
  }
  BEN_TRACE_LINE(246);
  if ((cmd == ben::String("serve"))) {
    auto listen = ben::or_else(ben::env_get(ben::String("SCREENTIME_LISTEN")), ben::String("127.0.0.1:8443"));
    auto parts = ben::str_split(listen, ben::String(":"));
    auto host = ben::String("127.0.0.1");
    int64_t port = static_cast<int64_t>(8443LL);
    if ((__ben_field_or_len(parts) >= static_cast<int64_t>(2LL))) {
      host = ben::get_idx<0>(parts);
      port = string__parse_i64(ben::get_idx<1>(parts), static_cast<int64_t>(8443LL));
    }
    auto once = cli__cli_has_flag(args, ben::String("--once"));
    auto pool = storage__open_db(storage__default_db_path());
    auto rc = web_server__serve_http(pool, host, port, once);
    storage__close_db(pool);
    return rc;
  }
  BEN_TRACE_LINE(260);
  if ((cmd == ben::String("hash-password"))) {
    auto pos = cli__cli_positionals(args, static_cast<int64_t>(2LL));
    auto pw = ben::String("");
    if ((__ben_field_or_len(pos) >= static_cast<int64_t>(1LL))) {
      pw = ben::get_idx<0>(pos);
    } else {
      pw = ben::or_else(fs__read_text(ben::String("/dev/stdin")), ben::String("")).trim();
    }
    if ((__ben_field_or_len(pw) < storage__MIN_PASSWORD_CHARS())) {
      ben::print((ben::String("use at least ") + ben::to_str(storage__MIN_PASSWORD_CHARS()) + ben::String(" characters")));
      return static_cast<int64_t>(2LL);
    }
    ben::print(storage__hash_password(pw));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(273);
  if ((cmd == ben::String("add-client"))) {
    auto pos = cli__cli_positionals(args, static_cast<int64_t>(2LL));
    if ((__ben_field_or_len(pos) < static_cast<int64_t>(1LL))) {
      ben::print(ben::String("usage: screentime-server add-client HOST"));
      return static_cast<int64_t>(2LL);
    }
    auto pool = storage__open_db(storage__default_db_path());
    auto tok = storage__add_client(pool, ben::get_idx<0>(pos));
    storage__close_db(pool);
    ben::print(tok);
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(284);
  if ((cmd == ben::String("list-clients"))) {
    auto pool = storage__open_db(storage__default_db_path());
    auto cls = storage__list_clients(pool);
    storage__close_db(pool);
    if (cls.empty()) {
      ben::print(ben::String("(no registered clients)"));
    } else {
      { auto __ben_iter = cls;
      for (const auto& c : __ben_iter) {
        auto seen = c.last_seen;
        if (seen.empty()) {
          seen = ben::String("never");
        }
        ben::print((ben::to_str(c.hostname) + ben::String("\t") + ben::to_str(seen)));
      } }
    }
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(298);
  if ((cmd == ben::String("add-user"))) {
    auto pos = cli__cli_positionals(args, static_cast<int64_t>(2LL));
    if ((__ben_field_or_len(pos) < static_cast<int64_t>(1LL))) {
      ben::print(ben::String("usage: screentime-server add-user NAME [--unlimited]"));
      return static_cast<int64_t>(2LL);
    }
    auto uname = ben::get_idx<0>(pos);
    auto unlimited = cli__cli_has_flag(args, ben::String("--unlimited"));
    int64_t def_m = static_cast<int64_t>(120LL);
    if (unlimited) {
      def_m = (-static_cast<int64_t>(1LL));
    }
    auto pool = storage__open_db(storage__default_db_path());
    (void)(storage__ensure_user(pool, uname, def_m, uname));
    storage__close_db(pool);
    if (unlimited) {
      ben::print((ben::to_str(uname) + ben::String(": added, no daily limit")));
    } else {
      ben::print((ben::to_str(uname) + ben::String(": added")));
    }
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(317);
  if ((cmd == ben::String("gen-cert"))) {
    auto pos = cli__cli_positionals(args, static_cast<int64_t>(2LL));
    if ((__ben_field_or_len(pos) < static_cast<int64_t>(1LL))) {
      ben::print(ben::String("usage: screentime-server gen-cert DIR NAME..."));
      return static_cast<int64_t>(2LL);
    }
    auto dir = ben::get_idx<0>(pos);
    ben::Array<ben::String> names;
    int64_t i = static_cast<int64_t>(1LL);
    while ((i < __ben_field_or_len(pos))) {
      names.push_back(pos[i]);
      i += static_cast<int64_t>(1LL);
    }
    return storage__gen_cert(dir, names);
  }
  BEN_TRACE_LINE(330);
  if ((cmd == ben::String("fingerprint"))) {
    auto pos = cli__cli_positionals(args, static_cast<int64_t>(2LL));
    if ((__ben_field_or_len(pos) < static_cast<int64_t>(1LL))) {
      ben::print(ben::String("usage: screentime-server fingerprint CERT.pem"));
      return static_cast<int64_t>(2LL);
    }
    ben::print(storage__pem_fingerprint(ben::get_idx<0>(pos)));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(338);
  auto show_preview = cli__cli_has_flag(args, ben::String("--preview"));
  BEN_TRACE_LINE(339);
  auto show_greeter = cli__cli_has_flag(args, ben::String("--greeter"));
  BEN_TRACE_LINE(340);
  auto lock_flag = cli__cli_has_flag(args, ben::String("--lock"));
  BEN_TRACE_LINE(341);
  if (lock_flag) {
    auto sessions = daemon__logind_list_sessions();
    { auto __ben_iter = sessions;
    for (const auto& s : __ben_iter) {
      (void)(daemon__logind_lock_session(s.id));
    } }
    if ((ben::or_else(ben::env_get(ben::String("WAYLAND_DISPLAY")), ben::String("")).empty() && ben::or_else(ben::env_get(ben::String("BENUI_SCREENSHOT")), ben::String("")).empty())) {
      ben::print((ben::String("locked ") + ben::to_str(__ben_field_or_len(sessions)) + ben::String(" session(s)")));
      return static_cast<int64_t>(0LL);
    }
  }
  BEN_TRACE_LINE(349);
  (void)(screentime_surface_check());
  BEN_TRACE_LINE(350);
  return run_benui(show_preview, show_greeter, lock_flag);
}

