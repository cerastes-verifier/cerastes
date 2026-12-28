#!/usr/bin/env bash
# rej.sh <frozen name> <out name> [jobs]: the raw texts of every rejection run of the base checkout (S/base-wt) with a frozen binary, into S/<out name>/rej-out
S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3
cd "$S/base-wt" || exit 1
mkdir -p "$S/$2"
export CERASTES_JOBS=1
# the front-end runs need a wrapper beside the frozen binary; it takes <cerastes.h> from W/include, which the binary was built against (the texts would
# differ with another: the header then counts as redefined)
F=$S/frozen/$1
sed -e "s#^ROOT=.*#ROOT=\"$S/base-wt\"#" -e "s#^exec \"\$CERASTES_FE\"#exec \"$F/cerastes-fe\"#" \
    -e "s#^sys_includes+=(\"--sys_include=\$CERASTES_INCLUDE_DIR\")#sys_includes+=(\"--sys_include=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/include\")#" \
    "$S/base-wt/scripts/cerastes-fe.sh" > "$F/cerastes-fe.sh"
chmod +x "$F/cerastes-fe.sh"
MEM_ONE=16G "$S/tools/memrun" nice -n 5 python3 "$S/tools/rejtexts.py" "$S/$2/rej-out" "$S/frozen/$1" -j "${3:-2}"
