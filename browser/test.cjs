const { chromium } = require("playwright"),
  { spawn, execFileSync } = require("node:child_process"),
  fs = require("node:fs"),
  path = require("node:path"),
  os = require("node:os"),
  net = require("node:net"),
  assert = require("node:assert/strict"),
  { once } = require("node:events");
const live = process.argv.includes("--live");
const assets = process.env.SCREEN_TEST_WEB || path.join(__dirname, "../web");
async function test() {
  let b, server;
  const tmp = fs.mkdtempSync(path.join(os.tmpdir(), "screen-test-")),
    password = require("node:crypto").randomUUID();
  try {
    let origin = "https://screentime.benwbooth-nixos.duckdns.org";
    if (!live) {
      const bin =
        process.env.SCREEN_TEST_BIN ||
        path.join(os.homedir(), ".local/bin/screentime-server");
      const socket = net.createServer().listen(0, "127.0.0.1");
      await once(socket, "listening");
      const address = "127.0.0.1:" + socket.address().port;
      socket.close();
      await once(socket, "close");
      origin = "http://" + address;
      const hash = execFileSync(bin, ["hash-password"], {
        input: password + "\n",
        encoding: "utf8",
      }).trim();
      const env = Object.fromEntries(
        Object.entries(process.env).filter(
          ([k]) => !k.startsWith("SCREENTIME_"),
        ),
      );
      server = spawn(bin, ["serve"], {
        cwd: tmp,
        env: {
          ...env,
          HOME: tmp,
          SCREENTIME_LISTEN: address,
          SCREENTIME_WEB_DIR: assets,
          SCREENTIME_PUBLIC_URL: origin,
          SCREENTIME_DB: "sqlite://" + tmp + "/fixture.db",
          SCREENTIME_ADMIN_PASSWORD_HASH: hash,
        },
        stdio: ["ignore", "ignore", "inherit"],
      });
      await once(server, "spawn");
      for (let i = 0; i < 100; i++) {
        if (server.exitCode !== null) throw Error("Server exited");
        if (
          await fetch(origin).then(
            (r) => r.ok,
            () => false,
          )
        )
          break;
        await new Promise((r) => setTimeout(r, 100));
      }
    }
    b = await chromium.launch({ executablePath: process.env.CHROMIUM });
    const p = await b.newPage(),
      errors = [],
      scripts = [];
    p.setDefaultTimeout(6000);
    p.on("pageerror", (e) => {
      errors.push(e.message);
      console.error(e.message);
    });
    p.on("request", (r) => {
      if (r.resourceType() === "script")
        scripts.push(new URL(r.url()).pathname);
    });
    if (!live) await p.clock.install();
    await p.goto(origin);
    await p.waitForSelector("#login:visible");
    assert.equal(await p.getAttribute("#password", "type"), "password");
    assert.deepEqual(scripts, ["/benui.js"]);
    for (const f of ["benui.js", "screentime.ben.wasm", "layout.css"]) {
      const r = await p.request.get(origin + "/" + f);
      assert.ok(
        (await r.body()).equals(fs.readFileSync(path.join(assets, f))),
        f,
      );
    }
    if (live) {
      console.log("Screen time public signed-out screen and files passed");
      return;
    }
    async function send(path, selector) {
      const done = p.waitForResponse((r) =>
        new URL(r.url()).pathname.endsWith(path),
      );
      await p.click(selector);
      const res = await done;
      assert.ok(res.ok(), path + " " + res.status());
    }
    await p.fill("#password", password);
    await send("/api/login", "#submit");
    await p.waitForSelector("#app:visible");
    await p.getByLabel("Username", { exact: true }).fill("sample");
    await send("/api/users", "button:text('Add a person')");
    await p.waitForSelector("h2:text('sample')");
    const { DatabaseSync } = require("node:sqlite");
    const db = new DatabaseSync(path.join(tmp, "fixture.db"));
    db.exec(
      "INSERT INTO time_requests(user_id,host,requested_minutes,reason,action_token_hash,created_at) SELECT id,'example',15,'Test request','unused',strftime('%Y-%m-%dT%H:%M:%SZ','now') FROM users WHERE username='sample'",
    );
    await p.click("#refresh");
    await send("/resolve", "button:text('Grant')");
    assert.equal(
      db.prepare("SELECT granted_minutes FROM time_requests").get()
        .granted_minutes,
      15,
    );
    db.close();
    await p.click("#schedules");
    const sample = p.locator(".card").filter({ hasText: "sample" });
    await sample.locator(".days input").first().fill("61");
    await send(
      "/sample/allowances",
      ".card:has-text('sample') button:text('Save daily limits')",
    );
    await p.waitForFunction(() =>
      Array.from(document.querySelectorAll(".card")).some(
        (c) =>
          c.textContent.includes("sample") &&
          c.querySelector(".days input")?.value === "61",
      ),
    );
    await sample.getByText("Add window").click();
    const reloaded = p.waitForResponse((r) =>
      r.url().endsWith("/api/overview"),
    );
    await send(
      "/sample/downtime",
      ".card:has-text('sample') button:text('Save downtime')",
    );
    const updated = (await (await reloaded).json()).users.find(
      (u) => u.username === "sample",
    );
    assert.equal(updated.downtime.length, 1);
    assert.equal(updated.downtime[0].days.length, 7);
    await p.click("#history");
    await p.waitForSelector("#content h2:text('sample')");
    await p.click("#machines");
    await p.waitForSelector("button:text('Add machine')");
    await p.click("#wifi");
    await p.waitForSelector("button:text('Save router settings')");
    await p.click("#settings");
    await p.waitForSelector("button:text('Sign out')");
    await p.click("#today");
    await p.waitForSelector("h2:text('sample')");
    const signedOut = p.waitForResponse((r) => r.url().endsWith("/api/logout"));
    await p.clock.fastForward(301000);
    await signedOut;
    await p.waitForSelector("#auth:visible");
    assert.equal(await p.locator("#content").innerText(), "");
    assert.deepEqual(errors, []);
    console.log(
      "Screen time disposable account, schedules, downtime, navigation and idle sign-out passed",
    );
  } finally {
    if (b) await b.close();
    if (server?.pid && server.exitCode === null && server.kill())
      await once(server, "exit");
    fs.rmSync(tmp, { recursive: true, force: true });
  }
}
test().catch((e) => {
  console.error(e);
  process.exitCode = 1;
});
