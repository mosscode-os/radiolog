#!/usr/bin/env bash
# Builds the app and packs it as <id>-<version>.spore.
#   ./build.sh [OUTDIR]      (default: build/)
# Needs the Mosscode SDK: MOSSCODE_SDK, else ../sdk next to this repository,
# and the spore tool of the OS (see the SDK's tools/pack-app.sh).
set -euo pipefail

here=$(cd "$(dirname "$0")" && pwd)
SDK=${MOSSCODE_SDK:-$here/../sdk}
if [ ! -x "$SDK/tools/pack-app.sh" ]; then
    echo "Mosscode SDK not found at $SDK (clone mosscode-os/sdk next to this repository or set MOSSCODE_SDK)" >&2
    exit 1
fi
"$SDK/tools/pack-app.sh" "$here" "${1:-$here/build}"
