#!/usr/bin/env bash
# lane_push.sh <name>: copy the frozen build S/frozen/<name> (made by mkwt.sh <name>-wt <rev> <name>) to the lane, for F=<name> lane_verify.sh.
. "$(dirname "$0")/lane_common.sh"
N=${1:?frozen name}
[ -f "$S/frozen/$N/README" ] && [ -d "$S/$N-wt/include" ] || { echo "lane_push: S/frozen/$N is not ready (or no S/$N-wt)" >&2; exit 2; }
R=$LANE/w/build/s21/s1
lssh "mkdir -p $R/frozen/$N $R/$N-wt/include $R/$N-wt/build $R/$N-wt/third_party && ln -sfn $W/third_party/vlibc $R/$N-wt/third_party/vlibc" || exit 2
rsync -a -z -e "ssh ${MUX[*]}" "$S/frozen/$N/" "$BOX:$R/frozen/$N/" || exit 2
rsync -a -z -e "ssh ${MUX[*]}" "$S/$N-wt/include/" "$BOX:$R/$N-wt/include/" || exit 2
rsync -a -z -e "ssh ${MUX[*]}" "$S/$N-wt/build/env.sh" "$BOX:$R/$N-wt/build/env.sh"
