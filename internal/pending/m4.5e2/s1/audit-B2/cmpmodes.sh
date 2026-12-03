#!/bin/sh
# audit B2: compare the reported rows (file:line: error: category) of each probe run in both modes
cd /work/cerastes/build/audit-B2/out || exit 2
for cpp in *.c.c++20.txt; do
  f=${cpp%.c++20.txt}
  [ -f "$f.c23.txt" ] || continue
  a=$(grep -o "^[^ ]*: error: [a-z-]*" "$f.c23.txt" | sort | tr '\n' ' ')
  b=$(grep -o "^[^ ]*: error: [a-z-]*" "$cpp" | sort | tr '\n' ' ')
  va=$(grep -c ": verified" "$f.c23.txt"); vb=$(grep -c ": verified" "$cpp")
  if [ "$a" = "$b" ] && [ "$va" = "$vb" ]; then echo "SAME $f: ${a:-verified}"; else echo "DIFF $f: c23[$a v=$va] c++20[$b v=$vb]"; fi
done
