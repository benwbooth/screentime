#include "ben_common.hpp"

Color app_ui__c_bg() {
  BEN_TRACE_FN("app_ui__c_bg", "src/app_ui.ben", 11);
  BEN_TRACE_LINE(11);
  return ui__rgb(static_cast<int64_t>(20LL), static_cast<int64_t>(20LL), static_cast<int64_t>(22LL));
}

Color app_ui__c_sidebar() {
  BEN_TRACE_FN("app_ui__c_sidebar", "src/app_ui.ben", 12);
  BEN_TRACE_LINE(12);
  return ui__rgb(static_cast<int64_t>(28LL), static_cast<int64_t>(28LL), static_cast<int64_t>(31LL));
}

Color app_ui__c_topbar() {
  BEN_TRACE_FN("app_ui__c_topbar", "src/app_ui.ben", 13);
  BEN_TRACE_LINE(13);
  return ui__rgb(static_cast<int64_t>(24LL), static_cast<int64_t>(24LL), static_cast<int64_t>(27LL));
}

Color app_ui__c_surface() {
  BEN_TRACE_FN("app_ui__c_surface", "src/app_ui.ben", 14);
  BEN_TRACE_LINE(14);
  return ui__rgb(static_cast<int64_t>(30LL), static_cast<int64_t>(30LL), static_cast<int64_t>(33LL));
}

Color app_ui__c_surface2() {
  BEN_TRACE_FN("app_ui__c_surface2", "src/app_ui.ben", 15);
  BEN_TRACE_LINE(15);
  return ui__rgb(static_cast<int64_t>(42LL), static_cast<int64_t>(41LL), static_cast<int64_t>(44LL));
}

Color app_ui__c_border() {
  BEN_TRACE_FN("app_ui__c_border", "src/app_ui.ben", 16);
  BEN_TRACE_LINE(16);
  return ui__rgb(static_cast<int64_t>(52LL), static_cast<int64_t>(50LL), static_cast<int64_t>(54LL));
}

Color app_ui__c_text() {
  BEN_TRACE_FN("app_ui__c_text", "src/app_ui.ben", 17);
  BEN_TRACE_LINE(17);
  return ui__rgb(static_cast<int64_t>(241LL), static_cast<int64_t>(239LL), static_cast<int64_t>(234LL));
}

Color app_ui__c_muted() {
  BEN_TRACE_FN("app_ui__c_muted", "src/app_ui.ben", 18);
  BEN_TRACE_LINE(18);
  return ui__rgb(static_cast<int64_t>(162LL), static_cast<int64_t>(159LL), static_cast<int64_t>(151LL));
}

Color app_ui__c_accent() {
  BEN_TRACE_FN("app_ui__c_accent", "src/app_ui.ben", 19);
  BEN_TRACE_LINE(19);
  return ui__rgb(static_cast<int64_t>(122LL), static_cast<int64_t>(162LL), static_cast<int64_t>(255LL));
}

Color app_ui__c_accent_soft() {
  BEN_TRACE_FN("app_ui__c_accent_soft", "src/app_ui.ben", 20);
  BEN_TRACE_LINE(20);
  return ui__rgb(static_cast<int64_t>(35LL), static_cast<int64_t>(48LL), static_cast<int64_t>(79LL));
}

Color app_ui__c_brand_blue() {
  BEN_TRACE_FN("app_ui__c_brand_blue", "src/app_ui.ben", 21);
  BEN_TRACE_LINE(21);
  return ui__rgb(static_cast<int64_t>(43LL), static_cast<int64_t>(89LL), static_cast<int64_t>(195LL));
}

Color app_ui__c_ok() {
  BEN_TRACE_FN("app_ui__c_ok", "src/app_ui.ben", 22);
  BEN_TRACE_LINE(22);
  return ui__rgb(static_cast<int64_t>(111LL), static_cast<int64_t>(211LL), static_cast<int64_t>(160LL));
}

Color app_ui__c_warn() {
  BEN_TRACE_FN("app_ui__c_warn", "src/app_ui.ben", 23);
  BEN_TRACE_LINE(23);
  return ui__rgb(static_cast<int64_t>(242LL), static_cast<int64_t>(180LL), static_cast<int64_t>(92LL));
}

Color app_ui__c_off() {
  BEN_TRACE_FN("app_ui__c_off", "src/app_ui.ben", 24);
  BEN_TRACE_LINE(24);
  return ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(138LL), static_cast<int64_t>(128LL));
}

Color app_ui__c_red_btn() {
  BEN_TRACE_FN("app_ui__c_red_btn", "src/app_ui.ben", 25);
  BEN_TRACE_LINE(25);
  return ui__rgb(static_cast<int64_t>(179LL), static_cast<int64_t>(38LL), static_cast<int64_t>(30LL));
}

El app_ui__nav_item(const ben::String& label, const ben::String& tab_key, bool active, int64_t badge) {
  BEN_TRACE_FN("app_ui__nav_item", "src/app_ui.ben", 27);
  BEN_TRACE_LINE(28);
  auto bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(29);
  auto fg = app_ui__c_muted();
  BEN_TRACE_LINE(30);
  if (active) {
    bg = app_ui__c_accent_soft();
    fg = app_ui__c_accent();
  }
  BEN_TRACE_LINE(33);
  ben::Array<El> row_children = [&]() { auto _v0 = ui__Label(label, static_cast<int64_t>(13LL), active, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), fg, (ben::String("tab:") + ben::to_str(tab_key))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(36);
  if ((badge > static_cast<int64_t>(0LL))) {
    row_children.push_back(ui__Button(ben::to_str(badge), static_cast<int64_t>(20LL), static_cast<int64_t>(18LL), static_cast<int64_t>(2LL), static_cast<int64_t>(9LL), static_cast<int64_t>(10LL), true, false, true, true, app_ui__c_red_btn(), true, ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)), (ben::String("tab:") + ben::to_str(tab_key))));
  }
  BEN_TRACE_LINE(38);
  return ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(8LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), true, bg, (ben::String("tab:") + ben::to_str(tab_key)), row_children);
}

El app_ui__build_sidebar(const ScreenTimeController& ctl) {
  BEN_TRACE_FN("app_ui__build_sidebar", "src/app_ui.ben", 40);
  BEN_TRACE_LINE(41);
  auto pending_n = __ben_field_or_len(ctl.requests);
  BEN_TRACE_LINE(42);
  int64_t new_accts = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(43);
  { auto __ben_iter = ctl.computers;
  for (const auto& comp : __ben_iter) {
    { auto __ben_iter = comp.accounts;
    for (const auto& a : __ben_iter) {
      if (a.is_new) {
        new_accts += static_cast<int64_t>(1LL);
      }
    } }
  } }
  BEN_TRACE_LINE(48);
  auto brand_badge = ui__Card(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), app_ui__c_brand_blue(), app_ui__c_brand_blue(), ben::String(""), [&]() { auto _v0 = ui__Label(ben::String("ST"), static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)), ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  BEN_TRACE_LINE(51);
  auto brand_row = ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(8LL), static_cast<int64_t>(46LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ben::move(brand_badge), ui__Label(ben::String("Screen time"), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String(""))));
  BEN_TRACE_LINE(56);
  auto preview_bg = app_ui__c_surface2();
  BEN_TRACE_LINE(57);
  if (ctl.show_preview) {
    preview_bg = app_ui__c_accent_soft();
  }
  BEN_TRACE_LINE(59);
  auto greeter_bg = app_ui__c_surface2();
  BEN_TRACE_LINE(60);
  if (ctl.show_greeter) {
    greeter_bg = app_ui__c_accent_soft();
  }
  BEN_TRACE_LINE(63);
  return ui__Column(static_cast<int64_t>(4LL), static_cast<int64_t>(10LL), static_cast<int64_t>(186LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, app_ui__c_sidebar(), ben::make_arr_or_tup(ben::move(brand_row), ui__Spacer(static_cast<int64_t>(0LL)), app_ui__nav_item(ben::String("Today"), ben::String("today"), (ctl.active_tab == ben::String("today")), pending_n), app_ui__nav_item(ben::String("History"), ben::String("history"), (ctl.active_tab == ben::String("history")), static_cast<int64_t>(0LL)), app_ui__nav_item(ben::String("Schedules"), ben::String("schedules"), (ctl.active_tab == ben::String("schedules")), static_cast<int64_t>(0LL)), app_ui__nav_item(ben::String("Computers"), ben::String("computers"), (ctl.active_tab == ben::String("computers")), new_accts), app_ui__nav_item(ben::String("Account"), ben::String("account"), (ctl.active_tab == ben::String("account")), static_cast<int64_t>(0LL)), app_ui__nav_item(ben::String("Settings"), ben::String("settings"), (ctl.active_tab == ben::String("settings")), static_cast<int64_t>(0LL)), ui__Spacer(static_cast<int64_t>(1LL)), ui__Divider(), ui__Button(ben::String("Warning Toast"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(11LL), true, false, true, true, preview_bg, true, app_ui__c_text(), ben::String("toggle:preview")), ui__Button(ben::String("Sign-in Tile"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(11LL), true, false, true, true, greeter_bg, true, app_ui__c_text(), ben::String("toggle:greeter"))));
}

El app_ui__chip_btn(const ben::String& text, const ben::String& action, const ben::String& tone, int64_t pad) {
  BEN_TRACE_FN("app_ui__chip_btn", "src/app_ui.ben", 78);
  BEN_TRACE_LINE(79);
  auto bg = app_ui__c_surface2();
  BEN_TRACE_LINE(80);
  auto fg = app_ui__c_text();
  BEN_TRACE_LINE(81);
  auto bd = app_ui__c_surface2();
  BEN_TRACE_LINE(82);
  if ((tone == ben::String("suggested"))) {
    bg = app_ui__c_accent_soft();
    fg = app_ui__c_accent();
    bd = app_ui__c_accent();
  } else {
    if ((tone == ben::String("no"))) {
      bg = app_ui__c_surface2();
      fg = app_ui__c_off();
    } else {
      if ((tone == ben::String("minus"))) {
        bg = app_ui__c_surface2();
        fg = app_ui__c_warn();
      } else {
        if ((tone == ben::String("danger"))) {
          bg = app_ui__c_red_btn();
          fg = ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
          bd = app_ui__c_red_btn();
        }
      }
    }
  }
  BEN_TRACE_LINE(96);
  return ui__Button(text, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), pad, static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), ((tone == ben::String("suggested")) || (tone == ben::String("danger"))), false, true, true, bg, true, fg, action);
}

ben::String app_ui__req_tone(int64_t req_min, int64_t cand) {
  BEN_TRACE_FN("app_ui__req_tone", "src/app_ui.ben", 98);
  BEN_TRACE_LINE(99);
  if ((req_min == cand)) {
    return ben::String("suggested");
  }
  BEN_TRACE_LINE(101);
  return ben::String("normal");
}

El app_ui__request_card(const PendingRequest& r, int64_t idx) {
  BEN_TRACE_FN("app_ui__request_card", "src/app_ui.ben", 103);
  BEN_TRACE_LINE(104);
  ben::Array<El> chips = ben::make_arr_or_tup(app_ui__chip_btn(ben::String("No"), (ben::String("req_resolve:") + ben::to_str(idx) + ben::String(":0")), ben::String("no"), static_cast<int64_t>(10LL)), app_ui__chip_btn(ben::String("+15"), (ben::String("req_resolve:") + ben::to_str(idx) + ben::String(":15")), app_ui__req_tone(r.requested_minutes, static_cast<int64_t>(15LL)), static_cast<int64_t>(10LL)), app_ui__chip_btn(ben::String("+30"), (ben::String("req_resolve:") + ben::to_str(idx) + ben::String(":30")), app_ui__req_tone(r.requested_minutes, static_cast<int64_t>(30LL)), static_cast<int64_t>(10LL)), app_ui__chip_btn(ben::String("+45"), (ben::String("req_resolve:") + ben::to_str(idx) + ben::String(":45")), app_ui__req_tone(r.requested_minutes, static_cast<int64_t>(45LL)), static_cast<int64_t>(10LL)), app_ui__chip_btn(ben::String("+60"), (ben::String("req_resolve:") + ben::to_str(idx) + ben::String(":60")), app_ui__req_tone(r.requested_minutes, static_cast<int64_t>(60LL)), static_cast<int64_t>(10LL)), app_ui__chip_btn(ben::String("Custom"), (ben::String("popup:custom_req:") + ben::to_str(idx)), ben::String("normal"), static_cast<int64_t>(10LL)));
  BEN_TRACE_LINE(112);
  auto quote_row = ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(3LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), app_ui__c_border(), app_ui__c_border(), ben::String(""), {}), ui__Label(r.reason, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), app_ui__c_muted(), ben::String(""))));
  BEN_TRACE_LINE(116);
  return ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), app_ui__c_surface(), app_ui__c_border(), ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::to_str(r.display_name) + ben::String(" wants ") + ben::to_str(r.requested_minutes) + ben::String(" min more")), static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__Label((ben::String("on ") + ben::to_str(r.host) + ben::String(" · ") + ben::to_str(r.created_at)), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_muted(), ben::String("")))), ben::move(quote_row), ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), chips)));
}

El app_ui__fact_pill(const ben::String& text, bool highlight) {
  BEN_TRACE_FN("app_ui__fact_pill", "src/app_ui.ben", 125);
  BEN_TRACE_LINE(126);
  auto bg = app_ui__c_surface2();
  BEN_TRACE_LINE(127);
  auto fg = app_ui__c_muted();
  BEN_TRACE_LINE(128);
  if (highlight) {
    bg = app_ui__c_accent_soft();
    fg = app_ui__c_accent();
  }
  BEN_TRACE_LINE(131);
  return ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(4LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(7LL), true, bg, ben::String(""), [&]() { auto _v0 = ui__Label((ben::String(" ") + ben::to_str(text) + ben::String(" ")), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

El app_ui__kid_card(const ChildLimit& c, int64_t idx, bool downtime_enabled) {
  BEN_TRACE_FN("app_ui__kid_card", "src/app_ui.ben", 135);
  BEN_TRACE_LINE(136);
  auto rem = app_controller__child_remaining_min(c);
  BEN_TRACE_LINE(137);
  auto eff = app_controller__child_effective_limit(c);
  BEN_TRACE_LINE(138);
  auto pct = app_controller__child_used_pct(c);
  BEN_TRACE_LINE(140);
  auto status_txt = (ben::to_str(policy__fmt_minutes(rem)) + ben::String(" left"));
  BEN_TRACE_LINE(141);
  auto status_fg = app_ui__c_ok();
  BEN_TRACE_LINE(142);
  if (c.locked) {
    status_txt = ben::String("Locked");
    status_fg = app_ui__c_off();
  } else {
    if ((rem == static_cast<int64_t>(0LL))) {
      status_txt = ben::String("Time's up for today");
      status_fg = app_ui__c_off();
    } else {
      if ((rem <= static_cast<int64_t>(10LL))) {
        status_fg = app_ui__c_warn();
      }
    }
  }
  BEN_TRACE_LINE(151);
  auto ltxt = ben::String("Lock Now");
  BEN_TRACE_LINE(152);
  auto ltone = ben::String("normal");
  BEN_TRACE_LINE(153);
  if (c.locked) {
    ltxt = ben::String("Unlock");
    ltone = ben::String("danger");
  }
  BEN_TRACE_LINE(157);
  auto initial = policy__to_ascii_upper(ben::ben_slice(c.name, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(158);
  auto avatar = ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(36LL), static_cast<int64_t>(36LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), app_ui__c_accent_soft(), app_ui__c_accent_soft(), ben::String(""), [&]() { auto _v0 = ui__Label(initial, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(36LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), app_ui__c_accent(), ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  BEN_TRACE_LINE(162);
  auto head_row = ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(40LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ben::move(avatar), ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(c.name, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__Label(status_txt, static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), status_fg, ben::String("")))), app_ui__chip_btn(ltxt, (ben::String("lock:") + ben::to_str(idx)), ltone, static_cast<int64_t>(10LL))));
  BEN_TRACE_LINE(171);
  ben::Array<El> facts = ben::make_arr_or_tup(app_ui__fact_pill((ben::String("Used ") + ben::to_str(c.used_min) + ben::String(" min")), false), app_ui__fact_pill((ben::String("Limit ") + ben::to_str(eff) + ben::String(" min")), false));
  BEN_TRACE_LINE(175);
  if ((c.bonus_min > static_cast<int64_t>(0LL))) {
    facts.push_back(app_ui__fact_pill((ben::String("+") + ben::to_str(c.bonus_min) + ben::String("m bonus")), true));
  }
  BEN_TRACE_LINE(178);
  auto add_row = ui__Row(static_cast<int64_t>(5LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(app_ui__chip_btn(ben::String("+15"), (ben::String("bonus:") + ben::to_str(idx) + ben::String(":15")), ben::String("normal"), static_cast<int64_t>(10LL)), app_ui__chip_btn(ben::String("+30"), (ben::String("bonus:") + ben::to_str(idx) + ben::String(":30")), ben::String("normal"), static_cast<int64_t>(10LL)), app_ui__chip_btn(ben::String("+45"), (ben::String("bonus:") + ben::to_str(idx) + ben::String(":45")), ben::String("normal"), static_cast<int64_t>(10LL)), app_ui__chip_btn(ben::String("+60"), (ben::String("bonus:") + ben::to_str(idx) + ben::String(":60")), ben::String("normal"), static_cast<int64_t>(10LL))));
  BEN_TRACE_LINE(185);
  auto take_row = ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(app_ui__chip_btn(ben::String("Custom"), (ben::String("popup:custom_kid:") + ben::to_str(idx)), ben::String("normal"), static_cast<int64_t>(7LL)), app_ui__chip_btn(ben::String("−15"), (ben::String("take:") + ben::to_str(idx) + ben::String(":15")), ben::String("minus"), static_cast<int64_t>(7LL)), app_ui__chip_btn(ben::String("−30"), (ben::String("take:") + ben::to_str(idx) + ben::String(":30")), ben::String("minus"), static_cast<int64_t>(7LL)), ui__Spacer(static_cast<int64_t>(1LL)), app_ui__chip_btn(ben::String("Quick lock"), (ben::String("quick_lock:") + ben::to_str(idx)), ben::String("normal"), static_cast<int64_t>(7LL))));
  BEN_TRACE_LINE(193);
  return ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(14LL), app_ui__c_surface(), app_ui__c_border(), ben::String(""), ben::make_arr_or_tup(ben::move(head_row), ui__Progress(pct, static_cast<int64_t>(6LL)), ui__Label((ben::to_str(c.used_min) + ben::String(" min used of ") + ben::to_str(eff) + ben::String(" min daily allowance")), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_muted(), ben::String("")), ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), facts), ui__Label(ben::String("Add time"), static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_muted(), ben::String("")), ben::move(add_row), ben::move(take_row)));
}

ben::Array<El> app_ui__build_today_view(const ScreenTimeController& ctl) {
  BEN_TRACE_FN("app_ui__build_today_view", "src/app_ui.ben", 203);
  BEN_TRACE_LINE(204);
  ben::Array<El> items;
  BEN_TRACE_LINE(205);
  if ((__ben_field_or_len(ctl.requests) > static_cast<int64_t>(0LL))) {
    items.push_back(ui__Label(ben::String("ASKING FOR MORE TIME"), static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_muted(), ben::String("")));
    int64_t ri = static_cast<int64_t>(0LL);
    while ((ri < __ben_field_or_len(ctl.requests))) {
      items.push_back(app_ui__request_card(ctl.requests[ri], ri));
      ri += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(212);
  items.push_back(ui__Label(ben::String("KIDS AND WI-FI"), static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_muted(), ben::String("")));
  BEN_TRACE_LINE(213);
  ben::Array<El> kid_cards;
  BEN_TRACE_LINE(214);
  int64_t ci = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(215);
  while ((ci < __ben_field_or_len(ctl.children))) {
    kid_cards.push_back(app_ui__kid_card(ctl.children[ci], ci, ctl.downtime_enabled));
    ci += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(218);
  if ((__ben_field_or_len(kid_cards) >= static_cast<int64_t>(2LL))) {
    items.push_back(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ben::get_idx<0>(kid_cards), ben::get_idx<1>(kid_cards))));
    int64_t extra_i = static_cast<int64_t>(2LL);
    while ((extra_i < __ben_field_or_len(kid_cards))) {
      items.push_back(kid_cards[extra_i]);
      extra_i += static_cast<int64_t>(1LL);
    }
  } else {
    if ((__ben_field_or_len(kid_cards) == static_cast<int64_t>(1LL))) {
      items.push_back(ben::get_idx<0>(kid_cards));
    }
  }
  BEN_TRACE_LINE(227);
  auto wifi_status = ben::String("Wi-Fi is on · No daily limit");
  BEN_TRACE_LINE(228);
  auto wifi_tone = app_ui__c_ok();
  BEN_TRACE_LINE(229);
  if (ctl.wifi_locked) {
    wifi_status = ben::String("Locked off");
    wifi_tone = app_ui__c_off();
  } else {
    if ((!ctl.wifi_enabled)) {
      wifi_status = ben::String("On · Paused");
    }
  }
  BEN_TRACE_LINE(234);
  auto wifi_lock_lbl = ben::String("Lock Wi-Fi off");
  BEN_TRACE_LINE(235);
  auto wifi_lock_tone = ben::String("normal");
  BEN_TRACE_LINE(236);
  if (ctl.wifi_locked) {
    wifi_lock_lbl = ben::String("Unlock Wi-Fi");
    wifi_lock_tone = ben::String("danger");
  }
  BEN_TRACE_LINE(239);
  auto wifi_toggle_lbl = ben::String("Start Wi-Fi time");
  BEN_TRACE_LINE(240);
  if (ctl.wifi_enabled) {
    wifi_toggle_lbl = ben::String("Pause Wi-Fi time");
  }
  BEN_TRACE_LINE(243);
  auto wifi_card = ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), app_ui__c_surface(), app_ui__c_border(), ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), app_ui__c_accent_soft(), app_ui__c_accent_soft(), ben::String(""), [&]() { auto _v0 = ui__Label(ben::String("W"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), app_ui__c_accent(), ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()), ui__Column(static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("Wi-Fi"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__Label(wifi_status, static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), wifi_tone, ben::String("")))), app_ui__chip_btn(wifi_lock_lbl, ben::String("wifi:lock"), wifi_lock_tone, static_cast<int64_t>(10LL)), app_ui__chip_btn(wifi_toggle_lbl, ben::String("wifi:toggle"), ben::String("normal"), static_cast<int64_t>(10LL)))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  BEN_TRACE_LINE(257);
  auto dt_card = ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), app_ui__c_surface(), app_ui__c_border(), ben::String(""), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Switch(ben::String("Schedule bedtime Downtime (8:00 PM – 7:00 AM)"), ctl.downtime_enabled, static_cast<int64_t>(36LL), ben::String("toggle:downtime")), ui__Spacer(static_cast<int64_t>(1LL)), app_ui__chip_btn(ben::String("Edit Schedules"), ben::String("tab:schedules"), ben::String("normal"), static_cast<int64_t>(10LL)))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  BEN_TRACE_LINE(264);
  items.push_back(ben::move(wifi_card));
  BEN_TRACE_LINE(265);
  items.push_back(ben::move(dt_card));
  BEN_TRACE_LINE(266);
  return items;
}

El app_ui__stat_tile(const ben::String& label, const ben::String& val, const ben::String& sub) {
  BEN_TRACE_FN("app_ui__stat_tile", "src/app_ui.ben", 268);
  BEN_TRACE_LINE(269);
  ben::Array<El> ch = ben::make_arr_or_tup(ui__Label(label, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_muted(), ben::String("")), ui__Label(val, static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")));
  BEN_TRACE_LINE(273);
  if ((!sub.empty())) {
    ch.push_back(ui__Label(sub, static_cast<int64_t>(10LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_muted(), ben::String("")));
  }
  BEN_TRACE_LINE(275);
  return ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(10LL), app_ui__c_surface2(), app_ui__c_surface2(), ben::String(""), ch);
}

ben::Array<El> app_ui__build_history_view(const ScreenTimeController& ctl) {
  BEN_TRACE_FN("app_ui__build_history_view", "src/app_ui.ben", 277);
  BEN_TRACE_LINE(278);
  ben::Array<El> kid_btns;
  BEN_TRACE_LINE(279);
  int64_t ki = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(280);
  while ((ki < __ben_field_or_len(ctl.children))) {
    auto bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
    auto fg = app_ui__c_muted();
    if ((ctl.hist_kid_idx == ki)) {
      bg = app_ui__c_surface();
      fg = app_ui__c_text();
    }
    kid_btns.push_back(ui__Button(ctl.children[ki].name, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(10LL), static_cast<int64_t>(8LL), static_cast<int64_t>(12LL), (ctl.hist_kid_idx == ki), false, true, true, bg, true, fg, (ben::String("hist_kid:") + ben::to_str(ki))));
    ki += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(289);
  ben::Array<El> span_btns;
  BEN_TRACE_LINE(290);
  { auto __ben_iter = ben::make_arr_or_tup(ben::String("day"), ben::String("week"), ben::String("month"), ben::String("year"));
  for (const auto& sp : __ben_iter) {
    auto lbl = ben::String("Day");
    if ((sp == ben::String("week"))) {
      lbl = ben::String("Week");
    } else {
      if ((sp == ben::String("month"))) {
        lbl = ben::String("Month");
      } else {
        if ((sp == ben::String("year"))) {
          lbl = ben::String("Year");
        }
      }
    }
    auto bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
    auto fg = app_ui__c_muted();
    if ((ctl.hist_span == sp)) {
      bg = app_ui__c_surface();
      fg = app_ui__c_text();
    }
    span_btns.push_back(ui__Button(lbl, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(10LL), static_cast<int64_t>(8LL), static_cast<int64_t>(12LL), (ctl.hist_span == sp), false, true, true, bg, true, fg, (ben::String("hist_span:") + ben::to_str(sp))));
  } }
  BEN_TRACE_LINE(305);
  auto controls = ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(2LL), static_cast<int64_t>(3LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), true, app_ui__c_surface2(), ben::String(""), kid_btns), ui__Spacer(static_cast<int64_t>(1LL)), ui__Row(static_cast<int64_t>(2LL), static_cast<int64_t>(3LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), true, app_ui__c_surface2(), ben::String(""), span_btns)));
  BEN_TRACE_LINE(311);
  auto idx = ctl.hist_kid_idx;
  BEN_TRACE_LINE(312);
  if (((idx < static_cast<int64_t>(0LL)) || (idx >= __ben_field_or_len(ctl.children)))) {
    idx = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(314);
  auto ch = ctl.children[idx];
  BEN_TRACE_LINE(315);
  int64_t total_m = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(316);
  int64_t max_m = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(317);
  ben::Array<ben::String> series_strs;
  BEN_TRACE_LINE(318);
  { auto __ben_iter = ch.hist_week;
  for (const auto& v : __ben_iter) {
    total_m += v;
    if ((v > max_m)) {
      max_m = v;
    }
    series_strs.push_back(ben::to_str(v));
  } }
  BEN_TRACE_LINE(323);
  auto avg_m = (total_m / static_cast<int64_t>(7LL));
  BEN_TRACE_LINE(324);
  auto series_spec = ben::str_join(series_strs, ben::String(","));
  BEN_TRACE_LINE(326);
  auto period_title = ben::String("This week");
  BEN_TRACE_LINE(327);
  if ((ctl.hist_span == ben::String("day"))) {
    period_title = ben::String("Today");
  } else {
    if ((ctl.hist_span == ben::String("month"))) {
      period_title = ben::String("December 2026");
    } else {
      if ((ctl.hist_span == ben::String("year"))) {
        period_title = ben::String("2026");
      }
    }
  }
  BEN_TRACE_LINE(334);
  auto period_nav = ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("‹"), static_cast<int64_t>(30LL), static_cast<int64_t>(28LL), (-static_cast<int64_t>(1LL)), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), true, false, true, true, app_ui__c_surface2(), true, app_ui__c_text(), ben::String("hist_prev")), ui__Label(period_title, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(1LL), static_cast<int64_t>(1LL), app_ui__c_text(), ben::String("")), ui__Button(ben::String("›"), static_cast<int64_t>(30LL), static_cast<int64_t>(28LL), (-static_cast<int64_t>(1LL)), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), true, false, (ctl.hist_offset < static_cast<int64_t>(0LL)), true, app_ui__c_surface2(), true, app_ui__c_text(), ben::String("hist_next"))));
  BEN_TRACE_LINE(340);
  auto tiles = ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(app_ui__stat_tile(ben::String("Total"), policy__fmt_minutes(total_m), ben::String("")), app_ui__stat_tile(ben::String("Daily average"), policy__fmt_minutes(avg_m), ben::String("")), app_ui__stat_tile(ben::String("Busiest day"), (ben::String("Sat (") + ben::to_str(policy__fmt_minutes(max_m)) + ben::String(")")), ben::String("")), app_ui__stat_tile(ben::String("vs previous"), ben::String("-8%"), ben::String("last week"))));
  BEN_TRACE_LINE(347);
  auto day_names = ben::make_arr_or_tup(ben::String("Sun"), ben::String("Mon"), ben::String("Tue"), ben::String("Wed"), ben::String("Thu"), ben::String("Fri"), ben::String("Sat"));
  BEN_TRACE_LINE(348);
  ben::Array<El> bar_cols;
  BEN_TRACE_LINE(349);
  int64_t bi = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(350);
  while (((bi < static_cast<int64_t>(7LL)) && (bi < __ben_field_or_len(ch.hist_week)))) {
    auto bm = ch.hist_week[bi];
    auto bar_bg = app_ui__c_accent();
    if ((ctl.hist_selected_bar == bi)) {
      bar_bg = app_ui__c_ok();
    }
    auto pct = ((bm * static_cast<int64_t>(100LL)) / max_m);
    bar_cols.push_back(ui__Card(static_cast<int64_t>(6LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(8LL), app_ui__c_surface2(), app_ui__c_surface2(), (ben::String("hist_bar:") + ben::to_str(bi)), ben::make_arr_or_tup(ui__Label(day_names[bi], static_cast<int64_t>(11LL), (ctl.hist_selected_bar == bi), false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), app_ui__c_muted(), ben::String("")), ui__Progress(pct, static_cast<int64_t>(8LL)), ui__Label((ben::to_str(bm) + ben::String("m")), static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), bar_bg, ben::String("")))));
    bi += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(363);
  auto sel_idx = ctl.hist_selected_bar;
  BEN_TRACE_LINE(364);
  if (((sel_idx < static_cast<int64_t>(0LL)) || (sel_idx >= static_cast<int64_t>(7LL)))) {
    sel_idx = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(366);
  auto sel_m = ch.hist_week[sel_idx];
  BEN_TRACE_LINE(368);
  auto panel = ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), app_ui__c_surface(), app_ui__c_border(), ben::String(""), ben::make_arr_or_tup(ben::move(period_nav), ben::move(tiles), ui__Sparkline(series_spec, static_cast<int64_t>(54LL), max_m, false, app_ui__c_accent(), Color{static_cast<int64_t>(224LL), static_cast<int64_t>(137LL), static_cast<int64_t>(79LL), static_cast<int64_t>(255LL)}), ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), bar_cols), ui__Label((ben::to_str(day_names[sel_idx]) + ben::String(" · ") + ben::to_str(policy__fmt_minutes(sel_m)) + ben::String(" active screen time")), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_muted(), ben::String(""))));
  BEN_TRACE_LINE(376);
  auto sessions_card = ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), app_ui__c_surface(), app_ui__c_border(), ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Recent sessions"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("10:15 AM – 11:00 AM"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__Label(ben::String("kids-pc"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_muted(), ben::String("")), ui__Label(ben::String("45 min"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_accent(), ben::String(""))))));
  BEN_TRACE_LINE(384);
  return ben::make_arr_or_tup(ben::move(controls), ben::move(panel), ben::move(sessions_card));
}

ben::Array<El> app_ui__build_schedules_view(const ScreenTimeController& ctl) {
  BEN_TRACE_FN("app_ui__build_schedules_view", "src/app_ui.ben", 386);
  BEN_TRACE_LINE(387);
  ben::Array<El> kid_btns;
  BEN_TRACE_LINE(388);
  int64_t ki = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(389);
  while ((ki < __ben_field_or_len(ctl.children))) {
    auto bg = app_ui__c_surface2();
    auto fg = app_ui__c_muted();
    if ((ctl.sched_kid_idx == ki)) {
      bg = app_ui__c_accent_soft();
      fg = app_ui__c_accent();
    }
    kid_btns.push_back(ui__Button(ctl.children[ki].name, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), (ctl.sched_kid_idx == ki), false, true, true, bg, true, fg, (ben::String("sched_kid:") + ben::to_str(ki))));
    ki += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(398);
  auto idx = ctl.sched_kid_idx;
  BEN_TRACE_LINE(399);
  if (((idx < static_cast<int64_t>(0LL)) || (idx >= __ben_field_or_len(ctl.children)))) {
    idx = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(401);
  auto ch = ctl.children[idx];
  BEN_TRACE_LINE(403);
  ben::Array<El> limit_rows;
  BEN_TRACE_LINE(404);
  int64_t wd = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(405);
  while ((wd < static_cast<int64_t>(7LL))) {
    auto lim = ch.allowances[wd];
    auto on = (lim >= static_cast<int64_t>(0LL));
    auto lim_txt = ben::String("No limit");
    if (on) {
      lim_txt = policy__fmt_minutes(lim);
    }
    auto sw_lbl = ben::String("No limit");
    if (on) {
      sw_lbl = ben::String("Limit");
    }
    limit_rows.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(policy__weekday_short(wd), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(36LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__Switch(sw_lbl, on, static_cast<int64_t>(104LL), (ben::String("sched_day_toggle:") + ben::to_str(wd))), ui__Label(lim_txt, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), app_ui__c_muted(), ben::String("")), app_ui__chip_btn(ben::String("−15"), (ben::String("sched_day_add:") + ben::to_str(wd) + ben::String(":-15")), ben::String("normal"), static_cast<int64_t>(10LL)), app_ui__chip_btn(ben::String("+15"), (ben::String("sched_day_add:") + ben::to_str(wd) + ben::String(":15")), ben::String("normal"), static_cast<int64_t>(10LL)))));
    wd += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(423);
  ben::Array<El> day_chips;
  BEN_TRACE_LINE(424);
  wd = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(425);
  while ((wd < static_cast<int64_t>(7LL))) {
    auto dt_on = policy__has_day(ch.downtime_days, wd);
    auto dbg = app_ui__c_surface2();
    auto dfg = app_ui__c_muted();
    if (dt_on) {
      dbg = app_ui__c_accent();
      dfg = ui__rgb(static_cast<int64_t>(15LL), static_cast<int64_t>(23LL), static_cast<int64_t>(48LL));
    }
    day_chips.push_back(ui__Button(policy__weekday_letter(wd), static_cast<int64_t>(32LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(12LL), true, false, true, true, dbg, true, dfg, (ben::String("sched_dt_day:") + ben::to_str(wd))));
    wd += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(435);
  auto dt_box = ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), app_ui__c_bg(), app_ui__c_border(), ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), day_chips), ui__Label((ben::to_str(policy__fmt_hhmm_12h(ch.downtime_start)) + ben::String(" to ") + ben::to_str(policy__fmt_hhmm_12h(ch.downtime_end)) + ben::String(" (runs overnight)")), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String(""))));
  BEN_TRACE_LINE(440);
  auto save_bg = app_ui__c_surface2();
  BEN_TRACE_LINE(441);
  auto save_fg = app_ui__c_muted();
  BEN_TRACE_LINE(442);
  if (ctl.sched_dirty) {
    save_bg = app_ui__c_accent();
    save_fg = ui__rgb(static_cast<int64_t>(15LL), static_cast<int64_t>(23LL), static_cast<int64_t>(48LL));
  }
  BEN_TRACE_LINE(446);
  auto editor = ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), app_ui__c_surface(), app_ui__c_border(), ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), kid_btns), ui__Label(ben::String("Daily limit"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__Column(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, limit_rows), ui__Label(ben::String("Downtime"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ben::move(dt_box), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Save"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(16LL), static_cast<int64_t>(10LL), static_cast<int64_t>(12LL), true, false, ctl.sched_dirty, true, save_bg, true, save_fg, ben::String("sched_save"))))));
  BEN_TRACE_LINE(458);
  auto add_kid_card = ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), app_ui__c_surface(), app_ui__c_border(), ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Add a kid by their Linux user name"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__TextField(ctl.new_kid_text, ben::String("e.g. sam"), (ctl.focused_field == ben::String("new_kid")), static_cast<int64_t>(240LL), ben::String("field:new_kid"), ben::String(""), static_cast<int64_t>(0LL)), ui__Button(ben::String("Add"), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(16LL), static_cast<int64_t>(10LL), static_cast<int64_t>(12LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("add_kid"))))));
  BEN_TRACE_LINE(465);
  return ben::make_arr_or_tup(ben::move(editor), ben::move(add_kid_card));
}

ben::Array<El> app_ui__build_computers_view(const ScreenTimeController& ctl) {
  BEN_TRACE_FN("app_ui__build_computers_view", "src/app_ui.ben", 467);
  BEN_TRACE_LINE(468);
  ben::Array<El> comp_rows;
  BEN_TRACE_LINE(469);
  { auto __ben_iter = ctl.computers;
  for (const auto& comp : __ben_iter) {
    ben::Array<El> acct_els;
    { auto __ben_iter = comp.accounts;
    for (const auto& a : __ben_iter) {
      if (a.admin) {
        acct_els.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(a.name, static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__Label(ben::String("Administrator · never limited"), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_muted(), ben::String("")))));
      } else {
        auto mapped = ben::String("Not limited");
        if ((!a.kid.empty())) {
          mapped = a.kid;
        }
        ben::Array<El> badge_els = [&]() { auto _v0 = ui__Label(a.name, static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
        if (a.is_new) {
          badge_els.push_back(ui__Button(ben::String("New"), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(6LL), static_cast<int64_t>(6LL), static_cast<int64_t>(10LL), true, false, false, true, app_ui__c_accent(), true, ui__rgb(static_cast<int64_t>(15LL), static_cast<int64_t>(23LL), static_cast<int64_t>(48LL)), ben::String("")));
        }
        badge_els.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
        badge_els.push_back(ui__ComboBox(mapped, (ben::String("popup:map_acct:") + ben::to_str(comp.hostname) + ben::String(":") + ben::to_str(a.name)), static_cast<int64_t>(148LL), static_cast<int64_t>(28LL)));
        acct_els.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), badge_els));
      }
    } }
    comp_rows.push_back(ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), app_ui__c_surface(), app_ui__c_border(), ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(comp.hostname, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__Label((ben::String("Last check-in ") + ben::to_str(comp.last_seen)), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_muted(), ben::String("")))), ui__Button(ben::String("Remove"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(10LL), static_cast<int64_t>(8LL), static_cast<int64_t>(11LL), true, false, true, true, app_ui__c_surface2(), true, app_ui__c_off(), (ben::String("rm_computer:") + ben::to_str(comp.hostname))))), ui__Divider(), ui__Column(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, acct_els))));
  } }
  BEN_TRACE_LINE(500);
  auto add_card = ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), app_ui__c_surface(), app_ui__c_border(), ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Add a computer"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__TextField(ctl.new_host_text, ben::String("Hostname, e.g. kids-pc"), (ctl.focused_field == ben::String("new_host")), static_cast<int64_t>(240LL), ben::String("field:new_host"), ben::String(""), static_cast<int64_t>(0LL)), ui__Button(ben::String("Add"), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(16LL), static_cast<int64_t>(10LL), static_cast<int64_t>(12LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("add_computer"))))));
  BEN_TRACE_LINE(507);
  comp_rows.push_back(ben::move(add_card));
  BEN_TRACE_LINE(509);
  if ((!ctl.issued_token_val.empty())) {
    comp_rows.push_back(ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), app_ui__c_surface(), app_ui__c_accent(), ben::String(""), ben::make_arr_or_tup(ui__Label((ben::String("Token for ") + ben::to_str(ctl.issued_token_host)), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__Label(ctl.issued_token_val, static_cast<int64_t>(12LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_accent(), ben::String("")))));
  }
  BEN_TRACE_LINE(514);
  return comp_rows;
}

ben::Array<El> app_ui__build_account_view(const ScreenTimeController& ctl) {
  BEN_TRACE_FN("app_ui__build_account_view", "src/app_ui.ben", 516);
  BEN_TRACE_LINE(517);
  auto pw_state = ben::String("Not configured (run screentime-server hash-password)");
  BEN_TRACE_LINE(518);
  if (ctl.has_admin_hash) {
    pw_state = ben::String("Admin password hash configured");
  }
  BEN_TRACE_LINE(520);
  auto pw_card = ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), app_ui__c_surface(), app_ui__c_border(), ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Admin password"), static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__Label(pw_state, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_muted(), ben::String("")), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__TextField(ctl.pw_text, ben::String("New admin password (min 7 chars)"), (ctl.focused_field == ben::String("pw")), static_cast<int64_t>(240LL), ben::String("field:pw"), ben::String(""), static_cast<int64_t>(0LL)), ui__Button(ben::String("Change password"), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(14LL), static_cast<int64_t>(10LL), static_cast<int64_t>(12LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("pw:save"))))));
  BEN_TRACE_LINE(529);
  auto push_btn_lbl = ben::String("Turn on notifications");
  BEN_TRACE_LINE(530);
  if (ctl.push_enabled) {
    push_btn_lbl = ben::String("On for this device");
  }
  BEN_TRACE_LINE(532);
  auto push_card = ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), app_ui__c_surface(), app_ui__c_border(), ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Notifications on this device"), static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__WrapLabel(ben::String("Turn on built-in VAPID Web Push notifications to hear about time requests and grant +15/+30/+60 directly from your phone."), static_cast<int64_t>(12LL), false, app_ui__c_muted()), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(push_btn_lbl, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(14LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, (!ctl.push_enabled), true, ctl.push_enabled, app_ui__c_surface2(), true, app_ui__c_ok(), ben::String("push:toggle")), app_ui__chip_btn(ben::String("Send a test"), ben::String("push:test"), ben::String("normal"), static_cast<int64_t>(10LL)))), ui__Label((ben::to_str(ctl.push_devices) + ben::String(" device(s) signed up")), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_muted(), ben::String(""))));
  BEN_TRACE_LINE(542);
  auto alerts_card = ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), app_ui__c_surface(), app_ui__c_border(), ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Desktop alerts & sign-in screen"), static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(app_ui__chip_btn(ben::String("Preview 5-min Warning Toast"), ben::String("toggle:preview"), ben::String("normal"), static_cast<int64_t>(10LL)), app_ui__chip_btn(ben::String("Preview Sign-in Tile"), ben::String("toggle:greeter"), ben::String("normal"), static_cast<int64_t>(10LL))))));
  BEN_TRACE_LINE(549);
  return ben::make_arr_or_tup(ben::move(pw_card), ben::move(push_card), ben::move(alerts_card));
}

ben::Array<El> app_ui__build_settings_view(const ScreenTimeController& ctl) {
  BEN_TRACE_FN("app_ui__build_settings_view", "src/app_ui.ben", 551);
  BEN_TRACE_LINE(552);
  auto pw_msg = ben::String("Saved on server");
  BEN_TRACE_LINE(553);
  if ((!ctl.wifi_password_set)) {
    pw_msg = ben::String("Not set");
  }
  BEN_TRACE_LINE(555);
  auto router_card = ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), app_ui__c_surface(), app_ui__c_border(), ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Wi-Fi router"), static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__WrapLabel(ben::String("Switches 2.4 GHz and 5 GHz radios when Wi-Fi is out of time, in downtime, or locked (Netgear Nighthawk RS200)."), static_cast<int64_t>(12LL), false, app_ui__c_muted()), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Router URL:"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(90LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_muted(), ben::String("")), ui__Label(ctl.wifi_url, static_cast<int64_t>(12LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")))), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Username:"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(90LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_muted(), ben::String("")), ui__Label((ben::to_str(ctl.wifi_user) + ben::String(" · Password: ") + ben::to_str(pw_msg)), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")))), ui__Switch(ben::String("Switch the Wi-Fi by its schedule and time"), ctl.wifi_enabled, static_cast<int64_t>(36LL), ben::String("wifi:toggle"))));
  BEN_TRACE_LINE(569);
  ben::Array<El> tab_btns;
  BEN_TRACE_LINE(570);
  int64_t ti = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(571);
  { auto __ben_iter = ben::make_arr_or_tup(ben::String("Check"), ben::String("Turn on"), ben::String("Turn off"));
  for (const auto& lbl : __ben_iter) {
    auto bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
    auto fg = app_ui__c_muted();
    if ((ctl.wifi_script_tab == ti)) {
      bg = app_ui__c_surface();
      fg = app_ui__c_text();
    }
    tab_btns.push_back(ui__Button(lbl, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(12LL), static_cast<int64_t>(8LL), static_cast<int64_t>(12LL), (ctl.wifi_script_tab == ti), false, true, true, bg, true, fg, (ben::String("script_tab:") + ben::to_str(ti))));
    ti += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(580);
  auto code = storage__DEFAULT_STATUS_SCRIPT();
  BEN_TRACE_LINE(581);
  if ((ctl.wifi_script_tab == static_cast<int64_t>(1LL))) {
    code = storage__DEFAULT_ON_SCRIPT();
  } else {
    if ((ctl.wifi_script_tab == static_cast<int64_t>(2LL))) {
      code = storage__DEFAULT_OFF_SCRIPT();
    }
  }
  BEN_TRACE_LINE(586);
  ben::Array<El> test_row = [&]() { auto _v0 = ui__Button(ben::String("Test script"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(14LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("wifi:test")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(589);
  if ((!ctl.wifi_test_msg.empty())) {
    test_row.push_back(ui__Label(ctl.wifi_test_msg, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), app_ui__c_ok(), ben::String("")));
  }
  BEN_TRACE_LINE(592);
  auto scripts_card = ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), app_ui__c_surface(), app_ui__c_border(), ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Router scripts (QuickJS sandbox)"), static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__Row(static_cast<int64_t>(2LL), static_cast<int64_t>(3LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), true, app_ui__c_surface2(), ben::String(""), tab_btns), ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), app_ui__c_bg(), app_ui__c_border(), ben::String(""), [&]() { auto _v0 = ui__WrapLabel(code, static_cast<int64_t>(11LL), false, app_ui__c_muted()); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), test_row)));
  BEN_TRACE_LINE(600);
  return ben::make_arr_or_tup(ben::move(router_card), ben::move(scripts_card));
}

ben::Array<El> app_ui__build_popup_overlay(const ScreenTimeController& ctl, int64_t win_w) {
  BEN_TRACE_FN("app_ui__build_popup_overlay", "src/app_ui.ben", 602);
  BEN_TRACE_LINE(603);
  ben::Array<El> overlays;
  BEN_TRACE_LINE(604);
  if (((ctl.popup_kind == ben::String("custom_kid")) && (ctl.popup_target >= static_cast<int64_t>(0LL)))) {
    auto ti = ctl.popup_target;
    overlays.push_back(ui__Menu(((win_w / static_cast<int64_t>(2LL)) - static_cast<int64_t>(60LL)), static_cast<int64_t>(250LL), static_cast<int64_t>(200LL), ben::String("menu:close"), ben::make_arr_or_tup(ui__MenuItem(ben::String("+5 minutes"), (ben::String("bonus:") + ben::to_str(ti) + ben::String(":5")), false), ui__MenuItem(ben::String("+10 minutes"), (ben::String("bonus:") + ben::to_str(ti) + ben::String(":10")), false), ui__MenuItem(ben::String("+20 minutes"), (ben::String("bonus:") + ben::to_str(ti) + ben::String(":20")), false), ui__MenuSeparator(), ui__MenuItem(ben::String("+90 minutes"), (ben::String("bonus:") + ben::to_str(ti) + ben::String(":90")), false), ui__MenuItem(ben::String("+120 minutes"), (ben::String("bonus:") + ben::to_str(ti) + ben::String(":120")), false))));
  } else {
    if (((ctl.popup_kind == ben::String("custom_req")) && (ctl.popup_target >= static_cast<int64_t>(0LL)))) {
      auto ri = ctl.popup_target;
      overlays.push_back(ui__Menu((win_w / static_cast<int64_t>(2LL)), static_cast<int64_t>(145LL), static_cast<int64_t>(200LL), ben::String("menu:close"), ben::make_arr_or_tup(ui__MenuItem(ben::String("Grant +5 min"), (ben::String("req_resolve:") + ben::to_str(ri) + ben::String(":5")), false), ui__MenuItem(ben::String("Grant +10 min"), (ben::String("req_resolve:") + ben::to_str(ri) + ben::String(":10")), false), ui__MenuItem(ben::String("Grant +90 min"), (ben::String("req_resolve:") + ben::to_str(ri) + ben::String(":90")), false), ui__MenuSeparator(), ui__MenuItem(ben::String("Decline (No)"), (ben::String("req_resolve:") + ben::to_str(ri) + ben::String(":0")), false))));
    } else {
      if ((ctl.popup_kind == ben::String("map_acct"))) {
        ben::Array<El> items = [&]() { auto _v0 = ui__MenuItem(ben::String("Not limited"), ben::String("map_set:"), false); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
        { auto __ben_iter = ctl.children;
        for (const auto& c : __ben_iter) {
          items.push_back(ui__MenuItem(c.name, (ben::String("map_set:") + ben::to_str(c.username)), false));
        } }
        overlays.push_back(ui__Menu((win_w - static_cast<int64_t>(230LL)), static_cast<int64_t>(180LL), static_cast<int64_t>(200LL), ben::String("menu:close"), items));
      }
    }
  }
  BEN_TRACE_LINE(630);
  return overlays;
}

El app_ui__build_toast_overlay(const ScreenTimeController& ctl, int64_t win_w, int64_t win_h) {
  BEN_TRACE_FN("app_ui__build_toast_overlay", "src/app_ui.ben", 632);
  BEN_TRACE_LINE(633);
  auto glass_bg = ui__rgba(static_cast<int64_t>(26LL), static_cast<int64_t>(28LL), static_cast<int64_t>(34LL), static_cast<int64_t>(248LL));
  BEN_TRACE_LINE(634);
  auto glass_rim = ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(58LL));
  BEN_TRACE_LINE(635);
  auto card = ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(8LL), daemon__TOAST_W(), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), glass_bg, glass_rim, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("!"), static_cast<int64_t>(20LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), static_cast<int64_t>(11LL), true, false, true, true, app_ui__c_warn(), true, ui__rgb(static_cast<int64_t>(20LL), static_cast<int64_t>(20LL), static_cast<int64_t>(22LL)), ben::String("preview:dismiss")), ui__Label(ben::String("Screen time warning"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), app_ui__c_warn(), ben::String("")), ui__Button(ben::String("@icon:window-close-symbolic|window-close"), static_cast<int64_t>(22LL), static_cast<int64_t>(22LL), static_cast<int64_t>(4LL), static_cast<int64_t>(11LL), static_cast<int64_t>(11LL), true, false, true, true, app_ui__c_surface2(), true, app_ui__c_muted(), ben::String("preview:dismiss")))), ui__Label((ben::to_str(ctl.preview_minutes) + ben::String(" minutes of screen time left")), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__Progress(static_cast<int64_t>(92LL), static_cast<int64_t>(6LL)), ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("Request +15m"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(10LL), static_cast<int64_t>(13LL), static_cast<int64_t>(11LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("preview:req15")), ui__Button(ben::String("My parent is here"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(10LL), static_cast<int64_t>(13LL), static_cast<int64_t>(11LL), true, false, true, true, app_ui__c_surface2(), true, app_ui__c_text(), ben::String("toggle:greeter"))))));
  BEN_TRACE_LINE(648);
  return ui__Popup(((win_w - daemon__TOAST_W()) - static_cast<int64_t>(18LL)), ((win_h - daemon__TOAST_H()) - static_cast<int64_t>(18LL)), daemon__TOAST_W(), ben::String("preview:dismiss"), [&]() { auto _v0 = ben::move(card); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

El app_ui__build_greeter_overlay(const ScreenTimeController& ctl, int64_t win_w) {
  BEN_TRACE_FN("app_ui__build_greeter_overlay", "src/app_ui.ben", 650);
  BEN_TRACE_LINE(651);
  auto glass_bg = ui__rgba(static_cast<int64_t>(26LL), static_cast<int64_t>(28LL), static_cast<int64_t>(34LL), static_cast<int64_t>(249LL));
  BEN_TRACE_LINE(652);
  auto glass_rim = ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(58LL));
  BEN_TRACE_LINE(653);
  ben::Array<El> rows = [&]() { auto _v0 = ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Screen time — Sign-in Credential Tile"), static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__Button(ben::String("@icon:window-close-symbolic|window-close"), static_cast<int64_t>(22LL), static_cast<int64_t>(22LL), static_cast<int64_t>(4LL), static_cast<int64_t>(11LL), static_cast<int64_t>(11LL), true, false, true, true, app_ui__c_surface2(), true, app_ui__c_muted(), ben::String("greeter:close")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(659);
  { auto __ben_iter = ctl.children;
  for (const auto& c : __ben_iter) {
    auto rem = app_controller__child_remaining_min(c);
    auto st = (ben::to_str(policy__fmt_minutes(rem)) + ben::String(" left"));
    auto st_fg = app_ui__c_ok();
    if (c.locked) {
      st = ben::String("Locked");
      st_fg = app_ui__c_off();
    }
    rows.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(c.name, static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")), ui__Label(st, static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), st_fg, ben::String("")))));
  } }
  BEN_TRACE_LINE(670);
  rows.push_back(ui__Divider());
  BEN_TRACE_LINE(671);
  rows.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("Request more time"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("greeter:req15")), ui__Button(ben::String("My parent is here (+30m)"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, app_ui__c_surface2(), true, app_ui__c_text(), ben::String("greeter:parent_approve")))));
  BEN_TRACE_LINE(675);
  auto card = ui__Card(static_cast<int64_t>(16LL), static_cast<int64_t>(10LL), static_cast<int64_t>(380LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), glass_bg, glass_rim, ben::String(""), rows);
  BEN_TRACE_LINE(676);
  return ui__Popup(((win_w / static_cast<int64_t>(2LL)) - static_cast<int64_t>(190LL)), static_cast<int64_t>(140LL), static_cast<int64_t>(380LL), ben::String("greeter:close"), [&]() { auto _v0 = ben::move(card); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

UiTree app_ui__render_screentime_window(const ScreenTimeController& ctl, int64_t win_w, int64_t win_h, int64_t scroll_y) {
  BEN_TRACE_FN("app_ui__render_screentime_window", "src/app_ui.ben", 678);
  BEN_TRACE_LINE(679);
  auto page_title = ben::String("Today");
  BEN_TRACE_LINE(680);
  ben::Array<El> body_items;
  BEN_TRACE_LINE(681);
  if ((ctl.active_tab == ben::String("history"))) {
    page_title = ben::String("History");
    body_items = app_ui__build_history_view(ctl);
  } else {
    if ((ctl.active_tab == ben::String("schedules"))) {
      page_title = ben::String("Schedules");
      body_items = app_ui__build_schedules_view(ctl);
    } else {
      if ((ctl.active_tab == ben::String("computers"))) {
        page_title = ben::String("Computers");
        body_items = app_ui__build_computers_view(ctl);
      } else {
        if ((ctl.active_tab == ben::String("account"))) {
          page_title = ben::String("Account");
          body_items = app_ui__build_account_view(ctl);
        } else {
          if ((ctl.active_tab == ben::String("settings"))) {
            page_title = ben::String("Settings");
            body_items = app_ui__build_settings_view(ctl);
          } else {
            page_title = ben::String("Today");
            body_items = app_ui__build_today_view(ctl);
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(700);
  ben::Array<El> hdr_children = [&]() { auto _v0 = ui__Label(page_title, static_cast<int64_t>(18LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), app_ui__c_text(), ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(703);
  if ((!ctl.status_banner.empty())) {
    hdr_children.push_back(ui__Button(ctl.status_banner, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(10LL), static_cast<int64_t>(12LL), static_cast<int64_t>(11LL), true, false, false, true, app_ui__c_accent_soft(), true, app_ui__c_accent(), ben::String("")));
  }
  BEN_TRACE_LINE(705);
  hdr_children.push_back(ui__ChromeButtons());
  BEN_TRACE_LINE(707);
  auto hdr = ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(12LL), static_cast<int64_t>(46LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, app_ui__c_topbar(), ben::String(""), hdr_children);
  BEN_TRACE_LINE(708);
  auto scroll = ui__Scroll(scroll_y, static_cast<int64_t>(16LL), static_cast<int64_t>(12LL), static_cast<int64_t>(1LL), body_items);
  BEN_TRACE_LINE(710);
  auto main_pane = ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, app_ui__c_bg(), ben::make_arr_or_tup(ben::move(hdr), ben::move(scroll)));
  BEN_TRACE_LINE(715);
  ben::Array<El> root_children = [&]() { auto _v0 = ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), true, app_ui__c_bg(), ben::String(""), ben::make_arr_or_tup(app_ui__build_sidebar(ctl), ben::move(main_pane))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(721);
  { auto __ben_iter = app_ui__build_popup_overlay(ctl, win_w);
  for (const auto& ov : __ben_iter) {
    root_children.push_back(ov);
  } }
  BEN_TRACE_LINE(723);
  if (ctl.show_preview) {
    root_children.push_back(app_ui__build_toast_overlay(ctl, win_w, win_h));
  }
  BEN_TRACE_LINE(725);
  if (ctl.show_greeter) {
    root_children.push_back(app_ui__build_greeter_overlay(ctl, win_w));
  }
  BEN_TRACE_LINE(728);
  auto root = ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, app_ui__c_bg(), root_children);
  BEN_TRACE_LINE(729);
  return ui__build_themed(root, ui__hearth_dark(), win_w, win_h);
}

