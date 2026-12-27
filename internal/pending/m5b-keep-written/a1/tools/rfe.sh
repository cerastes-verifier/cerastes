#!/usr/bin/env bash
# usage: rfe.sh <build label> <mode> <file> [options]   one local file through our cerastes-fe of that build on the old
# computer: IL display to stdout (DISPLAY_OPT=--cerastes_walk for the walker's listing).  Labels: S/tools/BUILDS.md.
set -euo pipefail
label=$1; mode=$2; file=$3; shift 3
exec "$(dirname "$(readlink -f "$0")")/rsend.sh" "$label" fe "$mode" "$file" "${DISPLAY_OPT:---il_display}" "$@"
