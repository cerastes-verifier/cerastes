#!/usr/bin/env bash
# docs-in.sh <checkout under s1>: the page stages in a side checkout: the examples, the build, the HTML check
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13; D=$W/build/s13/s1/$1; cd "$D" || exit 1
[ -e doc/node_modules ] || ln -s "$W/doc/node_modules" doc/node_modules
r=0; for c in "python3 scripts/check_doc_examples.py" "scripts/build_docs.sh" "python3 scripts/check_doc_examples.py --html build/doc" "python3 scripts/check_paths.py" "python3 scripts/run_tests.py --check-headers" "scripts/format.sh --check" "python3 scripts/check_parts.py verify"; do
  $c > "$D/build/docs.log" 2>&1; rc=$?; printf '%s rc=%s | %s\n' "$c" "$rc" "$(tail -n 1 "$D/build/docs.log" | cut -c1-150)"; [ $rc = 0 ] || { r=1; tail -n 8 "$D/build/docs.log" | cut -c1-300; }; done; exit $r
