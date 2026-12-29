#!/usr/bin/env bash
# usage: tools/values.sh <values work dir> <tree root>...: the value probe (948 rows per library) on each tree's front end
# and driver, against clang-21 and g++ 15/16.  <dir> holds gen.py, asserts.py, compare.py, values-planning.cpp and takes
# the outputs; one sub-directory per tree (its basename) holds that tree's logs and compare.txt.
set -u
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
V="$(cd "$1" && pwd)"; shift
mkdir -p "$V/work"
python3 "$V/gen.py"
g15=--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/15
run() {
  local n="$1"; shift
  if nice -n 19 "$@" -std=c++20 -o "$V/work/$n.bin" "$V/values.cpp" -latomic > "$V/nat-build.$n.log" 2>&1; then
    env -C "$V/work" "$V/work/$n.bin" > "$V/values.$n.out"; echo "$n rc $? rows $(wc -l < "$V/values.$n.out")"
  else
    echo "$n BUILD FAILED (nat-build.$n.log)"
  fi
}
run clang-libcxx clang++-21 -stdlib=libc++ &
run clang-s16 clang++-21 &
run clang-s15 clang++-21 "$g15" &
run gxx-16 g++-16 &
run gxx-15 g++-15 &
wait
cmp "$V/values.clang-s16.out" "$V/values.gxx-16.out" && echo "clang = g++ over 16"
cmp "$V/values.clang-s15.out" "$V/values.gxx-15.out" && echo "clang = g++ over 15"
python3 "$V/asserts.py" "$V/values.cpp" "$V/values.clang-libcxx.out" "$V/asserts.libcxx.cpp"
python3 "$V/asserts.py" "$V/values.cpp" "$V/values.gxx-16.out" "$V/asserts.s16.cpp"
python3 "$V/asserts.py" "$V/values.cpp" "$V/values.gxx-15.out" "$V/asserts.s15.cpp"
nice -n 19 clang++-21 -stdlib=libc++ -std=c++20 -fsyntax-only -ferror-limit=0 "$V/asserts.libcxx.cpp" > "$V/clang.libcxx.log" 2>&1 &
nice -n 19 clang++-21 -std=c++20 -fsyntax-only -ferror-limit=0 "$V/asserts.s16.cpp" > "$V/clang.s16.log" 2>&1 &
nice -n 19 clang++-21 "$g15" -std=c++20 -fsyntax-only -ferror-limit=0 "$V/asserts.s15.cpp" > "$V/clang.s15.log" 2>&1 &
nice -n 19 g++-16 -std=c++20 -fsyntax-only -fmax-errors=0 "$V/asserts.s16.cpp" > "$V/gxx.s16.log" 2>&1 &
nice -n 19 g++-15 -std=c++20 -fsyntax-only -fmax-errors=0 "$V/asserts.s15.cpp" > "$V/gxx.s15.log" 2>&1 &
wait
for T in "$@"; do
  T="$(cd "$T" && pwd)"; o="$V/${T##*/}"; mkdir -p "$o/work"
  cp "$V/compare.py" "$V"/asserts.*.cpp "$V"/clang.*.log "$V"/gxx.*.log "$o/"
  for spec in libcxx:libc++:base-v1 s16:libstdc++:x-s16 s15:libstdc++-15:x-s15; do
    IFS=: read -r lib value name <<<"$spec"
    env -C "$o/work" "$HERE/fe.sh" "$T" "$value" "$o/asserts.$lib.cpp" > "$o/fe.$lib.log" 2>&1 &
    ( . "$T/build/env.sh"; env -C "$o/work" nice -n 19 "$CERASTES_VERIFY" verify "$o/asserts.$lib.cpp" "--stdlib=$value" \
        --cerastes_verify_selftest=silicon_timeout > "$o/verify.$name.log" 2>&1; echo "$lib verify rc $?" > "$o/verify.$name.rc" ) &
  done
  wait
  cat "$o"/verify.*.rc
  echo "== ${T##*/}"
  python3 "$o/compare.py" | tee "$o/compare.txt"
done
