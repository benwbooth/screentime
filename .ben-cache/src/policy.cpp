#include "ben_common.hpp"

ben::String policy__CLIENT_SOCKET() {
  BEN_TRACE_FN("policy__CLIENT_SOCKET", "src/policy.ben", 6);
  BEN_TRACE_LINE(6);
  return ben::String("/run/screentime/client.sock");
}

ben::String policy__CLIENT_PIPE() {
  BEN_TRACE_FN("policy__CLIENT_PIPE", "src/policy.ben", 7);
  BEN_TRACE_LINE(7);
  return ben::String("\\\\.\\pipe\\screentime");
}

ben::Array<int64_t> policy__WARNING_THRESHOLDS() {
  BEN_TRACE_FN("policy__WARNING_THRESHOLDS", "src/policy.ben", 8);
  BEN_TRACE_LINE(8);
  return ben::make_arr_or_tup(static_cast<int64_t>(10LL), static_cast<int64_t>(5LL), static_cast<int64_t>(1LL));
}

ben::String policy__to_ascii_upper(const ben::String& s) {
  BEN_TRACE_FN("policy__to_ascii_upper", "src/policy.ben", 10);
  BEN_TRACE_LINE(11);
  auto out = ben::String("");
  BEN_TRACE_LINE(12);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(13);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(14);
  while ((i < n)) {
    auto b = ben::str_byte_at(s, i);
    if (((b >= static_cast<int64_t>(97LL)) && (b <= static_cast<int64_t>(122LL)))) {
      out += ben::str_from_byte((b - static_cast<int64_t>(32LL)));
    } else {
      out += ben::str_from_byte(b);
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(21);
  return out;
}

int64_t policy__parse_hhmm(const ben::String& s) {
  BEN_TRACE_FN("policy__parse_hhmm", "src/policy.ben", 24);
  BEN_TRACE_LINE(25);
  auto parts = ben::str_split(s, ben::String(":"));
  BEN_TRACE_LINE(26);
  if ((__ben_field_or_len(parts) < static_cast<int64_t>(2LL))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(28);
  auto h = string__parse_i64(ben::get_idx<0>(parts).trim(), (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(29);
  auto m = string__parse_i64(ben::get_idx<1>(parts).trim(), (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(30);
  if (((((h < static_cast<int64_t>(0LL)) || (h > static_cast<int64_t>(23LL))) || (m < static_cast<int64_t>(0LL))) || (m > static_cast<int64_t>(59LL)))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(32);
  return ((h * static_cast<int64_t>(60LL)) + m);
}

ben::String policy__fmt_hhmm(int64_t mins) {
  BEN_TRACE_FN("policy__fmt_hhmm", "src/policy.ben", 34);
  BEN_TRACE_LINE(35);
  auto m = mins;
  BEN_TRACE_LINE(36);
  if ((m < static_cast<int64_t>(0LL))) {
    m = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(38);
  m = (m % static_cast<int64_t>(1440LL));
  BEN_TRACE_LINE(39);
  auto h = (m / static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(40);
  auto mm = (m % static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(41);
  auto hs = ben::to_str(h);
  BEN_TRACE_LINE(42);
  if ((h < static_cast<int64_t>(10LL))) {
    hs = (ben::String("0") + ben::to_str(h));
  }
  BEN_TRACE_LINE(44);
  auto ms = ben::to_str(mm);
  BEN_TRACE_LINE(45);
  if ((mm < static_cast<int64_t>(10LL))) {
    ms = (ben::String("0") + ben::to_str(mm));
  }
  BEN_TRACE_LINE(47);
  return (ben::to_str(hs) + ben::String(":") + ben::to_str(ms));
}

ben::String policy__fmt_hhmm_12h(int64_t mins) {
  BEN_TRACE_FN("policy__fmt_hhmm_12h", "src/policy.ben", 49);
  BEN_TRACE_LINE(50);
  auto m = (((mins % static_cast<int64_t>(1440LL)) + static_cast<int64_t>(1440LL)) % static_cast<int64_t>(1440LL));
  BEN_TRACE_LINE(51);
  auto h24 = (m / static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(52);
  auto mm = (m % static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(53);
  auto ampm = ben::String("AM");
  BEN_TRACE_LINE(54);
  auto h12 = h24;
  BEN_TRACE_LINE(55);
  if ((h24 >= static_cast<int64_t>(12LL))) {
    ampm = ben::String("PM");
  }
  BEN_TRACE_LINE(57);
  if ((h24 == static_cast<int64_t>(0LL))) {
    h12 = static_cast<int64_t>(12LL);
  } else {
    if ((h24 > static_cast<int64_t>(12LL))) {
      h12 = (h24 - static_cast<int64_t>(12LL));
    }
  }
  BEN_TRACE_LINE(61);
  auto ms = ben::to_str(mm);
  BEN_TRACE_LINE(62);
  if ((mm < static_cast<int64_t>(10LL))) {
    ms = (ben::String("0") + ben::to_str(mm));
  }
  BEN_TRACE_LINE(64);
  return (ben::to_str(h12) + ben::String(":") + ben::to_str(ms) + ben::String(" ") + ben::to_str(ampm));
}

ben::String policy__fmt_minutes(int64_t m) {
  BEN_TRACE_FN("policy__fmt_minutes", "src/policy.ben", 66);
  BEN_TRACE_LINE(67);
  if ((m <= static_cast<int64_t>(0LL))) {
    return ben::String("0 min");
  }
  BEN_TRACE_LINE(69);
  auto h = (m / static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(70);
  auto rem = (m % static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(71);
  if ((h == static_cast<int64_t>(0LL))) {
    return (ben::to_str(rem) + ben::String(" min"));
  }
  BEN_TRACE_LINE(73);
  if ((rem == static_cast<int64_t>(0LL))) {
    return (ben::to_str(h) + ben::String(" h"));
  }
  BEN_TRACE_LINE(75);
  return (ben::to_str(h) + ben::String(" h ") + ben::to_str(rem) + ben::String(" min"));
}

ben::String policy__weekday_short(int64_t d) {
  BEN_TRACE_FN("policy__weekday_short", "src/policy.ben", 78);
  BEN_TRACE_LINE(79);
  if ((d == static_cast<int64_t>(0LL))) {
    return ben::String("Mon");
  }
  BEN_TRACE_LINE(81);
  if ((d == static_cast<int64_t>(1LL))) {
    return ben::String("Tue");
  }
  BEN_TRACE_LINE(83);
  if ((d == static_cast<int64_t>(2LL))) {
    return ben::String("Wed");
  }
  BEN_TRACE_LINE(85);
  if ((d == static_cast<int64_t>(3LL))) {
    return ben::String("Thu");
  }
  BEN_TRACE_LINE(87);
  if ((d == static_cast<int64_t>(4LL))) {
    return ben::String("Fri");
  }
  BEN_TRACE_LINE(89);
  if ((d == static_cast<int64_t>(5LL))) {
    return ben::String("Sat");
  }
  BEN_TRACE_LINE(91);
  return ben::String("Sun");
}

ben::String policy__weekday_letter(int64_t d) {
  BEN_TRACE_FN("policy__weekday_letter", "src/policy.ben", 93);
  BEN_TRACE_LINE(94);
  if ((d == static_cast<int64_t>(0LL))) {
    return ben::String("M");
  }
  BEN_TRACE_LINE(96);
  if ((d == static_cast<int64_t>(1LL))) {
    return ben::String("T");
  }
  BEN_TRACE_LINE(98);
  if ((d == static_cast<int64_t>(2LL))) {
    return ben::String("W");
  }
  BEN_TRACE_LINE(100);
  if ((d == static_cast<int64_t>(3LL))) {
    return ben::String("T");
  }
  BEN_TRACE_LINE(102);
  if ((d == static_cast<int64_t>(4LL))) {
    return ben::String("F");
  }
  BEN_TRACE_LINE(104);
  if ((d == static_cast<int64_t>(5LL))) {
    return ben::String("S");
  }
  BEN_TRACE_LINE(106);
  return ben::String("S");
}

bool policy__has_day(int64_t mask, int64_t weekday) {
  BEN_TRACE_FN("policy__has_day", "src/policy.ben", 108);
  BEN_TRACE_LINE(109);
  return ((mask & (static_cast<int64_t>(1LL) << weekday)) != static_cast<int64_t>(0LL));
}

bool policy__downtime_crosses_midnight(const DowntimeWindow& w) {
  BEN_TRACE_FN("policy__downtime_crosses_midnight", "src/policy.ben", 116);
  BEN_TRACE_LINE(117);
  return (w.end_min <= w.start_min);
}

int64_t policy__downtime_active_until_min(const DowntimeWindow& w, int64_t today_wd, int64_t now_min) {
  BEN_TRACE_FN("policy__downtime_active_until_min", "src/policy.ben", 120);
  BEN_TRACE_LINE(121);
  if ((policy__has_day(w.days_mask, today_wd) && (now_min >= w.start_min))) {
    if (policy__downtime_crosses_midnight(w)) {
      return (static_cast<int64_t>(1440LL) + w.end_min);
    }
    if ((now_min < w.end_min)) {
      return w.end_min;
    }
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(127);
  auto yesterday_wd = ((today_wd + static_cast<int64_t>(6LL)) % static_cast<int64_t>(7LL));
  BEN_TRACE_LINE(128);
  if (((policy__downtime_crosses_midnight(w) && policy__has_day(w.days_mask, yesterday_wd)) && (now_min < w.end_min))) {
    return w.end_min;
  }
  BEN_TRACE_LINE(130);
  BEN_TRACE_LINE(130);
  return (-static_cast<int64_t>(1LL));
}

int64_t policy__downtime_next_start_delta(const DowntimeWindow& w, int64_t today_wd, int64_t now_min) {
  BEN_TRACE_FN("policy__downtime_next_start_delta", "src/policy.ben", 133);
  BEN_TRACE_LINE(134);
  int64_t d = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(135);
  while ((d <= static_cast<int64_t>(7LL))) {
    auto wd = ((today_wd + d) % static_cast<int64_t>(7LL));
    if (policy__has_day(w.days_mask, wd)) {
      auto start_rel = ((d * static_cast<int64_t>(1440LL)) + w.start_min);
      if ((start_rel > now_min)) {
        return (start_rel - now_min);
      }
    }
    d += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(142);
  BEN_TRACE_LINE(142);
  return (-static_cast<int64_t>(1LL));
}

ben::String policy__deny_reason_text(const DenyReason& r) {
  BEN_TRACE_FN("policy__deny_reason_text", "src/policy.ben", 158);
  BEN_TRACE_LINE(159);
  if ((r.kind == ben::String("downtime"))) {
    return (ben::String("Downtime until ") + ben::to_str(r.until_str) + ben::String("."));
  }
  BEN_TRACE_LINE(161);
  if ((r.kind == ben::String("out_of_time"))) {
    return ben::String("Screen time is used up for today.");
  }
  BEN_TRACE_LINE(163);
  if ((r.kind == ben::String("no_policy"))) {
    return ben::String("Screen time settings have not been received yet.");
  }
  BEN_TRACE_LINE(165);
  if ((r.kind == ben::String("locked"))) {
    return ben::String("A parent has locked this computer for now.");
  }
  BEN_TRACE_LINE(167);
  return ben::String("Access denied.");
}

Decision policy__decision_allowed(int64_t rem, bool has_limit) {
  BEN_TRACE_FN("policy__decision_allowed", "src/policy.ben", 175);
  BEN_TRACE_LINE(176);
  return Decision{true, has_limit, rem, DenyReason{ben::String(""), ben::String("")}};
}

Decision policy__decision_denied(const ben::String& kind, const ben::String& until_str) {
  BEN_TRACE_FN("policy__decision_denied", "src/policy.ben", 183);
  BEN_TRACE_LINE(184);
  return Decision{false, true, static_cast<int64_t>(0LL), DenyReason{kind, until_str}};
}

Decision policy__evaluate(bool has_policy, const Policy& p, const ben::String& today_str, int64_t today_wd, int64_t now_min, int64_t used_minutes) {
  BEN_TRACE_FN("policy__evaluate", "src/policy.ben", 191);
  BEN_TRACE_LINE(192);
  if ((!has_policy)) {
    return policy__decision_denied(ben::String("no_policy"), ben::String(""));
  }
  BEN_TRACE_LINE(194);
  if (p.locked) {
    return policy__decision_denied(ben::String("locked"), ben::String(""));
  }
  BEN_TRACE_LINE(197);
  int64_t max_until = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(198);
  { auto __ben_iter = p.downtime;
  for (const auto& w : __ben_iter) {
    auto u = policy__downtime_active_until_min(w, today_wd, now_min);
    if ((u > max_until)) {
      max_until = u;
    }
  } }
  BEN_TRACE_LINE(202);
  if ((max_until >= static_cast<int64_t>(0LL))) {
    auto until_lbl = policy__fmt_hhmm_12h(max_until);
    if ((max_until >= static_cast<int64_t>(1440LL))) {
      auto next_wd = ((today_wd + static_cast<int64_t>(1LL)) % static_cast<int64_t>(7LL));
      until_lbl = (ben::to_str(policy__weekday_short(next_wd)) + ben::String(" ") + ben::to_str(policy__fmt_hhmm_12h((max_until - static_cast<int64_t>(1440LL)))));
    }
    return policy__decision_denied(ben::String("downtime"), until_lbl);
  }
  BEN_TRACE_LINE(209);
  int64_t bonus = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(210);
  if ((p.day == today_str)) {
    bonus = p.bonus_minutes;
  }
  BEN_TRACE_LINE(213);
  auto has_allowance = false;
  BEN_TRACE_LINE(214);
  int64_t by_allowance = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(215);
  if ((p.daily_allowance_minutes >= static_cast<int64_t>(0LL))) {
    has_allowance = true;
    auto eff = ((p.daily_allowance_minutes + bonus) - used_minutes);
    if ((eff < static_cast<int64_t>(0LL))) {
      eff = static_cast<int64_t>(0LL);
    }
    by_allowance = ben::move(eff);
    if ((by_allowance == static_cast<int64_t>(0LL))) {
      return policy__decision_denied(ben::String("out_of_time"), ben::String(""));
    }
  }
  BEN_TRACE_LINE(224);
  auto has_next_dt = false;
  BEN_TRACE_LINE(225);
  int64_t by_downtime = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(226);
  { auto __ben_iter = p.downtime;
  for (const auto& w : __ben_iter) {
    auto dt_rem = policy__downtime_next_start_delta(w, today_wd, now_min);
    if ((dt_rem >= static_cast<int64_t>(0LL))) {
      if (((!has_next_dt) || (dt_rem < by_downtime))) {
        has_next_dt = true;
        by_downtime = dt_rem;
      }
    }
  } }
  BEN_TRACE_LINE(233);
  if ((has_allowance && has_next_dt)) {
    auto m = by_allowance;
    if ((by_downtime < m)) {
      m = by_downtime;
    }
    return policy__decision_allowed(m, true);
  }
  BEN_TRACE_LINE(238);
  if (has_allowance) {
    return policy__decision_allowed(by_allowance, true);
  }
  BEN_TRACE_LINE(240);
  if (has_next_dt) {
    return policy__decision_allowed(by_downtime, true);
  }
  BEN_TRACE_LINE(242);
  return policy__decision_allowed(static_cast<int64_t>(0LL), false);
}

Decision policy__apply_override(const Decision& dec, int64_t override_remaining_min) {
  BEN_TRACE_FN("policy__apply_override", "src/policy.ben", 244);
  BEN_TRACE_LINE(245);
  if ((override_remaining_min <= static_cast<int64_t>(0LL))) {
    return dec;
  }
  BEN_TRACE_LINE(247);
  if (((!dec.allowed) && (dec.reason.kind == ben::String("locked")))) {
    return dec;
  }
  BEN_TRACE_LINE(249);
  if (((!dec.allowed) && ((dec.reason.kind == ben::String("downtime")) || (dec.reason.kind == ben::String("no_policy"))))) {
    auto m = override_remaining_min;
    if ((m < static_cast<int64_t>(1LL))) {
      m = static_cast<int64_t>(1LL);
    }
    return policy__decision_allowed(m, true);
  }
  BEN_TRACE_LINE(254);
  return dec;
}

ben::String policy__socket_req_to_json(const SocketRequest& r) {
  BEN_TRACE_FN("policy__socket_req_to_json", "src/policy.ben", 301);
  BEN_TRACE_LINE(302);
  ben::Array<ben::String> fields = [&]() { auto _v0 = json__kv(ben::String("op"), r.op); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(303);
  if ((!r.username.empty())) {
    fields.push_back(json__kv(ben::String("username"), r.username));
  }
  BEN_TRACE_LINE(305);
  if ((r.minutes > static_cast<int64_t>(0LL))) {
    fields.push_back(json__kv_int(ben::String("minutes"), r.minutes));
  }
  BEN_TRACE_LINE(307);
  if ((!r.reason.empty())) {
    fields.push_back(json__kv(ben::String("reason"), r.reason));
  }
  BEN_TRACE_LINE(309);
  if ((!r.admin.empty())) {
    fields.push_back(json__kv(ben::String("admin"), r.admin));
  }
  BEN_TRACE_LINE(311);
  if ((!r.password.empty())) {
    fields.push_back(json__kv(ben::String("password"), r.password));
  }
  BEN_TRACE_LINE(313);
  return json__obj(fields);
}

SocketRequest policy__socket_req_from_json(const ben::String& raw) {
  BEN_TRACE_FN("policy__socket_req_from_json", "src/policy.ben", 315);
  BEN_TRACE_LINE(316);
  auto j = json__parse(raw);
  BEN_TRACE_LINE(317);
  return SocketRequest{ben::or_else(Json__as_str(Json__get(j, ben::String("op"))), ben::String("")), ben::or_else(Json__as_str(Json__get(j, ben::String("username"))), ben::String("")), ben::or_else(Json__as_i64(Json__get(j, ben::String("minutes"))), static_cast<int64_t>(0LL)), ben::or_else(Json__as_str(Json__get(j, ben::String("reason"))), ben::String("")), ben::or_else(Json__as_str(Json__get(j, ben::String("admin"))), ben::String("")), ben::or_else(Json__as_str(Json__get(j, ben::String("password"))), ben::String(""))};
}

ben::String policy__decision_to_json(const Decision& d) {
  BEN_TRACE_FN("policy__decision_to_json", "src/policy.ben", 326);
  BEN_TRACE_LINE(327);
  if (d.allowed) {
    if (d.has_limit) {
      return json__obj(ben::make_arr_or_tup(json__kv(ben::String("decision"), ben::String("allowed")), json__kv_int(ben::String("remaining_minutes"), d.remaining_minutes)));
    }
    return json__obj([&]() { auto _v0 = json__kv(ben::String("decision"), ben::String("allowed")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  }
  BEN_TRACE_LINE(331);
  auto rfields = [&]() { auto _v0 = json__kv(ben::String("kind"), d.reason.kind); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(332);
  if ((!d.reason.until_str.empty())) {
    rfields.push_back(json__kv(ben::String("until"), d.reason.until_str));
  }
  BEN_TRACE_LINE(334);
  return json__obj(ben::make_arr_or_tup(json__kv(ben::String("decision"), ben::String("denied")), (ben::String("\"reason\":") + ben::to_str(json__obj(rfields)))));
}

ben::String policy__socket_resp_to_json(const SocketResponse& r) {
  BEN_TRACE_FN("policy__socket_resp_to_json", "src/policy.ben", 336);
  BEN_TRACE_LINE(337);
  ben::Array<ben::String> fields = [&]() { auto _v0 = json__kv(ben::String("reply"), r.reply); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(338);
  if ((r.reply == ben::String("decision"))) {
    fields.push_back((ben::String("\"decision\":") + ben::to_str(policy__decision_to_json(r.decision))));
    fields.push_back(json__kv_int(ben::String("used_minutes"), r.used_minutes));
  } else {
    if ((r.reply == ben::String("warning"))) {
      fields.push_back(json__kv_int(ben::String("remaining_minutes"), r.minutes));
    } else {
      if ((r.reply == ben::String("granted"))) {
        fields.push_back(json__kv_int(ben::String("minutes"), r.minutes));
      } else {
        if ((r.reply == ben::String("error"))) {
          fields.push_back(json__kv(ben::String("message"), __ben_field_or_msg(r)));
        } else {
          if ((r.reply == ben::String("users"))) {
            ben::Array<ben::String> uarr;
            { auto __ben_iter = r.users;
            for (const auto& u : __ben_iter) {
              uarr.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("username"), u.username), (ben::String("\"decision\":") + ben::to_str(policy__decision_to_json(u.decision))), json__kv_int(ben::String("used_minutes"), u.used_minutes))));
            } }
            fields.push_back((ben::String("\"users\":") + ben::to_str(json__arr(uarr))));
          } else {
            if ((r.reply == ben::String("admins"))) {
              ben::Array<ben::String> aarr;
              { auto __ben_iter = r.admins;
              for (const auto& a : __ben_iter) {
                aarr.push_back(json__quote(a));
              } }
              fields.push_back((ben::String("\"admins\":") + ben::to_str(json__arr(aarr))));
              if ((!r.last_admin.empty())) {
                fields.push_back(json__kv(ben::String("last"), r.last_admin));
              }
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(363);
  return json__obj(fields);
}

