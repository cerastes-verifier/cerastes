#!/usr/bin/env bash
# lane_push.sh <name>: copy the frozen build of S/<name>-wt (made by mkwt.sh <name>-wt <rev> <name>) to the lane, for F=<name> lane_verify.sh
# and lane_tests.sh.  The binaries, include/ and the test fixtures they have compiled in go to the paths its env.sh names.
. "$(dirname "$0")/lane_common.sh"
set -euo pipefail
N=${1:?frozen name}
E=$S/$N-wt/build/env.sh
[ -f "$S/frozen/$N/README" ] && [ -f "$E" ] || { echo "lane_push: S/frozen/$N is not ready (or no S/$N-wt/build/env.sh)" >&2; exit 2; }
val() { sed -n "s/^export $1=\"\(.*\)\"\$/\1/p" "$E"; }
root=$(val CERASTES_ROOT)
mirror "$(val CERASTES_VERIFY)"
mirror "$(val CERASTES_FE)"
mirror "$(val CERASTES_INCLUDE_DIR)" --delete
mirror "$root/scripts/testdata" --delete
# the env.sh under the name the lane scripts use (S/<name>-wt may be a link to another directory)
lssh "mkdir -p $LANE/w${S#"$W"}/$N-wt/build"
lsync -L "$E" "$BOX:$LANE/w${S#"$W"}/$N-wt/build/env.sh"
