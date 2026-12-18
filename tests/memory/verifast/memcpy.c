// expect: verified
// expect: native-ok
// mode: c23, c++20
// Expectation (records 0075 items 2 and 12, 0061 and 0042; question 585): verifies in both modes (VeriFast's tutorial_solutions/memcpy.c whole: `vf_memcpy` and `vf_memcpy1` over `cerastes_owns_range`/`cerastes_reads_range` with `cerastes_forall(vf_same, dest, src, count)` as the content claim (record 0061 and `tests/memory/forall_copy_loop.c`), and `test()` with `char buffer1[7] = "Hello!"` (record 0075 item 2) checking `buffer2[5] == '!'`). Probed on the frozen cfe85aa1 build before this header was written (`frozen/base`, one run per mode): verified, 11.2 s (c23) and 14.4 s (c++20), and on `frozen/c2` 34.5 s and 32.3 s (machine load average 25 to 39 on 16 cores); the twins are negative/memcpy_*.c and negative/memcpy1_body_wrong_value.c
// Port of VeriFast's tutorial_solutions/memcpy.c (~/Documents/verifast at 0fb63506, 43 lines, the last without a newline: `wc -l` says 42) to cerastes (record 0075 Part P, M4.6). VeriFast, from its source and its testsuite (not a run here): the tutorial's solution; `testsuite.mysh` line 475 verifies it with `verifast_both -c memcpy.c` (no `-disable_overflow_check`: `count - i` and `i++` are checked there); `memcpy` and `memcpy1` have the same body, the second states its ranges with the array slice syntax `dest[0..count] |-> _`, and `test()` checks the copy of a literal-initialized array by `assert`
// Adaptation: (1) `memcpy` and `memcpy1` are `vf_memcpy` and `vf_memcpy1` (question 585: vlibc declares `memcpy` with a contract, and a definition outside a library file is `annotation_reserved_library`). `test()` is `test(void)`. (2) `char *src` is `const char *src` (it is only read). (3) `requires chars_(dest, count, _) &*& [?f]chars(src, count, ?cs)` is `0 <= count && cerastes_owns_range(dest, count) && cerastes_reads_range(src, count)` with `dest` marked `CERASTES_MUST_INIT` (record 0042: the range may be uninitialized and the call initializes it; `chars_(.., _)`), and the `ensures` `chars(dest, count, cs) &*& [f]chars(src, count, cs)` is the two atoms given back and `cerastes_forall(vf_same, dest, src, count)`: every `dest[k]` equals `src[k]` (VeriFast's sequence `cs` shared by both chunks), `vf_same` being a `CERASTES_PURE` helper in the shape of `tests/memory/forall_copy_loop.c` and vlibc's `__vlibc_byte_same`; `src` keeps its value rows because only a read share of it is held (the fraction `[f]`). The `0 <= count` is the bound an `int count` can lack; cerastes's range atoms already imply it (the probe of a copy of this file without the clause verified, in both modes, on `frozen/c2`), so the clause is redundant here, no twin can fail on it, and it stays as the Part P briefing asks. The range atoms need a non-null pointer into a live block even for an empty range, where VeriFast's `chars_(p, 0, _)` and `chars(p, 0, nil)` say nothing of `p`: `memcpy(0, 0, 0)` verifies against the original and `vf_memcpy((char *)0, (const char *)0, 0)` is a `permission` error here (twin negative/memcpy_test_null_zero_count.c); one-past-the-end pointers at a zero count are accepted. The port is callable on fewer arguments than the original, never on more. (4) The loops' contracts (`requires chars_(dest + i, count - i, _) &*& [f]chars(src + i, count - i, ?cs0)`, `ensures chars(dest + old_i, ..., cs0) &*& ...`) are `CERASTES_INVARIANT(0 <= i && i <= count && cerastes_forall(vf_same, dest, src, i))`: the whole range stays in the function's atoms (the loop rules of record 0060) and what the suffix chunks say about `[i, count)` is the quantifier over `[0, i)` plus the break at `i == count`; the loops gain `CERASTES_DECREASES(count - i)`. `for (int i = 0; ; i++)` has its index declared before the annotations (an annotation is read before the loop's own declarations exist). The `//@ open chars_(dest + i, _, _)` and `//@ open chars(src + i, _, _)` lines are absent (no predicates to open). (5) `memcpy1`'s slice syntax `dest[0..count] |-> _` and `[?f]src[0..count] |-> ?cs` is the same atoms: `vf_memcpy1` has the text of `vf_memcpy`, as VeriFast's has (its comment "Identical but uses array slice syntax"). (6) `char buffer1[7] = "Hello!"` is the array initialized from a literal of record 0075 item 2 (seven bytes, the terminator in the seventh), `char buffer2[7];` is an uninitialized local array, `memcpy(buffer2, buffer1, 7)` passes both by array-to-pointer conversion and `assert(buffer2[5] == '!')` is `CERASTES_CHECK(buffer2[5] == '!')`. (7) `#include <cerastes.h>` has no counterpart; the `requires true;` and `ensures true;` clauses of `test` are absent
// Left out: nothing of the program (`memcpy`, `memcpy1` and `test` are all here; the original has no `main`); of its ghost text the `?f` and `?cs`, `?cs0` binders (the read share and the sequences are the atoms' and the quantifier's), the loops' `ensures` as clauses of their own (the break at `i == count` read against the invariant) and the `open` lines
// Line map (this file : VeriFast's):  16 : 1   17 : 2   18 : 3   19 : 4   20 : 5   21 : 6   23 : 5   24 : 11   25 : 12   26 : 13   27 : 14   28 : 15   29 : 16   31 : 18   32 : 19   33 : 20   34 : 21   35 : 22   36 : 23   38 : 22   39 : 28   40 : 29   41 : 30   42 : 31   43 : 32   44 : 33   46 : 35   47 : 38   48 : 39   49 : 40   50 : 41   51 : 42   52 : 43   (lines of this file with no VeriFast line: 9, 10, 11, 12, 13, 14, 15, 22, 30, 37, 45)
#include <cerastes.h>

CERASTES_PURE bool vf_same(int k, const char *a, const char *b, int n)
{
  return !(0 <= k && k < n) || a[k] == b[k];
}

void vf_memcpy(char *dest CERASTES_MUST_INIT, const char *src, int count)
    CERASTES_REQUIRES(0 <= count && cerastes_owns_range(dest, count) && cerastes_reads_range(src, count))
    CERASTES_ENSURES(cerastes_owns_range(dest, count) && cerastes_reads_range(src, count) && cerastes_forall(vf_same, dest, src, count))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= count && cerastes_forall(vf_same, dest, src, i))
  CERASTES_DECREASES(count - i)
  for (;; i++) {
    if (i == count) {
      break;
    }
    dest[i] = src[i];
  }
}

void vf_memcpy1(char *dest CERASTES_MUST_INIT, const char *src, int count)
    CERASTES_REQUIRES(0 <= count && cerastes_owns_range(dest, count) && cerastes_reads_range(src, count))
    CERASTES_ENSURES(cerastes_owns_range(dest, count) && cerastes_reads_range(src, count) && cerastes_forall(vf_same, dest, src, count))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= count && cerastes_forall(vf_same, dest, src, i))
  CERASTES_DECREASES(count - i)
  for (;; i++) {
    if (i == count) {
      break;
    }
    dest[i] = src[i];
  }
}

void test(void)
{
  char buffer1[7] = "Hello!";
  char buffer2[7];
  vf_memcpy(buffer2, buffer1, 7);
  CERASTES_CHECK(buffer2[5] == '!');
}
