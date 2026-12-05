# Funkbuch (Radio log)

**English** · [Deutsch](README.de.md)

> [!WARNING]
> **Never tested on real hardware.** Mosscode has so far only run in the desktop simulator and in host tests. The drivers for the M5Stack PaperMono (e-paper, touch, LoRa, NFC, power) have not run on a real device yet; hardware bring-up starts in mid-December 2026. Flashing may fail or leave the device in a state that needs recovery. Use at your own risk.

Shows the radio (frequency, received packets, signal) and the latest messages of all chats and channels of the MeshCore node on one page. Polls every 2 s and redraws only on changes, because every change costs an e-paper refresh.

*Screenshots from the simulator, German UI.*

<table>
<tr>
<td align="center"><img src="docs/images/34-funkbuch-im-store.png" width="200" alt="In the store"><br>In the store</td>
<td align="center"><img src="docs/images/35-funkbuch-rechte.png" width="200" alt="Permissions"><br>Permissions</td>
<td align="center"><img src="docs/images/36-startbildschirm-mit-funkbuch.png" width="200" alt="Home screen"><br>Home screen</td>
<td align="center"><img src="docs/images/37-funkbuch.png" width="200" alt="Radio log"><br>Radio log</td>
</tr>
</table>

| | |
| --- | --- |
| ID | `org.mosscode.radiolog` |
| Version | 1.1.0 (from `app.json`; tags `vX.Y.Z`) |
| Gate ABI | 0.14 and later |
| Permissions | `LORA_RX`, `LORA_TX` |

Demonstrates: mesh and radio imports (`mc_mesh_*`, `mc_radio_get`, permissions `LORA_RX`/`LORA_TX`, gate ABI 0.8).

Languages: German and English (texts in `assets/strings.txt`, name and description in `app.json` under `i18n`); the app follows the system language.

## Building

Needs the [Mosscode SDK](https://github.com/mosscode-os/sdk) (clang with the `wasm32` target, `wasm-ld`) and the `spore` tool from the OS repo. If `sdk/` and `mosscode/` sit next to this repo or one level up (a working folder with `apps/<app>`), this is enough:

```sh
./build.sh            # -> build/org.mosscode.radiolog-1.1.0.spore
```

Otherwise give the SDK with `MOSSCODE_SDK=/path/to/sdk`. The app reaches the store through the catalog [mosscode-os/spores](https://github.com/mosscode-os/spores) (`apps/org.mosscode.radiolog/spore.json`), which builds and signs it from a fixed commit of this repo.

To try it in the simulator: place the unpacked app in `sd/apps/org.mosscode.radiolog/` (`app.json`, `app.wasm`) and enable developer mode in the settings, see the SDK README.

## License

MIT, see [LICENSE](LICENSE).
