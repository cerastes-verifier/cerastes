#!/usr/bin/env bash
# hook.sh <bin> <mode> <file>: the emitted Viper without Silicon
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13; S=$W/build/s13/s1; . $W/build/env.sh
o=$S/audit-r2/out/hook.$(basename $3).$2.$1; mkdir -p $S/audit-r2/vpr
timeout 120 $S/frozen/$1/cerastes verify $3 --std=$2 --keep-vpr=$S/audit-r2/vpr/$(basename $3).$2.$1.vpr --cerastes_verify_selftest=silicon_timeout > $o 2>&1; echo "$(basename $3) $2 $1 rc=$? $(grep -vE '^\s*$' $o | grep -E 'error|rejected|unsupported' | head -2 | cut -c1-230 | tr '\n' '|')"
