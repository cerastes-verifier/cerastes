# test-mutator (fourth instance), report 10: Audit X6's tests for C3. Written and checked; H's build NOT RUN
30 files added under tests/scalar/ (config_differ_ordinary_*, config_differ_opt_*, config_differ_paste_deferred_*), in
S/test-mutator4/c3-files.txt (now 66); these 30: S/test-mutator4/x6-files.txt. --check-headers 16071/16071.
With frozen/c2b (-j 2): 96 passed (every verified test and `_wrong` twin, native-ok included), 8 failed = the four must-fail programs
VERIFY there, as pre-registered. Hook (no prover) on frozen/x7 and frozen/h1, same answers: all verified programs but x_limits are
refused (nls_guard and ctype_wrapper in c23 only), all four must-fail programs accepted. h1 looks like H's base, not his fix.
Must fail, natives: opt_formed_by_alias (b1) and opt_pasted_name (b3): 1 at -O0, 2 at -O2 (gcc-16, clang-21, g++-16, clang++-21).
paste_deferred_comma (a1): 0 gcc/g++, 1 clang/clang++. paste_deferred_define (a5b): gcc 2, clang 1; c23 only (g++ does not build it).
## When H hands in (S/frozen/<his>)
python3 S/test-mutator4/frozenrun.py <driver> -j 2 --vpr-dir S/test-mutator4/vpr $(cat S/test-mutator4/c3-files.txt)
then the same with --stdlib=libc++ ; quick look without prover: bash S/test-mutator4/ord/hook.sh <driver> <files>.
(both through S/runner.lock and MEM_ONE=16G S/tools/memrun)
A must-fail H leaves open: take its file out of W and out of c3-files.txt, and state it.
