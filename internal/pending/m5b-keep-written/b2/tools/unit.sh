#!/usr/bin/env bash
# unit.sh <name> <working dir> <log> <cmd...>: run <cmd> as the transient user unit cerastes-kwb2-<name> in the slice cerastes-kwb2.slice
# (MemoryMax MEM_ONE, default 20G; no swap; OOMPolicy continue), the caller's environment copied.  The log ends with "UNIT-EXIT <rc>".
# Wait with: unit-wait.sh <log> [seconds].  Stop with: systemctl --user stop cerastes-kwb2-<name>
name=$1; wd=$2; log=$3; shift 3
systemctl --user set-property --runtime cerastes-kwb2.slice MemoryMax=24G MemorySwapMax=0 >/dev/null 2>&1
envs=()
for v in PATH HOME CERASTES_EDG_SRC CERASTES_BUILD_JOBS CERASTES_JOBS CERASTES_PROBE CERASTES_EVLOG CERASTES_PROBE_NOSILICON CERASTES_CLANG_MAJOR CERASTES_GCC_MAJOR CERASTES_EDG_GEN WANT; do
    [[ -z "${!v+x}" ]] || envs+=(--setenv="$v=${!v}")
done
: > "$log"
# shellcheck disable=SC2016
exec systemd-run --user -q --unit="cerastes-kwb2-$name" --collect --slice=cerastes-kwb2.slice -p MemoryMax="${MEM_ONE:-20G}" -p MemorySwapMax=0 -p OOMPolicy=continue \
    -p WorkingDirectory="$wd" -p Nice=5 "${envs[@]}" -- bash -c 'log=$1; shift; "$@" >> "$log" 2>&1; echo "UNIT-EXIT $?" >> "$log"' _ "$log" "$@"
