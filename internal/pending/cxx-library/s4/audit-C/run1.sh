#!/bin/bash
# run1.sh <tag>: one case = an environment, a compiler, a program; cerastes (c1) with the prover, then the compiler's own build at -O0 and -O2
W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library; S=$W/build/cxx-library/s4; A=$S/audit-C
export PATH=$A/bin:$PATH
tag=$1; cc=; prog=ok; opts=; envs=()
case $tag in
  plain-g16) cc=g++-16;; plain-g15) cc=g++;; plain-c21) cc=clang++-21;;
  plain-c21-libcxx) cc=clang++-21; opts=--stdlib=libc++; bopts=-stdlib=libc++;;
  abi0) cc=gxx-abi0;; debug) cc=gxx-debug; prog=dbg;; assert) cc=gxx-assert; prog=dbg;;
  cfg-debug) cc=clang-cfg-debug; prog=dbg;; cfg-include) cc=clang-cfg-include; prog=dbg;;
  ccc) cc=clang++-21; prog=dbg; envs=("CCC_OVERRIDE_OPTIONS=+-D_GLIBCXX_DEBUG");;
  gccpfx) cc=g++-16; prog=dbg; envs=("GCC_EXEC_PREFIX=$A/gccpfx/");;
  fw-g16) cc=g++-16; prog=dbg; envs=("CPLUS_INCLUDE_PATH=$A/fw (framework directory)");;
  fw-c21) cc=clang++-21; prog=dbg; envs=("CPLUS_INCLUDE_PATH=$A/fw (framework directory)");;
  cfg-fw) cc=clang-cfg-fw;; uchar-g) cc=gxx-uchar; prog=uchar;; uchar-c) cc=clang-uchar; prog=uchar;;
  cfg-libcxx) cc=clang-cfg-libcxx;; cfg-15) cc=clang-cfg-15;; cfg-nostd15) cc=clang-cfg-nostd15;;
  comppath) cc=g++-16; envs=("COMPILER_PATH=/usr/libexec/gcc/x86_64-linux-gnu/15");;
  m32-g) cc=gxx-m32;; m32-c) cc=clang-m32;; cfg-nostd) cc=clang-cfg-nostd;; cfg-stdlibisys) cc=clang-cfg-stdlibisys;;
  *) echo "no case $tag"; exit 9;;
esac
o=$A/out/$tag
{ env "${envs[@]}" $S/tools/memrun $S/frozen/c1/cerastes verify --compiler=$cc $opts $A/p/$prog.cpp; echo "cerastes rc=$?"; } > $o.txt 2>&1
for O in -O0 -O2; do
  if env "${envs[@]}" $cc -std=c++20 $O $bopts -I$W/include $A/p/$prog.cpp -o $o$O.bin 2> $o$O.cc.txt; then $o$O.bin; echo "build $cc $O: exit $?" >> $o.txt; else echo "build $cc $O: does not compile ($(grep -m1 error $o$O.cc.txt | cut -c1-160))" >> $o.txt; fi
done
echo "== $tag ($cc, $prog.cpp)"; sed "s|$A/||g" $o.txt | cut -c1-420
