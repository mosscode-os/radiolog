#!/usr/bin/env bash
# Builds the app and packs it as <id>-<version>.spore.
#   ./build.sh [OUTDIR]      (default: build/)
# Needs the Mosscode SDK: MOSSCODE_SDK, else sdk/ next to this repository or
# one level up (a working folder with apps/<app>), and the spore tool of the
# OS (see the SDK's tools/pack-app.sh).
set -euo pipefail

here=$(cd "$(dirname "$0")" && pwd)
SDK=${MOSSCODE_SDK:-}
if [ -z "$SDK" ]; then
    for d in "$here/../sdk" "$here/../../sdk"; do
        if [ -x "$d/tools/pack-app.sh" ]; then
            SDK=$d
            break
        fi
    done
fi
if [ ! -x "$SDK/tools/pack-app.sh" ]; then
    echo "Mosscode SDK not found (clone mosscode-os/sdk next to this repository or set MOSSCODE_SDK)" >&2
    exit 1
fi
"$SDK/tools/pack-app.sh" "$here" "${1:-$here/build}"
