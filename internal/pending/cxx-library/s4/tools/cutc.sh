#!/usr/bin/env bash
# cutc.sh: Commit C's candidate from the files of W as they are now, the self-test's comparison with <cerastes.h> taken out (it lands
# with Part B).  Prints the commit; refs/tmp/cxxlib-s4-cc names it.
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library; S=$W/build/cxx-library/s4
export GIT_INDEX_FILE=$S/idx-cut-cc; [ ! -e "$GIT_INDEX_FILE" ]; trap 'rm -f "$S/idx-cut-cc"' EXIT
g() { git -C "$W" "$@"; }
g read-tree HEAD
g add -A -- src/driver scripts/run_selftests.py scripts/run_tests.py scripts/test_run_tests.py scripts/test_compiler_option.py scripts/testdata/compiler_fixture \
  tests/README.md 'tests/scalar/compiler_*' 'tests/scalar/negative/compiler_*' doc/modules/ROOT/pages/verifying.adoc \
  internal/decisions/0083-the-cxx-library-that-the-build-links.md internal/questions.md
python3 - "$W" "$S" <<'PY'
import sys
W,S=sys.argv[1:]; t=open(W+'/src/driver/selftest.cpp').read()
a=t.index("    // The list of switches is <cerastes.h>'s (item 6)"); b=t.index("    // What needs no run.\n",a)
open(S+'/orch/selftest-c.cpp','w').write(t[:a].rstrip('\n')+'\n\n'+t[b:])
PY
g update-index --cacheinfo 100644,"$(g hash-object -w "$S/orch/selftest-c.cpp")",src/driver/selftest.cpp
c=$(g commit-tree "$(g write-tree)" -p HEAD -F "$S/orch/msg-c.txt")
g update-ref refs/tmp/cxxlib-s4-cc "$c"; echo "$c"
