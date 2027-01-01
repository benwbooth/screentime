from pathlib import Path
import tempfile, subprocess, shutil, os, re, sys

here = Path(__file__).resolve().parent
bridge = Path(os.getenv("BENUI_WEB", here.parent.parent / "home-services" / "benui"))
web = here.parent / "web"
out = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else web
out.mkdir(exist_ok=True, parents=True)
with tempfile.TemporaryDirectory() as tmp:
    shutil.copy(here / "shell.ben", tmp)
    subprocess.run(
        [
            shutil.which("ben") or Path.home() / ".local/bin/ben",
            "lang",
            "build",
            "shell.ben",
            "shell",
        ],
        cwd=tmp,
        check=True,
    )
    page = subprocess.check_output([Path(tmp) / "shell"], cwd=tmp, text=True)
    body = re.sub(' style="[^"]*"', "", page.split("<body>")[1].split("<script")[0])
    login, nav = body.split('<div class="ben-row ben-responsive" id="nav">')
    login = (
        login.split('id="login">')[1]
        .removesuffix("</div>")
        .replace(
            'type="text" class="ben-input" id="password"',
            'type="password" required id="password" autocomplete="current-password" aria-label="Password"',
        )
        .replace(
            'type="button" class="ben-btn" id="submit"',
            'type="submit" class="primary" id="submit"',
        )
    )
    nav = (
        nav.replace('class="ben-btn"', 'class="nav-item"')
        .replace(
            '</div><button type="button" class="nav-item" id="control"',
            '</div><template><button type="button" class="control"',
        )
        .removesuffix("</div>")
    )
    assert 'type="password"' in login and 'class="control"' in nav
    html = (
        (here / "head.html").read_text()
        + f"""<body><div class="login" id="auth" hidden><form class="card login-card" id="login" method="post"><img src="/icon.svg" class="logo" alt="">{login}</form></div>
<div class="shell" id="app" hidden><div class="nav" id="nav">{nav}</template><div id="resize" class="sidebar-resizer"></div>
<main class="content"><header><button type="button" class="sidebar-toggle" id="menu" aria-label="Toggle sidebar">☰</button><h1 id="title"></h1><button id="refresh">Refresh</button></header>
<div id="content"></div></main></div><div class="toast" role="status" id="status">Opening Screen time…</div><dialog id="sheet"></dialog>
<script type="module" src="/benui.js" data-wasm="/screentime.ben.wasm"></script>"""
    )
    subprocess.run(
        [
            sys.executable,
            bridge / "compile.py",
            Path(tmp) / "screentime.ben.wasm",
            here / "app.ben",
            here / "views.ben",
        ],
        check=True,
    )
    for name in ["benui.js", "screentime.ben.wasm"]:
        shutil.copyfile(Path(tmp) / name, out / name)
    for name in [
        "styles.css",
        "icon.svg",
        "manifest.webmanifest",
        "icon-192.png",
        "icon-512.png",
    ]:
        if out != web:
            shutil.copyfile(web / name, out / name)
    shutil.copyfile(here / "layout.css", out / "layout.css")
    (out / "index.html").write_text(html)
