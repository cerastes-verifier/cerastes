#!/usr/bin/env bash
# usage: rcpfe.sh <build label> <mode> <file> [options]   one local file through the STOCK front end of that build on the
# old computer (TOOL=cpfe by default, TOOL=cpfe-cp for the C++-generating back end); stdout+stderr as the tool gives them.
set -euo pipefail
label=$1; mode=$2; file=$3; shift 3
exec "$(dirname "$(readlink -f "$0")")/rsend.sh" "$label" "${TOOL:-cpfe}" "$mode" "$file" "$@"
