#!/usr/bin/env bash
# ctr633.sh <name> <bindir> [extra driver options] : inside a container, run the 633 probes with <bindir>/cerastes; prints one line per probe and mode
E=${E:-$(cd "$(dirname "$0")" && pwd)}  # the probes (session 5 ran them from build/m4.6/s5/edg-backend-fix)
exec $E/ctr.sh "$1" -c '
E='$E'; bin='"$2"'
. '"$E"'/p633/setup.sh
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
. build/env.sh
export TMPDIR=/tmp
for n in f_order a_exc a_str a_ok a_ok_quoted a_marker b_stdlib c_sys_ok c_sys_exc e_dir e_pragma; do
  for s in c23 c++20; do
    f=$E/p633/$n.c; [ "$s" = c23 ] || { cp $f /tmp/$n.cpp; f=/tmp/$n.cpp; }
    out=$($bin/cerastes verify $f --std=$s --cerastes_verify_selftest=silicon_timeout '"$3"' 2>&1); rc=$?
    printf "%s %s exit=%s: %s\n" $n $s $rc "$(printf "%s\n" "$out" | python3 $E/digest.py)"
  done
done
'
