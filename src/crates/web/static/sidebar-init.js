(function () {
  try {
    var d = document.documentElement;
    d.classList.add("sidebar-init");
    var w = parseInt(localStorage.getItem("screentime.sidebarWidth"), 10);
    if (w >= 180 && w <= 420) d.style.setProperty("--sidebar-w", w + "px");
    if (localStorage.getItem("screentime.sidebarHidden") === "1") d.classList.add("sidebar-hidden");
  } catch (_) {}
})();
