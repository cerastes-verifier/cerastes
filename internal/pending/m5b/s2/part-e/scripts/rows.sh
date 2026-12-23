#!/usr/bin/env bash
# usage (from a systemd --user unit whose working directory is the lane): rows.sh <name>=<rows> ...
set -u
D=$(dirname "${BASH_SOURCE[0]}")
for r in "$@"; do
    NOLIST=1 bash "$D/step-probe.sh" "${r%%=*}" "${r#*=}"
done
