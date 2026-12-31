#!/usr/bin/env bash
# smoke.sh <checkout> <log directory> [command prefix for the verifier runs...]: the smoke of one lane: the commands of
# check.sh's stage `edg configuration` (it holds the stages new since the last check; no Silicon run), then five quick
# tests (-j 2).  Writes <log directory>/smoke.log and smoke.exit (status, end time).
set -u
L=$2
cd "$1" || exit 1
shift 2
S=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$L"
rm -f "$L/smoke.exit"
T=(tests/scalar/abs_value.c tests/scalar/negative/abs_value_over.c tests/memory/add_through_pointer.c
    tests/vlibc/array_shim.cpp tests/annotations/build_check_libstdcxx15.cpp)
{
    echo "==== smoke at $(git rev-parse --short=10 HEAD)"
    for c in "python3 scripts/edg_tree.py check" "python3 scripts/vlibc_tree.py check" scripts/check_edg_config.sh scripts/check_edg_options.sh \
        scripts/check_vlibc_headers.sh "python3 scripts/shim_fingerprint.py --all" "python3 scripts/stdlib_macros.py" \
        "python3 scripts/stdlib_values.py"; do
        echo "==== $c"
        # shellcheck disable=SC2086
        PYTHONUNBUFFERED=1 nice -n 10 $c 2>&1 || { echo "smoke.sh: FAILED: $c"; exit 1; }
    done
    echo "==== five tests"
    PYTHONUNBUFFERED=1 "$@" timeout 1200 python3 scripts/run_tests.py -j 2 "${T[@]}" 2>&1 || { echo "smoke.sh: FAILED: tests"; exit 1; }
    echo "smoke.sh: green"
} | python3 -u "$S/stamp.py" > "$L/smoke.log"
status=${PIPESTATUS[0]}
{ echo "$status"; date -u +%FT%TZ; } > "$L/smoke.exit"
