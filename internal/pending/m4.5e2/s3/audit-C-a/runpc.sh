#!/usr/bin/env bash
# audit round C-a: run the session's pre-registered Part C tests (copies) and print each file's expect lines beside what the tool prints
out="$1"; shift
mkdir -p "$out"
one() {
  f="$1"; out="$2"; b="$(basename "$f")"
  modes="$(grep -m1 '^// mode:' "$f" | sed 's#^// mode: *##; s#,# #g')"
  [ -n "$modes" ] || modes="c23 c++20"
  for mode in $modes; do
    o="$out/$b.$mode.out"
    timeout 600 build/cerastes verify "$f" --std="$mode" --keep-vpr="$out/$b.$mode.vpr" >"$o" 2>&1
    echo "exit=$?" >>"$o"
  done
}
export -f one
printf '%s\n' "$@" | xargs -P "${CERASTES_JOBS:-4}" -I{} bash -c 'one "{}" "'"$out"'"'
for f in "$@"; do b="$(basename "$f")"; echo "##### $b"; grep '^// expect' "$f"; for o in "$out/$b".*.out; do echo "--- ${o##*/}: $(tail -1 "$o")"; grep -E "^build/|error #|[Ii]nternal" "$o" | sed "s#build/audit-C-a/partC/##g" | sed -E 's/^"([^"]*)", line ([0-9]+): error #([a-z_A-Z-]*):.*/REJ \3 @ L\2/; s/^([^:]*):([0-9]+): error: ([a-z-]*):.*/ERR \3 @ L\2/' | grep -v ": note:" | sort | uniq -c | head -30; done; done
