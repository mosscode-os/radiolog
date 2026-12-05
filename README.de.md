# Funkbuch

[English](README.md) · **Deutsch**

> [!WARNING]
> **Noch nie auf echter Hardware getestet.** Mosscode lief bisher nur im Simulator auf dem PC und in Host-Tests. Die Treiber für das M5Stack PaperMono (E-Paper, Touch, LoRa, NFC, Energie) liefen noch auf keinem echten Gerät; die Inbetriebnahme beginnt Mitte Dezember 2026. Flashen kann fehlschlagen oder das Gerät in einen Zustand bringen, der eine Wiederherstellung braucht. Nutzung auf eigene Gefahr.

Zeigt den Funk (Frequenz, empfangene Pakete, Signal) und die letzten Nachrichten aller Chats und Kanäle des MeshCore-Knotens auf einer Seite. Fragt alle 2 s ab und zeichnet nur bei Änderungen neu, denn jede Änderung kostet einen E-Paper-Refresh.

*Bilder aus dem Simulator, deutsche Oberfläche.*

<table>
<tr>
<td align="center"><img src="docs/images/34-funkbuch-im-store.png" width="200" alt="Im Store"><br>Im Store</td>
<td align="center"><img src="docs/images/35-funkbuch-rechte.png" width="200" alt="Rechte"><br>Rechte</td>
<td align="center"><img src="docs/images/36-startbildschirm-mit-funkbuch.png" width="200" alt="Startbildschirm"><br>Startbildschirm</td>
<td align="center"><img src="docs/images/37-funkbuch.png" width="200" alt="Funkbuch"><br>Funkbuch</td>
</tr>
</table>

| | |
| --- | --- |
| ID | `org.mosscode.radiolog` |
| Version | 1.1.0 (aus `app.json`; Tags `vX.Y.Z`) |
| Gate-ABI | ab 0.14 |
| Rechte | `LORA_RX`, `LORA_TX` |

Zeigt: Mesh- und Funk-Importe (`mc_mesh_*`, `mc_radio_get`, Rechte `LORA_RX`/`LORA_TX`, Gate-ABI 0.8).

Sprachen: Deutsch und Englisch (Texte in `assets/strings.txt`, Name und Beschreibung in `app.json` unter `i18n`); die App folgt der Systemsprache.

## Bauen

Braucht das [Mosscode-SDK](https://github.com/mosscode-os/sdk) (clang mit dem Ziel `wasm32`, `wasm-ld`) und das Werkzeug `spore` aus dem OS-Repo. Liegen `sdk/` und `mosscode/` neben diesem Repo oder eine Ebene höher (Arbeitsordner mit `apps/<app>`), genügt:

```sh
./build.sh            # -> build/org.mosscode.radiolog-1.1.0.spore
```

Sonst das SDK mit `MOSSCODE_SDK=/pfad/zum/sdk` angeben. In den Store kommt die App über den Katalog [mosscode-os/spores](https://github.com/mosscode-os/spores) (`apps/org.mosscode.radiolog/spore.json`), der sie aus einem festen Commit dieses Repos baut und signiert.

Zum Ausprobieren im Simulator: App entpackt nach `sd/apps/org.mosscode.radiolog/` legen (`app.json`, `app.wasm`) und in den Einstellungen den Entwicklermodus einschalten, siehe SDK-README.

## Lizenz

MIT, siehe [LICENSE](LICENSE).
