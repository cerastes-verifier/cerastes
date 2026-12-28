#!/usr/bin/env bash
# cut.sh <c2|c3> <parent>: writes the candidate commit's tree from W through a temporary index; prints the commit (refs/tmp/cxxlib-s1-<name>).
set -euo pipefail
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library; S=$W/build/cxx-library/s1; n=$1; P=$2
export GIT_INDEX_FILE=$S/idx-$n; rm -f "$GIT_INDEX_FILE"; git -C "$W" read-tree "$P"
if [ "$n" = c2 ]; then
  git -C "$W" add -- scripts/check.sh scripts/check_vlibc_headers.sh scripts/run_selftests.py scripts/shim_fingerprint.py scripts/test_shim_fingerprint.py scripts/test_check_parts.py scripts/test_vlibc_contracts.py scripts/vlibc_contracts.py tests/vlibc
  # verify_main.cpp: HEAD's with the one hunk of 2147
  git -C "$W" show "$P:src/driver/verify_main.cpp" > $S/orch/vm.cpp; patch -s -p3 $S/orch/vm.cpp < $S/edg-backend-A/c2-verify_main.diff
  b=$(git -C "$W" hash-object -w $S/orch/vm.cpp); git -C "$W" update-index --cacheinfo 100644,$b,src/driver/verify_main.cpp
  git -C "$W" add -- internal/decisions/0083-the-cxx-library-that-the-build-links.md internal/decisions/0046-vlibc-in-cerastes.md internal/decisions/0001-toolchain-pins.md internal/questions.md
  b=$(git -C "$W" hash-object -w $S/orch/verifying.c2.adoc); git -C "$W" update-index --cacheinfo 100644,$b,doc/modules/ROOT/pages/verifying.adoc
  git -C "$W" update-index --cacheinfo 160000,$VPIN,third_party/vlibc
else
  git -C "$W" add -- src scripts tests doc internal/decisions internal/encoding.md internal/questions.md internal/notes internal/pending/cxx-library
fi
t=$(git -C "$W" write-tree); unset GIT_INDEX_FILE; c=$(echo "candidate $n (not to be landed)" | git -C "$W" commit-tree "$t" -p "$P"); git -C "$W" update-ref refs/tmp/cxxlib-s1-$n "$c"; echo "$c"
