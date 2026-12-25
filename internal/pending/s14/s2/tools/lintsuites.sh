#!/usr/bin/env bash
# lintsuites.sh <checkout> <out dir> <jobs> <suite>...: each unittest class of the suites in its own process; prints the count of tests, failed classes
D=$1; O=$2; J=$3; shift 3; mkdir -p "$O"; rm -f "$O"/*; cd "$D" || exit 1
# shellcheck disable=SC1091
. build/env.sh; export CERASTES_JOBS=1
for s in "$@"; do python3 - "$s" <<'PY'
import sys, importlib.util, unittest
sys.path.insert(0, "scripts"); n = sys.argv[1]
m = importlib.import_module(n)
for k, v in sorted(vars(m).items()):
    if isinstance(v, type) and issubclass(v, unittest.TestCase) and v.__module__ == n and unittest.defaultTestLoader.getTestCaseNames(v): print(n, k)
PY
done > "$O/classes.txt"
xargs -P "$J" -L1 sh -c 'nice -n 5 python3 "scripts/$1.py" "$2" > "$0/$1.$2.log" 2>&1; echo "$1.$2 rc=$?" >> "$0/rc.txt"' "$O" < "$O/classes.txt"
echo "classes $(wc -l < "$O/classes.txt"), done $(wc -l < "$O/rc.txt"), failed: $(grep -vc 'rc=0' "$O/rc.txt")"; grep -v 'rc=0' "$O/rc.txt"
echo "tests run: $(grep -hoE '^Ran [0-9]+ test' "$O"/*.log | awk '{s+=$2} END {print s}')"
