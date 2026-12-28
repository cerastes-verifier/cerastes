#!/usr/bin/env bash
# static-stages.sh: every command of check.sh's stages that need no Silicon and no self-test (trees, lint, edg configuration, walker oracle, docs), in W, each with its status
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written; cd "$W" || exit 1; r=0
run() { local t0=$SECONDS; "$@" > "$W/build/m5b-keep-written/b2/static.log" 2>&1; local rc=$?; printf '%s rc=%s %ss | %s\n' "$*" "$rc" "$((SECONDS - t0))" "$(tail -1 "$W/build/m5b-keep-written/b2/static.log" | cut -c1-150)"; [ $rc = 0 ] || { r=1; tail -5 "$W/build/m5b-keep-written/b2/static.log"; }; }
run python3 scripts/edg_tree.py check; run python3 scripts/vlibc_tree.py check
for s in scripts/*.sh; do bash -n "$s" || r=1; done; run shellcheck scripts/*.sh
run scripts/format.sh --check; run python3 -m py_compile scripts/*.py; run python3 scripts/check_paths.py; run python3 scripts/run_tests.py --check-headers; run python3 scripts/check_doc_examples.py
v="$(python3 scripts/vlibc_tree.py resolve)"; run python3 scripts/vlibc_contracts.py check --include-dir "${v#* }/include/vlibc" --list tests/vlibc/trusted_contracts.txt
run python3 scripts/mutate.py --validate; run python3 scripts/check_parts.py verify; run scripts/check_edg_config.sh; run scripts/check_edg_options.sh; run scripts/check_vlibc_headers.sh; run python3 scripts/walker_oracle.py
run scripts/build_docs.sh; run python3 scripts/check_doc_examples.py --html build/doc
echo "static stages: $([ $r = 0 ] && echo green || echo RED)"; exit $r
