# Test notes · v0.1.0-alpha.1

| Check | Result on the development host |
| --- | --- |
| Private stage reconstructed using local inputs | SHA-256 matched stage29.sha256 |
| Native loader rebuilt with the reference compiler and normalized source path | SHA-256 `10ba87c7073f5b687c855748ea19fe4512d8d3447ec40209caefbe7d4bd25862` |
| Session persistence | The two original processes were still present at the 41-minute check. Chat and Chrome reconnected after a subsequent normal restart. |
| Input | Cyrillic, spaces and digits entered into a draft and cleared without sending |
| Real chat to local GTK adapter | Muse selected Robin from Whale, Robin and Wolf. GTK reported one change of selection. |
| Read-only window grant | Four controls identified, zero buttons available to press. Grant revoked. |
| Viewer | Manual selection change visible, last frame cleared after 60 seconds |
| Native Computer Use | Startup authorization, accessibility and screen capture all reported false |
| Clean installation and other builds | Pending |

## Viewer lifecycle

| Before | Changed selection | Expired |
| --- | --- | --- |
| ![Initial selection](../assets/Muse-209-before.png) | ![Robin selected](../assets/Muse-209-after.png) | ![Preview cleared](../assets/Muse-209-end.png) |

The images show a synthetic GTK window. No private chat or customer content is included. CI exercises the public subset without proprietary inputs. The numbered development tests outside tools/test can require system services, installed helpers and the reference account.

## Next milestones

- Document an independently reproduced clean installation.
- Investigate supported native permission flows and verify an end-to-end Computer Use task.
- Test additional desktop environments and improve localization.
