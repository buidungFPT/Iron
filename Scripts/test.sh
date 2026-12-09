#!/usr/bin/env bash
set -euo pipefail
project_root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
engine_root="${UE_ROOT:-/home/hiepcao/Applications/Unreal_Engine_5.4.4}"
c++ -std=c++17 "$project_root/Tests/match_rules.cpp" -o /tmp/irondawn-match-tests
/tmp/irondawn-match-tests
exec "$engine_root/Engine/Binaries/Linux/UnrealEditor-Cmd" "$project_root/IronDawn.uproject" -unattended -NullRHI -nosound -nop4 -useeventloop=false -ddc=IronDawnLocalDDC -NoZenAutoLaunch '-ExecCmds=Automation RunTests IronDawn,Automation Quit' "-ReportExportPath=$project_root/Saved/TestReports" "$@"
