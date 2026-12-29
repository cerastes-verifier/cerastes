#!/usr/bin/env bash
# static.sh <tree>: the static stages of check.sh, the oracle, the contracts and the docs, in the given worktree
D=$1; . "$D/build/env.sh"; cd "$D" || exit 1
r() { local n=$1; shift; "$@" > "$D/build/static-$n.log" 2>&1; local rc=$?; echo "$n rc=$rc $(tail -1 "$D/build/static-$n.log" | cut -c1-220)"; }
for s in scripts/*.sh; do bash -n "$s" || echo "bash -n $s"; done
r shellcheck shellcheck scripts/*.sh
r format scripts/format.sh --check
r pycompile python3 -m py_compile scripts/*.py
r paths python3 scripts/check_paths.py
r headers python3 scripts/run_tests.py --check-headers
r docex python3 scripts/check_doc_examples.py
v=$(python3 scripts/vlibc_tree.py resolve)
r trusted python3 scripts/vlibc_contracts.py check --include-dir "${v#* }/include/vlibc" --list tests/vlibc/trusted_contracts.txt
r parts python3 scripts/check_parts.py verify
r edgconf scripts/check_edg_config.sh
r edgopt scripts/check_edg_options.sh
r vlibch scripts/check_vlibc_headers.sh
r oracle python3 scripts/walker_oracle.py
r mutate python3 scripts/mutate.py --validate
r contracts python3 scripts/run_contracts.py
r docs scripts/build_docs.sh
r dochtml python3 scripts/check_doc_examples.py --html build/doc
echo static-done
