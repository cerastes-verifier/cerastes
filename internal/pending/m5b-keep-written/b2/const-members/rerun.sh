#!/usr/bin/env bash
# rerun.sh <cerastes binary> <empty directory> [jobs]: when `const` members are accepted (M4.8 session 15, Part M), run once.
# rows.tar.xz holds 1,378 C programs `typedef __typeof__(E) Q;`, one for each operand E whose `const` the front end's type
# lacks (gen.py finds them, rows.py writes them; Audit T3 of 2026-12-28).  Record 0084 C7 must refuse each but the
# arrays of `const`.  In that session's build 1,122 were stopped by the `const` member rule before C7 was asked, and 20 were
# accepted (accepted-asm3.txt), all arrays of `const`: the front end keeps the element's `const` there, and the 8 forms that the
# audit ran with the prover fail as writes to a `const` object.  Prints the rows that this build accepts and that list does not hold: each is a finding.
# No prover runs: the hook ends where Silicon would start.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); bin=$1; dir=$2; jobs=${3:-8}
tar -C "$dir" -xJf "$here/rows.tar.xz"
one() {
    if timeout 180 "$1" verify "$2" --std=c23 --cerastes_verify_selftest=silicon_timeout 2>&1 | grep -q "Silicon did not finish"; then
        printf '%s\t%s\n' "$(basename "$2")" "$(tail -1 "$2")"
    fi
}
export -f one
find "$dir" -name 'q*.c' -print0 | xargs -0 -P "$jobs" -I{} bash -c 'one "$0" {}' "$bin" | sort > "$dir/accepted.txt"
echo "$(find "$dir" -name 'q*.c' | wc -l) rows, $(wc -l < "$dir/accepted.txt") accepted"
[ -f "$here/accepted-asm3.txt" ] && comm -13 "$here/accepted-asm3.txt" "$dir/accepted.txt"
