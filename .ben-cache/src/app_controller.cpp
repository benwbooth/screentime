#include "ben_common.hpp"

ScreenTimeController app_controller__screentime_controller_new() {
  BEN_TRACE_FN("app_controller__screentime_controller_new", "src/app_controller.ben", 83);
  BEN_TRACE_LINE(84);
  auto home = ben::or_else(ben::env_get(ben::String("HOME")), ben::String("/home/ben"));
  BEN_TRACE_LINE(85);
  auto has_h = fs__path_exists((ben::to_str(home) + ben::String("/.config/screentime/admin.hash")));
  BEN_TRACE_LINE(86);
  ben::Array<ChildLimit> cs;
  BEN_TRACE_LINE(87);
  cs.push_back(ChildLimit{ben::String("Kids Desktop"), ben::String("kids-desktop"), static_cast<int64_t>(45LL), static_cast<int64_t>(90LL), static_cast<int64_t>(0LL), false, false, ben::make_arr_or_tup(static_cast<int64_t>(90LL), static_cast<int64_t>(90LL), static_cast<int64_t>(90LL), static_cast<int64_t>(90LL), static_cast<int64_t>(90LL), static_cast<int64_t>(120LL), static_cast<int64_t>(120LL)), static_cast<int64_t>(31LL), static_cast<int64_t>(1200LL), static_cast<int64_t>(420LL), ben::make_arr_or_tup(static_cast<int64_t>(65LL), static_cast<int64_t>(82LL), static_cast<int64_t>(45LL), static_cast<int64_t>(78LL), static_cast<int64_t>(90LL), static_cast<int64_t>(110LL), static_cast<int64_t>(45LL))});
  BEN_TRACE_LINE(101);
  cs.push_back(ChildLimit{ben::String("Living Room"), ben::String("living-room"), static_cast<int64_t>(20LL), static_cast<int64_t>(60LL), static_cast<int64_t>(0LL), false, false, ben::make_arr_or_tup(static_cast<int64_t>(60LL), static_cast<int64_t>(60LL), static_cast<int64_t>(60LL), static_cast<int64_t>(60LL), static_cast<int64_t>(60LL), static_cast<int64_t>(90LL), static_cast<int64_t>(90LL)), static_cast<int64_t>(31LL), static_cast<int64_t>(1200LL), static_cast<int64_t>(420LL), ben::make_arr_or_tup(static_cast<int64_t>(40LL), static_cast<int64_t>(55LL), static_cast<int64_t>(30LL), static_cast<int64_t>(50LL), static_cast<int64_t>(60LL), static_cast<int64_t>(75LL), static_cast<int64_t>(20LL))});
  BEN_TRACE_LINE(116);
  ben::Array<PendingRequest> reqs;
  BEN_TRACE_LINE(117);
  reqs.push_back(PendingRequest{static_cast<int64_t>(1LL), ben::String("kids-desktop"), ben::String("Kids Desktop"), ben::String("kids-pc"), static_cast<int64_t>(30LL), ben::String("Need to finish the boss fight, almost done!"), ben::String("11:49 AM")});
  BEN_TRACE_LINE(127);
  ben::Array<ComputerItem> comps;
  BEN_TRACE_LINE(128);
  comps.push_back(ComputerItem{ben::String("kids-pc"), ben::String("Today, 11:52 AM"), ben::make_arr_or_tup(LocalAccountItem{ben::String("ben"), true, ben::String(""), false}, LocalAccountItem{ben::String("chloe"), false, ben::String("kids-desktop"), false}, LocalAccountItem{ben::String("guest"), false, ben::String(""), true})});
  BEN_TRACE_LINE(137);
  comps.push_back(ComputerItem{ben::String("living-room-htpc"), ben::String("Today, 11:40 AM"), ben::make_arr_or_tup(LocalAccountItem{ben::String("ben"), true, ben::String(""), false}, LocalAccountItem{ben::String("living"), false, ben::String("living-room"), false})});
  BEN_TRACE_LINE(146);
  return ScreenTimeController{ben::move(has_h), ben::move(cs), ben::move(reqs), ben::move(comps), true, false, false, true, ben::String("http://192.168.1.1"), ben::String("admin"), true, static_cast<int64_t>(0LL), ben::String(""), false, static_cast<int64_t>(1LL), ben::String("today"), static_cast<int64_t>(0LL), ben::String("week"), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), false, ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), (-static_cast<int64_t>(1LL)), ben::String(""), ben::String(""), false, static_cast<int64_t>(5LL), false, false};
}

int64_t app_controller__child_effective_limit(const ChildLimit& c) {
  BEN_TRACE_FN("app_controller__child_effective_limit", "src/app_controller.ben", 186);
  BEN_TRACE_LINE(187);
  return (c.limit_min + c.bonus_min);
}

int64_t app_controller__child_remaining_min(const ChildLimit& c) {
  BEN_TRACE_FN("app_controller__child_remaining_min", "src/app_controller.ben", 189);
  BEN_TRACE_LINE(190);
  auto rem = (app_controller__child_effective_limit(c) - c.used_min);
  BEN_TRACE_LINE(191);
  if ((rem < static_cast<int64_t>(0LL))) {
    rem = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(193);
  return rem;
}

int64_t app_controller__child_used_pct(const ChildLimit& c) {
  BEN_TRACE_FN("app_controller__child_used_pct", "src/app_controller.ben", 195);
  BEN_TRACE_LINE(196);
  auto eff = app_controller__child_effective_limit(c);
  BEN_TRACE_LINE(197);
  if ((eff <= static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(100LL);
  }
  BEN_TRACE_LINE(199);
  auto pct = ((c.used_min * static_cast<int64_t>(100LL)) / eff);
  BEN_TRACE_LINE(200);
  if ((pct < static_cast<int64_t>(0LL))) {
    pct = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(202);
  if ((pct > static_cast<int64_t>(100LL))) {
    pct = static_cast<int64_t>(100LL);
  }
  BEN_TRACE_LINE(204);
  return pct;
}

void app_controller__resolve_request(ScreenTimeController& ctl, int64_t idx, int64_t mins) {
  BEN_TRACE_FN("app_controller__resolve_request", "src/app_controller.ben", 206);
  BEN_TRACE_LINE(207);
  if (((idx < static_cast<int64_t>(0LL)) || (idx >= __ben_field_or_len(ctl.requests)))) {
    return;
  }
  BEN_TRACE_LINE(209);
  auto req = ctl.requests[idx];
  BEN_TRACE_LINE(210);
  if ((mins > static_cast<int64_t>(0LL))) {
    int64_t ci = static_cast<int64_t>(0LL);
    while ((ci < __ben_field_or_len(ctl.children))) {
      if (((ctl.children[ci].username == req.username) || (ctl.children[ci].name == req.display_name))) {
        auto ch = ctl.children[ci];
        ch.bonus_min += mins;
        ctl.children.set(ci, ch);
      }
      ci += static_cast<int64_t>(1LL);
    }
    ctl.status_banner = (ben::String("Gave ") + ben::to_str(req.display_name) + ben::String(" +") + ben::to_str(mins) + ben::String(" min"));
  } else {
    ctl.status_banner = (ben::String("Declined request from ") + ben::to_str(req.display_name));
  }
  BEN_TRACE_LINE(221);
  ben::Array<PendingRequest> next_reqs;
  BEN_TRACE_LINE(222);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(223);
  while ((i < __ben_field_or_len(ctl.requests))) {
    if ((i != idx)) {
      next_reqs.push_back(ctl.requests[i]);
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(227);
  ctl.requests = ben::move(next_reqs);
}

void app_controller__add_bonus_to_child(ScreenTimeController& ctl, int64_t idx, int64_t mins) {
  BEN_TRACE_FN("app_controller__add_bonus_to_child", "src/app_controller.ben", 229);
  BEN_TRACE_LINE(230);
  if (((idx < static_cast<int64_t>(0LL)) || (idx >= __ben_field_or_len(ctl.children)))) {
    return;
  }
  BEN_TRACE_LINE(232);
  auto c = ctl.children[idx];
  BEN_TRACE_LINE(233);
  c.bonus_min += mins;
  BEN_TRACE_LINE(234);
  if (((c.limit_min + c.bonus_min) < static_cast<int64_t>(0LL))) {
    c.bonus_min = (static_cast<int64_t>(0LL) - c.limit_min);
  }
  BEN_TRACE_LINE(236);
  ctl.children.set(idx, c);
  BEN_TRACE_LINE(237);
  if ((mins >= static_cast<int64_t>(0LL))) {
    ctl.status_banner = (ben::String("Added +") + ben::to_str(mins) + ben::String(" min for ") + ben::to_str(c.name));
  } else {
    ctl.status_banner = (ben::String("Took ") + ben::to_str((static_cast<int64_t>(0LL) - mins)) + ben::String(" min from ") + ben::to_str(c.name));
  }
}

void app_controller__handle_action(ScreenTimeController& ctl, const ben::String& act) {
  BEN_TRACE_FN("app_controller__handle_action", "src/app_controller.ben", 242);
  BEN_TRACE_LINE(243);
  if (act.empty()) {
    return;
  }
  BEN_TRACE_LINE(245);
  if ((act == ben::String("window:close"))) {
    ctl.should_quit = true;
    return;
  }
  BEN_TRACE_LINE(248);
  if (((act == ben::String("menu:close")) || (act == ben::String("popup:close")))) {
    ctl.popup_kind = ben::String("");
    ctl.popup_target = (-static_cast<int64_t>(1LL));
    return;
  }
  BEN_TRACE_LINE(252);
  if ((act == ben::String("toggle:downtime"))) {
    ctl.downtime_enabled = (!ctl.downtime_enabled);
    if (ctl.downtime_enabled) {
      ctl.status_banner = ben::String("Downtime enabled");
    } else {
      ctl.status_banner = ben::String("Downtime paused");
    }
    return;
  }
  BEN_TRACE_LINE(259);
  if ((act == ben::String("toggle:preview"))) {
    ctl.show_preview = (!ctl.show_preview);
    return;
  }
  BEN_TRACE_LINE(262);
  if ((act == ben::String("preview:dismiss"))) {
    ctl.show_preview = false;
    return;
  }
  BEN_TRACE_LINE(265);
  if ((act == ben::String("preview:req15"))) {
    ctl.requests.push_back(PendingRequest{(__ben_field_or_len(ctl.requests) + static_cast<int64_t>(10LL)), ben::String("kids-desktop"), ben::String("Kids Desktop"), ben::String("kids-pc"), static_cast<int64_t>(15LL), ben::String("Requested from 5-min warning toast"), ben::String("Just now")});
    ctl.show_preview = false;
    ctl.status_banner = ben::String("Sent +15m request from warning toast");
    return;
  }
  BEN_TRACE_LINE(278);
  if ((act == ben::String("toggle:greeter"))) {
    ctl.show_greeter = (!ctl.show_greeter);
    return;
  }
  BEN_TRACE_LINE(281);
  if ((act == ben::String("greeter:close"))) {
    ctl.show_greeter = false;
    return;
  }
  BEN_TRACE_LINE(284);
  if ((act == ben::String("greeter:req15"))) {
    ctl.requests.push_back(PendingRequest{(__ben_field_or_len(ctl.requests) + static_cast<int64_t>(20LL)), ben::String("living-room"), ben::String("Living Room"), ben::String("greeter"), static_cast<int64_t>(15LL), ben::String("Asked at sign-in screen"), ben::String("Just now")});
    ctl.show_greeter = false;
    ctl.status_banner = ben::String("Sent sign-in request (+15 min)");
    return;
  }
  BEN_TRACE_LINE(297);
  if ((act == ben::String("greeter:parent_approve"))) {
    app_controller__add_bonus_to_child(ctl, static_cast<int64_t>(0LL), static_cast<int64_t>(30LL));
    ctl.show_greeter = false;
    ctl.status_banner = ben::String("Parent approved +30 min on the spot");
    return;
  }
  BEN_TRACE_LINE(302);
  if (ben::str_starts_with(act, ben::String("tab:"))) {
    ctl.active_tab = ben::ben_slice(act, static_cast<int64_t>(4LL), static_cast<int64_t>(act.size()));
    ctl.popup_kind = ben::String("");
    ctl.show_greeter = false;
    return;
  }
  BEN_TRACE_LINE(307);
  if (ben::str_starts_with(act, ben::String("lock:"))) {
    auto idx = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(5LL), static_cast<int64_t>(act.size())), (-static_cast<int64_t>(1LL)));
    if (((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(ctl.children)))) {
      auto c = ctl.children[idx];
      c.locked = (!c.locked);
      ctl.children.set(idx, c);
      if (c.locked) {
        ctl.status_banner = (ben::String("Locked ") + ben::to_str(c.name));
      } else {
        ctl.status_banner = (ben::String("Unlocked ") + ben::to_str(c.name));
      }
    }
    return;
  }
  BEN_TRACE_LINE(318);
  if (ben::str_starts_with(act, ben::String("quick_lock:"))) {
    auto idx = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(11LL), static_cast<int64_t>(act.size())), (-static_cast<int64_t>(1LL)));
    if (((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(ctl.children)))) {
      auto c = ctl.children[idx];
      c.quick_locked = true;
      ctl.children.set(idx, c);
      ctl.status_banner = (ben::String("Quick-locked ") + ben::to_str(c.name) + ben::String(" once"));
    }
    return;
  }
  BEN_TRACE_LINE(326);
  if (ben::str_starts_with(act, ben::String("bonus:"))) {
    auto parts = ben::str_split(act, ben::String(":"));
    if ((__ben_field_or_len(parts) >= static_cast<int64_t>(3LL))) {
      auto idx = string__parse_i64(ben::get_idx<1>(parts), (-static_cast<int64_t>(1LL)));
      auto mins = string__parse_i64(ben::get_idx<2>(parts), static_cast<int64_t>(0LL));
      app_controller__add_bonus_to_child(ctl, idx, mins);
      ctl.popup_kind = ben::String("");
    }
    return;
  }
  BEN_TRACE_LINE(334);
  if (ben::str_starts_with(act, ben::String("take:"))) {
    auto parts = ben::str_split(act, ben::String(":"));
    if ((__ben_field_or_len(parts) >= static_cast<int64_t>(3LL))) {
      auto idx = string__parse_i64(ben::get_idx<1>(parts), (-static_cast<int64_t>(1LL)));
      auto mins = string__parse_i64(ben::get_idx<2>(parts), static_cast<int64_t>(0LL));
      app_controller__add_bonus_to_child(ctl, idx, (static_cast<int64_t>(0LL) - mins));
    }
    return;
  }
  BEN_TRACE_LINE(341);
  if (ben::str_starts_with(act, ben::String("req_resolve:"))) {
    auto parts = ben::str_split(act, ben::String(":"));
    if ((__ben_field_or_len(parts) >= static_cast<int64_t>(3LL))) {
      auto idx = string__parse_i64(ben::get_idx<1>(parts), (-static_cast<int64_t>(1LL)));
      auto mins = string__parse_i64(ben::get_idx<2>(parts), static_cast<int64_t>(0LL));
      app_controller__resolve_request(ctl, idx, mins);
      ctl.popup_kind = ben::String("");
    }
    return;
  }
  BEN_TRACE_LINE(349);
  if (ben::str_starts_with(act, ben::String("popup:custom_kid:"))) {
    auto idx = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(17LL), static_cast<int64_t>(act.size())), (-static_cast<int64_t>(1LL)));
    ctl.popup_kind = ben::String("custom_kid");
    ctl.popup_target = ben::move(idx);
    return;
  }
  BEN_TRACE_LINE(354);
  if (ben::str_starts_with(act, ben::String("popup:custom_req:"))) {
    auto idx = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(17LL), static_cast<int64_t>(act.size())), (-static_cast<int64_t>(1LL)));
    ctl.popup_kind = ben::String("custom_req");
    ctl.popup_target = ben::move(idx);
    return;
  }
  BEN_TRACE_LINE(359);
  if (ben::str_starts_with(act, ben::String("popup:map_acct:"))) {
    auto parts = ben::str_split(act, ben::String(":"));
    if ((__ben_field_or_len(parts) >= static_cast<int64_t>(4LL))) {
      ctl.popup_kind = ben::String("map_acct");
      ctl.popup_host = ben::get_idx<2>(parts);
      ctl.popup_acct = ben::get_idx<3>(parts);
    }
    return;
  }
  BEN_TRACE_LINE(366);
  if (ben::str_starts_with(act, ben::String("map_set:"))) {
    auto kid_u = ben::ben_slice(act, static_cast<int64_t>(8LL), static_cast<int64_t>(act.size()));
    int64_t ci = static_cast<int64_t>(0LL);
    while ((ci < __ben_field_or_len(ctl.computers))) {
      if ((ctl.computers[ci].hostname == ctl.popup_host)) {
        auto comp = ctl.computers[ci];
        int64_t ai = static_cast<int64_t>(0LL);
        while ((ai < __ben_field_or_len(comp.accounts))) {
          if ((comp.accounts[ai].name == ctl.popup_acct)) {
            auto acc = comp.accounts[ai];
            acc.kid = kid_u;
            acc.is_new = false;
            comp.accounts.set(ai, acc);
          }
          ai += static_cast<int64_t>(1LL);
        }
        ctl.computers.set(ci, comp);
      }
      ci += static_cast<int64_t>(1LL);
    }
    ctl.popup_kind = ben::String("");
    ctl.status_banner = (ben::String("Updated account mapping for ") + ben::to_str(ctl.popup_acct));
    return;
  }
  BEN_TRACE_LINE(385);
  if ((act == ben::String("wifi:lock"))) {
    ctl.wifi_locked = (!ctl.wifi_locked);
    ctl.wifi_on = (!ctl.wifi_locked);
    if (ctl.wifi_locked) {
      ctl.status_banner = ben::String("Wi-Fi locked off");
    } else {
      ctl.status_banner = ben::String("Wi-Fi unlocked");
    }
    return;
  }
  BEN_TRACE_LINE(393);
  if ((act == ben::String("wifi:toggle"))) {
    ctl.wifi_enabled = (!ctl.wifi_enabled);
    if (ctl.wifi_enabled) {
      ctl.status_banner = ben::String("Wi-Fi time enabled");
    } else {
      ctl.status_banner = ben::String("Wi-Fi time paused");
    }
    return;
  }
  BEN_TRACE_LINE(400);
  if ((act == ben::String("wifi:test"))) {
    auto res = daemon__run_router_script(ben::String("status"), storage__DEFAULT_STATUS_SCRIPT(), ctl.wifi_url, ctl.wifi_user, ben::String(""));
    if ((__ben_field_or_len(res.logs) > static_cast<int64_t>(0LL))) {
      ctl.wifi_test_msg = ben::get_idx<0>(res.logs);
    } else {
      ctl.wifi_test_msg = __ben_field_or_msg(res);
    }
    ctl.status_banner = ben::String("Tested router script");
    return;
  }
  BEN_TRACE_LINE(408);
  if (ben::str_starts_with(act, ben::String("script_tab:"))) {
    ctl.wifi_script_tab = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(11LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(0LL));
    return;
  }
  BEN_TRACE_LINE(411);
  if (ben::str_starts_with(act, ben::String("hist_kid:"))) {
    ctl.hist_kid_idx = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(0LL));
    return;
  }
  BEN_TRACE_LINE(414);
  if (ben::str_starts_with(act, ben::String("hist_span:"))) {
    ctl.hist_span = ben::ben_slice(act, static_cast<int64_t>(10LL), static_cast<int64_t>(act.size()));
    ctl.hist_offset = static_cast<int64_t>(0LL);
    return;
  }
  BEN_TRACE_LINE(418);
  if ((act == ben::String("hist_prev"))) {
    ctl.hist_offset -= static_cast<int64_t>(1LL);
    return;
  }
  BEN_TRACE_LINE(421);
  if ((act == ben::String("hist_next"))) {
    if ((ctl.hist_offset < static_cast<int64_t>(0LL))) {
      ctl.hist_offset += static_cast<int64_t>(1LL);
    }
    return;
  }
  BEN_TRACE_LINE(425);
  if (ben::str_starts_with(act, ben::String("hist_bar:"))) {
    ctl.hist_selected_bar = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(0LL));
    return;
  }
  BEN_TRACE_LINE(428);
  if (ben::str_starts_with(act, ben::String("sched_kid:"))) {
    ctl.sched_kid_idx = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(10LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(0LL));
    return;
  }
  BEN_TRACE_LINE(431);
  if (ben::str_starts_with(act, ben::String("sched_day_toggle:"))) {
    auto wd = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(17LL), static_cast<int64_t>(act.size())), (-static_cast<int64_t>(1LL)));
    if (((((ctl.sched_kid_idx >= static_cast<int64_t>(0LL)) && (ctl.sched_kid_idx < __ben_field_or_len(ctl.children))) && (wd >= static_cast<int64_t>(0LL))) && (wd < static_cast<int64_t>(7LL)))) {
      auto ch = ctl.children[ctl.sched_kid_idx];
      if ((ch.allowances[wd] >= static_cast<int64_t>(0LL))) {
        ch.allowances.set(wd, (-static_cast<int64_t>(1LL)));
      } else {
        ch.allowances.set(wd, static_cast<int64_t>(90LL));
      }
      ctl.children.set(ctl.sched_kid_idx, ch);
      ctl.sched_dirty = true;
    }
    return;
  }
  BEN_TRACE_LINE(442);
  if (ben::str_starts_with(act, ben::String("sched_day_add:"))) {
    auto parts = ben::str_split(act, ben::String(":"));
    if ((((__ben_field_or_len(parts) >= static_cast<int64_t>(3LL)) && (ctl.sched_kid_idx >= static_cast<int64_t>(0LL))) && (ctl.sched_kid_idx < __ben_field_or_len(ctl.children)))) {
      auto wd = string__parse_i64(ben::get_idx<1>(parts), static_cast<int64_t>(0LL));
      auto delta = string__parse_i64(ben::get_idx<2>(parts), static_cast<int64_t>(0LL));
      auto ch = ctl.children[ctl.sched_kid_idx];
      if (((wd >= static_cast<int64_t>(0LL)) && (wd < static_cast<int64_t>(7LL)))) {
        auto cur = ch.allowances[wd];
        if ((cur < static_cast<int64_t>(0LL))) {
          cur = static_cast<int64_t>(60LL);
        }
        cur += delta;
        if ((cur < static_cast<int64_t>(15LL))) {
          cur = static_cast<int64_t>(15LL);
        }
        if ((cur > static_cast<int64_t>(720LL))) {
          cur = static_cast<int64_t>(720LL);
        }
        ch.allowances.set(wd, cur);
        if ((wd == static_cast<int64_t>(2LL))) {
          ch.limit_min = ben::move(cur);
        }
        ctl.children.set(ctl.sched_kid_idx, ch);
        ctl.sched_dirty = true;
      }
    }
    return;
  }
  BEN_TRACE_LINE(463);
  if (ben::str_starts_with(act, ben::String("sched_dt_day:"))) {
    auto wd = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(13LL), static_cast<int64_t>(act.size())), (-static_cast<int64_t>(1LL)));
    if (((((ctl.sched_kid_idx >= static_cast<int64_t>(0LL)) && (ctl.sched_kid_idx < __ben_field_or_len(ctl.children))) && (wd >= static_cast<int64_t>(0LL))) && (wd < static_cast<int64_t>(7LL)))) {
      auto ch = ctl.children[ctl.sched_kid_idx];
      ch.downtime_days = (ch.downtime_days ^ (static_cast<int64_t>(1LL) << wd));
      ctl.children.set(ctl.sched_kid_idx, ch);
      ctl.sched_dirty = true;
    }
    return;
  }
  BEN_TRACE_LINE(471);
  if ((act == ben::String("sched_save"))) {
    ctl.sched_dirty = false;
    ctl.status_banner = ben::String("Saved schedule");
    return;
  }
  BEN_TRACE_LINE(475);
  if (ben::str_starts_with(act, ben::String("field:"))) {
    ctl.focused_field = ben::ben_slice(act, static_cast<int64_t>(6LL), static_cast<int64_t>(act.size()));
    return;
  }
  BEN_TRACE_LINE(478);
  if ((act == ben::String("add_kid"))) {
    auto name = ctl.new_kid_text.trim();
    if ((!name.empty())) {
      ctl.children.push_back(ChildLimit{name, string__to_ascii_lower(name), static_cast<int64_t>(0LL), static_cast<int64_t>(90LL), static_cast<int64_t>(0LL), false, false, ben::make_arr_or_tup(static_cast<int64_t>(90LL), static_cast<int64_t>(90LL), static_cast<int64_t>(90LL), static_cast<int64_t>(90LL), static_cast<int64_t>(90LL), static_cast<int64_t>(120LL), static_cast<int64_t>(120LL)), static_cast<int64_t>(31LL), static_cast<int64_t>(1200LL), static_cast<int64_t>(420LL), ben::make_arr_or_tup(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL))});
      ctl.new_kid_text = ben::String("");
      ctl.status_banner = (ben::String("Added ") + ben::to_str(name));
    }
    return;
  }
  BEN_TRACE_LINE(498);
  if ((act == ben::String("add_computer"))) {
    auto h = ctl.new_host_text.trim();
    if ((!h.empty())) {
      ctl.computers.push_back(ComputerItem{h, ben::String("Never checked in"), {}});
      ctl.issued_token_host = h;
      ctl.issued_token_val = storage__random_token(ben::String("stc"));
      ctl.new_host_text = ben::String("");
      ctl.status_banner = (ben::String("Registered ") + ben::to_str(h));
    }
    return;
  }
  BEN_TRACE_LINE(511);
  if (ben::str_starts_with(act, ben::String("rm_computer:"))) {
    auto host = ben::ben_slice(act, static_cast<int64_t>(12LL), static_cast<int64_t>(act.size()));
    ben::Array<ComputerItem> next_c;
    { auto __ben_iter = ctl.computers;
    for (const auto& comp : __ben_iter) {
      if ((comp.hostname != host)) {
        next_c.push_back(comp);
      }
    } }
    ctl.computers = ben::move(next_c);
    ctl.status_banner = (ben::String("Removed ") + ben::to_str(host));
    return;
  }
  BEN_TRACE_LINE(520);
  if ((act == ben::String("push:toggle"))) {
    ctl.push_enabled = (!ctl.push_enabled);
    if (ctl.push_enabled) {
      ctl.push_devices += static_cast<int64_t>(1LL);
      ctl.status_banner = ben::String("Notifications enabled on this device");
    } else {
      ctl.status_banner = ben::String("Notifications turned off");
    }
    return;
  }
  BEN_TRACE_LINE(528);
  if ((act == ben::String("push:test"))) {
    ctl.status_banner = (ben::String("Sent test Web Push to ") + ben::to_str(ctl.push_devices) + ben::String(" device(s)"));
    return;
  }
  BEN_TRACE_LINE(531);
  if ((act == ben::String("pw:save"))) {
    if ((__ben_field_or_len(ctl.pw_text) >= storage__MIN_PASSWORD_CHARS())) {
      ctl.has_admin_hash = true;
      ctl.pw_text = ben::String("");
      ctl.status_banner = ben::String("Admin password updated");
    } else {
      ctl.status_banner = (ben::String("Use at least ") + ben::to_str(storage__MIN_PASSWORD_CHARS()) + ben::String(" characters"));
    }
    return;
  }
}

