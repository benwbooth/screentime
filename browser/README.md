# Screen time Web

Build with `python3 browser/build.py` or pass a directory to stage a preview.
The BenUI shell and controller use the shared browser host in
../home-services/benui (override BENUI_WEB). Deploy the generated files with
the existing stylesheet and icons. Restart the server for its new asset ETag.

Run `node browser/test.cjs` with Node 24, Playwright, CHROMIUM and a built
screentime-server. SCREEN_TEST_WEB and SCREEN_TEST_BIN override the inputs.
The test uses a temporary database, a random password, a synthetic request and
a simulated browser clock. Use --live for signed-out verification only.
