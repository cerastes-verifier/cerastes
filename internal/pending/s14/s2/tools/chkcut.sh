#!/usr/bin/env bash
# chkcut.sh <checkout>: the static stages that a cut needs, run in the cut's own checkout
D=$1; cd "$D" || exit 1; r=0
run() { "$@" > /tmp/s14-chkcut.log 2>&1; local rc=$?; printf '%s rc=%s | %s\n' "$*" "$rc" "$(tail -1 /tmp/s14-chkcut.log | cut -c1-160)"; [ $rc = 0 ] || { r=1; tail -6 /tmp/s14-chkcut.log; }; }
run scripts/format.sh --check; run python3 -m py_compile scripts/*.py; run python3 scripts/check_paths.py; run python3 scripts/run_tests.py --check-headers; run python3 scripts/check_doc_examples.py
run python3 scripts/mutate.py --validate; run python3 scripts/check_parts.py verify; run scripts/build_docs.sh; run python3 scripts/check_doc_examples.py --html build/doc
rm -f /tmp/s14-chkcut.log; echo "cut checks: $([ $r = 0 ] && echo green || echo RED)"; exit $r
