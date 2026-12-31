#!/usr/bin/env bash
# static.sh <tree> [jobs]: the static stages of check.sh, the oracle, the contracts and the docs, in the given worktree; the stages that do
# not depend on each other side by side (4 at a time), `dochtml` behind `docs`. static-serial.sh is the same one after another: a stage
# that is red here is run again alone before it is believed. The last line counts the stages: 15, or something did not run.
D=$1; J=${2:-4}; . "$D/build/env.sh"; cd "$D" || exit 1
rm -f "$D"/build/static-*.log "$D"/build/static-*.rc
v=$(python3 scripts/vlibc_tree.py resolve); export D V=${v#* }
one() { local n=${1%%|*} c=${1#*|}; bash -c "$c" > "$D/build/static-$n.log" 2>&1; local rc=$?; echo $rc > "$D/build/static-$n.rc"
  echo "$n rc=$rc $(tail -1 "$D/build/static-$n.log" | cut -c1-220)"; }
export -f one
for s in scripts/*.sh; do bash -n "$s" || echo "bash -n $s"; done
printf '%s\0' \
  'docs|scripts/build_docs.sh && python3 scripts/check_doc_examples.py --html build/doc' \
  'contracts|python3 scripts/run_contracts.py' \
  'oracle|python3 scripts/walker_oracle.py' \
  'mutate|python3 scripts/mutate.py --validate' \
  'vlibch|scripts/check_vlibc_headers.sh' \
  'headers|python3 scripts/run_tests.py --check-headers' \
  'shellcheck|shellcheck scripts/*.sh' \
  'format|scripts/format.sh --check' \
  'pycompile|python3 -m py_compile scripts/*.py' \
  'paths|python3 scripts/check_paths.py' \
  'docex|python3 scripts/check_doc_examples.py' \
  'trusted|python3 scripts/vlibc_contracts.py check --include-dir "$V/include/vlibc" --list tests/vlibc/trusted_contracts.txt' \
  'parts|python3 scripts/check_parts.py verify' \
  'edgconf|scripts/check_edg_config.sh' \
  'edgopt|scripts/check_edg_options.sh' | xargs -0 -P "$J" -I{} bash -c 'one "$1"' _ {}
echo "static-done: $(ls "$D"/build/static-*.rc | wc -l) of 15 stages (docs and dochtml in one), red: $(grep -Lx 0 "$D"/build/static-*.rc | xargs -r -n1 basename | tr '\n' ' ')"
