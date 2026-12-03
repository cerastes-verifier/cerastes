. build/env.sh
run() { local n="$1"; shift; "$@" > "build/e2s2-x21/pre8-$n.log" 2>&1; echo "== $n rc=$?"; tail -3 "build/e2s2-x21/pre8-$n.log"; }
run edgconfig scripts/check_edg_config.sh
run edgoptions scripts/check_edg_options.sh
run vlibcheaders scripts/check_vlibc_headers.sh
vlibc_dir="$(python3 scripts/vlibc_tree.py resolve)"
run vlibccontracts python3 scripts/vlibc_contracts.py check --include-dir "${vlibc_dir#* }/include/vlibc" --list tests/vlibc/trusted_contracts.txt
git status --short | head -3; git rev-parse --short HEAD
