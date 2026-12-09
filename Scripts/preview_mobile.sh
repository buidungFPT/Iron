#!/usr/bin/env bash
set -euo pipefail
project_root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
# Desktop ES3.1 preview; actual device profiling is still required.
exec "$project_root/Scripts/play.sh" -vulkan -FeatureLevelES31 "$@"
