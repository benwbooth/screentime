import init from "/screentime_web.js";

const SIDEBAR_DEF_W = 220;
const SIDEBAR_MIN_W = 180;
const SIDEBAR_MAX_W = 420;
const SIDEBAR_K_HIDE = "screentime.sidebarHidden";
const SIDEBAR_K_W = "screentime.sidebarWidth";

function clampSidebarW(x) {
  const maxW = Math.min(SIDEBAR_MAX_W, Math.floor(window.innerWidth * 0.45));
  return Math.round(Math.max(SIDEBAR_MIN_W, Math.min(maxW, x)));
}

function isSidebarHidden() {
  return document.documentElement.classList.contains("sidebar-hidden");
}

function syncToggleBtns() {
  const expanded = String(!isSidebarHidden());
  for (const btn of document.querySelectorAll(".sidebar-toggle")) {
    btn.setAttribute("aria-expanded", expanded);
  }
}

function toggleSidebar() {
  const hidden = document.documentElement.classList.toggle("sidebar-hidden");
  try { localStorage.setItem(SIDEBAR_K_HIDE, hidden ? "1" : "0"); } catch (_) {}
  syncToggleBtns();
}

function sidebarToggleSvg() {
  const ns = "http://www.w3.org/2000/svg";
  const s = document.createElementNS(ns, "svg");
  s.setAttribute("viewBox", "0 0 16 16");
  s.setAttribute("width", "16");
  s.setAttribute("height", "16");
  s.setAttribute("fill", "none");
  s.setAttribute("stroke", "currentColor");
  s.setAttribute("stroke-width", "1.35");
  s.setAttribute("stroke-linecap", "round");
  s.setAttribute("stroke-linejoin", "round");
  s.setAttribute("aria-hidden", "true");
  const r = document.createElementNS(ns, "rect");
  r.setAttribute("x", "1.75");
  r.setAttribute("y", "2.75");
  r.setAttribute("width", "12.5");
  r.setAttribute("height", "10.5");
  r.setAttribute("rx", "2.1");
  const p1 = document.createElementNS(ns, "path");
  p1.setAttribute("d", "M 6.25 2.75 L 6.25 13.25");
  const p2 = document.createElementNS(ns, "path");
  p2.setAttribute("d", "M 3.4 5.75 L 4.6 5.75 M 3.4 8.0 L 4.6 8.0");
  p2.setAttribute("stroke-width", "1.15");
  s.appendChild(r);
  s.appendChild(p1);
  s.appendChild(p2);
  return s;
}

function createToggleBtn() {
  const btn = document.createElement("button");
  btn.type = "button";
  btn.id = "st-sidebar-toggle";
  btn.className = "sidebar-toggle";
  btn.title = "Toggle sidebar (Ctrl+Alt+S)";
  btn.setAttribute("aria-label", "Toggle sidebar");
  btn.setAttribute("aria-expanded", String(!isSidebarHidden()));
  btn.addEventListener("click", toggleSidebar);
  btn.appendChild(sidebarToggleSvg());
  return btn;
}

function ensureSidebarEnhancements() {
  let resizer = document.getElementById("st-sidebar-resizer");
  const hasShell = Boolean(document.querySelector(".shell"));
  if (hasShell) {
    if (!resizer) {
      resizer = document.createElement("div");
      resizer.id = "st-sidebar-resizer";
      resizer.className = "sidebar-resizer";
      resizer.title = "Drag to resize · double-click to reset";
      resizer.setAttribute("aria-hidden", "true");
      let dragging = false;
      let curW = SIDEBAR_DEF_W;
      const onMove = (e) => {
        if (!dragging) return;
        curW = clampSidebarW(e.clientX);
        document.documentElement.style.setProperty("--sidebar-w", `${curW}px`);
      };
      const endDrag = (e) => {
        if (!dragging) return;
        dragging = false;
        resizer.classList.remove("dragging");
        document.documentElement.classList.remove("sidebar-resizing");
        window.removeEventListener("pointermove", onMove);
        window.removeEventListener("pointerup", endDrag);
        window.removeEventListener("pointercancel", endDrag);
        try { if (resizer.hasPointerCapture(e.pointerId)) resizer.releasePointerCapture(e.pointerId); } catch (_) {}
        try { localStorage.setItem(SIDEBAR_K_W, String(curW)); } catch (_) {}
      };
      resizer.addEventListener("pointerdown", (e) => {
        if (e.button !== 0 || isSidebarHidden()) return;
        e.preventDefault();
        dragging = true;
        resizer.classList.add("dragging");
        document.documentElement.classList.add("sidebar-resizing");
        try { resizer.setPointerCapture(e.pointerId); } catch (_) {}
        window.addEventListener("pointermove", onMove);
        window.addEventListener("pointerup", endDrag);
        window.addEventListener("pointercancel", endDrag);
        curW = clampSidebarW(e.clientX);
        document.documentElement.style.setProperty("--sidebar-w", `${curW}px`);
      });
      resizer.addEventListener("dblclick", () => {
        document.documentElement.style.setProperty("--sidebar-w", `${SIDEBAR_DEF_W}px`);
        try { localStorage.setItem(SIDEBAR_K_W, String(SIDEBAR_DEF_W)); } catch (_) {}
      });
      document.body.appendChild(resizer);
    }
    resizer.hidden = false;
    for (const head of document.querySelectorAll(".shell .page-head")) {
      if (!head.querySelector(".sidebar-toggle")) {
        head.prepend(createToggleBtn());
      }
    }
  } else if (resizer) {
    resizer.hidden = true;
  }
}

window.addEventListener("keydown", (e) => {
  if (e.ctrlKey && e.altKey && !e.shiftKey && !e.metaKey && e.key && e.key.toLowerCase() === "s") {
    const t = e.target;
    if (t && (t.tagName === "INPUT" || t.tagName === "TEXTAREA" || t.tagName === "SELECT" || t.isContentEditable)) return;
    if (!document.querySelector(".shell")) return;
    e.preventDefault();
    toggleSidebar();
  }
});

init().then(() => {
  ensureSidebarEnhancements();
  const obs = new MutationObserver(() => ensureSidebarEnhancements());
  obs.observe(document.body, { childList: true, subtree: true });
  requestAnimationFrame(() => requestAnimationFrame(() => {
    document.documentElement.classList.remove("sidebar-init");
  }));
});
