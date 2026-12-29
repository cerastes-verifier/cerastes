#!/usr/bin/env bash
# later-all.sh <binary dir> <suffix>: the four later-contract tables; results in later-<suffix>{p,b,d,z}/result.tsv
set -euo pipefail
D=$(cd "$(dirname "$0")" && pwd)
S=$D/..
. "$S/join-wt/build/env.sh"
MEM_ONE=16G "$S/tools/memrun" python3 -I "$D/later.py" "$1" "$D/later-$2p" 10
MEM_ONE=16G "$S/tools/memrun" python3 -I "$D/later_bound.py" "$1" "$D/later-$2b" 10
MEM_ONE=16G "$S/tools/memrun" python3 -I "$D/later_decltype.py" "$1" "$D/later-$2d" 10
MEM_ONE=16G "$S/tools/memrun" python3 -I "$D/later_sizeof.py" "$1" "$D/later-$2z" 10
MEM_ONE=16G "$S/tools/memrun" python3 -I "$D/later_right.py" "$1" "$D/later-$2r"
