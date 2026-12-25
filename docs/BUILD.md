# Building the environment

## Reference configuration

Ubuntu 24.04 x86-64, systemd, X11 display `:1`, GTK 3, WebKitGTK 4.1, Python 3.12 and a dedicated account named `desktop` with UID 1000, home `/home/desktop` and Xauthority in that directory. The launcher and the Chrome adapter assume these paths. The native worker drops privileges. Some orchestration and installation steps run as root. Use an isolated, disposable Linux machine with no personal data. Review the scripts before using them.

## Architecture

```mermaid
flowchart LR
  Inputs[Local app + system inputs] --> Stage[Local stage]
  Stage --> Loader[Linux loader]
  Loader <--> Services[Darling helpers]
  Loader <--> View[WebKitGTK]
  View <--> Desktop[X11 desktop]
  Desktop --> Panel[GTK window controls]
  Panel --> AX[AT-SPI]
  Panel --> Preview[Single-window preview]
```

The directory name `v29` is a stable path used by the launcher. The loader revision is 200 and the desktop adapters are at 209. The loader targets specific memory layouts. Replacing the input hashes to force another version through is unsupported.

## Standalone tests

The [quick start](../README.md) covers the public tests. The GTK fixtures run under Xvfb on a private D-Bus session. A live panel needs a working user session, AT-SPI and X11 with Composite and XRes. The UI currently uses Russian. **Отозвать** revokes access. **Остановить просмотр** stops the viewer.

## Full reference build

1. Use a fresh root-owned checkout at `/opt/muse-test`. Keep that directory and every ancestor protected from writes by other users. Never run these scripts from an untrusted checkout. Keep the checkout readable by the desktop account where needed.
2. In addition to the test dependencies, the reference host uses `gir1.2-webkit2-4.1 python3-av python3-numpy x11-utils util-linux curl`, a working Darling installation in `/usr/libexec/darling`, a Mach-O targeting Clang at `swift/usr/bin/clang` and LLD at `linker/usr/bin/ld64.lld-17`. Supply and test these separately. The scripts use the Darling launch agents and the specific libdispatch and libxpc builds pinned in `dispatch170.py` and `check200`.
3. Provide the following files locally from sources you are authorized to use. No downloader is included.

| Location | Required content |
| --- | --- |
| `/opt/mac-launcher/Muse.app` | Complete Muse 18.2 bundle including Sparkle and hatch resources |
| `v29/cache`, `v29/cache.map` | x86_64h shared cache 25G429, seven mapped files named dsc through dsc.06, matching map |
| `v29/fonts`, `v29/resources`, `v29/extra` | Matching fonts and system resources. See inputs.sha256 and extra.sha256 for paths |
| `v29/tramp.dylib` | Matching local runtime input listed in tramp.sha256 |

The manifests give required names and digests. Missing inputs block a full build. The source distribution does not supply a Mac cache extraction workflow or guarantee that a stock Darling package matches the reference system.

4. Check the prerequisites and build from the repository root. The build writes a large private image containing app and system data. Keep it local.

```bash
tools/doctor
tools/build
```

5. In a fresh disposable host only, inspect `tools/install` and its helper scripts. Installation writes system services and helper files. It refuses an existing installation. It has no automatic rollback. Take a VM snapshot first. Run the following from a trusted root shell with the desktop session active.

```bash
cd /opt/muse-test
tools/install --fresh-host
bash v29/check200 smoke
```

6. Only after a successful smoke test, run `systemctl enable --now muse24.socket`. From a terminal in the desktop session run `muse24-open`. F10 closes the workspace. To stop accepting launches use `systemctl disable --now muse24.socket`. Restore the VM snapshot to remove the system changes.

### Optional integrations

For Chrome, install the official extension independently. As the desktop user, copy `v29/com.meta.muse.endo.json` into `~/.config/google-chrome/NativeMessagingHosts/` only if there is no conflicting registration. Restart Chrome and check `muse-monitor`. No browser profile or extension is included. Speech requires a separate local model and environment and is experimental.

### Validation boundaries

The checkout was used to regenerate the private stage and the loader with matching SHA-256 digests on the existing reference machine. The full installation sequence has not been executed on a blank machine. Use [the status report](STATUS.md) to distinguish those checks.
