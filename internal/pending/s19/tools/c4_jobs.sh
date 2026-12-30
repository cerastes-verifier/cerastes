#!/usr/bin/env bash
# c4_jobs.sh <job name> <n>: how many of the batch's commands run at once from now on (running ones are not stopped).
set -euo pipefail
[[ "${1:-}" =~ ^[A-Za-z0-9._-]+$ && "${2:-}" =~ ^[0-9]+$ ]] || { sed -n 2p "$0" >&2; exit 2; }
# shellcheck disable=SC2029 # the job and the number are meant to expand here
ssh matt@clang4.cpp.al "docker exec s19-lane bash -c 'echo $2 > /work/cerastes/build/s19-jobs/$1/maxjobs && cat /work/cerastes/build/s19-jobs/$1/maxjobs'"
