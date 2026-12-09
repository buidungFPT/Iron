#!/usr/bin/env bash
set -euo pipefail
project_root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
engine_root="${UE_ROOT:-/home/hiepcao/Applications/Unreal_Engine_5.4.4}"
"$engine_root/Engine/Build/BatchFiles/Linux/Build.sh" IronDawnEditor Linux Development "$project_root/IronDawn.uproject" -NoHotReload
