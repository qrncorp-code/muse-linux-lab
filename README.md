![Muse Linux Lab — three floating windows](assets/cover.png)

# Muse Linux Lab

[![Linux checks](https://github.com/qrncorp-code/muse-linux-lab/actions/workflows/test.yml/badge.svg)](https://github.com/qrncorp-code/muse-linux-lab/actions/workflows/test.yml)
[![Source release](https://img.shields.io/github/v/release/qrncorp-code/muse-linux-lab?include_prereleases&color=4263eb)](https://github.com/qrncorp-code/muse-linux-lab/releases)
[![Support development](https://img.shields.io/badge/Support-Linux%20integration-16a085)](DONATE.md)

[Русский](docs/RU.md) · [Build guide](docs/BUILD.md) · [Test results](docs/STATUS.md) · [Support the project](DONATE.md)

An independent compatibility environment for running the **macOS build of Muse 18.2 on x86-64 Linux**. It connects a version-specific loader to WebKitGTK, X11, Linux accessibility services and a local Chrome companion.

> [!IMPORTANT]
> **Experimental source release.** Muse, Apple binaries, fonts, system caches and user profiles are excluded. A complete launch requires separately supplied compatible inputs. The desktop integration works on the reference host. A clean-machine installation remains unverified.

## Try the Linux controls without Muse

On Ubuntu 24.04 with an X11 desktop, use a regular account. Run the tests first, then open a local panel and choose a disposable window.

```bash
sudo apt install git
git clone https://github.com/qrncorp-code/muse-linux-lab.git
cd muse-linux-lab
sudo apt install gcc python3-gi python3-xlib python3-pil python3-cryptography \
  gir1.2-gtk-3.0 gir1.2-atspi-2.0 at-spi2-core dbus-x11 xvfb xauth
PATH=/usr/bin:/bin bash tools/test
tools/panel --screen
```

| Try | What happens |
| --- | --- |
| `tools/panel --screen` | Preview a single selected window locally for up to 60 seconds. |
| `tools/panel --access` | Grant temporary access and inspect how many controls are available. |
| `tools/doctor` | Check the host and separately supplied inputs for the full build. |

## Two independent permissions

![Local preview of a synthetic GTK test window](assets/Muse-209-after.png)

The viewer refreshes once per second. Stop it or switch windows to clear the image. The preview does not create an automation grant.

![Read-only access with four controls and zero buttons available](assets/Muse-209-access.png)

The accessibility panel can grant read-only access or allow presses. A grant may outlive the panel. Revoke it explicitly when finished.

## What runs today

| Capability | Reference host |
| --- | --- |
| Workspace, chat, persistent local profile, Chrome link | Observed after restart |
| Cyrillic input, attachments, local projects | Tested paths available |
| Linux window preview, checkboxes, radio groups | Verified with local test windows |
| Built-in Computer Use | Blocked by native authorization and macOS permissions |
| Wayland, other Muse versions, clean installation | Unverified |

The Linux adapter can apply a previously approved selection from a chat reply. Native autonomous Computer Use remains an open milestone. See [how the pieces fit together](docs/BUILD.md) before attempting a full launch.

## Help bring Muse to Linux

[**Donate to Linux integration**](DONATE.md) via BTC, BCH, DOGE, LTC, XRP or ETH. Contributions help us test more desktops, simplify setup and improve window control. Reproducible [bug reports](CONTRIBUTING.md) are equally welcome.

Independent community project. No affiliation with or endorsement by Meta or Apple. See [distribution notes](NOTICE.md).
