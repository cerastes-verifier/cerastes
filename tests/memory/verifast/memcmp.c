// expect: verified
// expect: native-ok
// mode: c23, c++20
// Expectation (record 0075 item 14 and 0061's negated quantifier, question 597; question 585): verifies in both modes (VeriFast's tutorial_solutions/memcmp.c as `vf_memcmp` over two read ranges with `(r == 0) == vf_equal(p1, p2, 0, count)`: a user port of vlibc's `__vlibc_bytes_equal` with its two `ensures`, `tests/memory/forall_not_memcmp_like.c`). Probed on the frozen cfe85aa1 build before this header was written (`frozen/base`, one run per mode): verified, 29.1 s (c23) and 28.5 s (c++20); the twins are negative/memcmp_*.c and, in tests/long/memory/negative/, memcmp_invariant_no_result.c
// Port of VeriFast's tutorial_solutions/memcmp.c (~/Documents/verifast at 0fb63506, 23 lines, the last without a newline: `wc -l` says 22) to cerastes (record 0075 Part P, M4.6). VeriFast, from its source and its testsuite (not a run here): the tutorial's solution; `testsuite.mysh` line 476 verifies it with `verifast_both -c memcmp.c` (no `-disable_overflow_check`); the contract compares the two sequences `cs1 == cs2` read from the slices, the loop carries `result == 0` and the comparison of the suffix sequences `xs1 == xs2`, and the result is `-1` or `1` at the first byte that differs (compared as `char`, which VeriFast makes signed), and `0` otherwise; the original has no caller
// Adaptation: (1) `memcmp` is `vf_memcmp` (question 585: vlibc declares `memcmp` with a contract and a definition outside a library file is `annotation_reserved_library`). (2) `char *p1` and `char *p2` are `const char *` (only read). (3) `requires [?f1]p1[0..count] |-> ?cs1 &*& [?f2]p2[0..count] |-> ?cs2` is `0 <= count && cerastes_reads_range(p1, count) && cerastes_reads_range(p2, count)` (the `0 <= count` is redundant, as in `memcpy.c`: a copy of this file without it verified, in both modes, on `frozen/base`). The range atoms need a non-null pointer into a live block even for an empty range, where VeriFast's `chars(p, 0, nil)` says nothing of `p`: `memcmp(0, 0, 0)` verifies against the original and `vf_memcmp((const char *)0, (const char *)0, 0)` is a `permission` error here (the same refusal as `vf_memcpy`'s, pinned by negative/memcpy_test_null_zero_count.c); the port is callable on fewer arguments than the original, never on more and the `ensures` gives both ranges back and states `(result == 0) == (cs1 == cs2)` as `(r == 0) == vf_equal(p1, p2, 0, count)`: the sequences are not values in cerastes (the quantifier over `[0, count)` is the equality of the contents), so `vf_equal` is a recursive `CERASTES_PURE` function that carries the two `ensures` of vlibc's `__vlibc_bytes_equal` (question 597: `!r || cerastes_forall(vf_same, ..)` and `r || !cerastes_forall(vf_same, ..)`, the second the one position where a negated quantifier is read) over `vf_same`, with `int` indices and the measure `n - i`, written here instead of called from the shim because the shim's names are reserved and `vf_equal` is the port's own claim. (4) The loop's contract (`requires [f1]p1[i..count] |-> ?xs1 &*& [f2]p2[i..count] |-> ?xs2 &*& result == 0`, `ensures ... (result == 0) == (xs1 == xs2)`) is `CERASTES_INVARIANT(0 <= i && i <= count && cerastes_forall(vf_same, p1, p2, 0, i) && result == 0)`: the prefix `[0, i)` is equal and `result` is still 0, and the exits read against it give the contract (the break at `i == count`: all equal and `result == 0`; the two breaks at a difference: `result` nonzero and the bytes at `i` differ, so `vf_equal` is false); the loop gains `CERASTES_DECREASES(count - i)` and its index is declared before the annotations (an annotation is read before the loop's own declarations exist). The `//@ open chars(p1 + i, _, _)` and `//@ open chars(p2 + i, _, _)` lines are absent (no predicates). (5) `result = -1; break;` and `result = 1; break;` have their two statements on separate lines. (6) `#include <cerastes.h>` has no counterpart. The sign of the result is not claimed (VeriFast's contract claims none), so this port is not vlibc's `memcmp` (which compares as `unsigned char`); an `r < 0` claim would need the comparison as unsigned
// Left out: nothing of the program (`memcmp` is the whole file); of its ghost text the `?f1`, `?f2`, `?cs1`, `?cs2`, `?xs1` and `?xs2` binders (the read shares and the sequences are the atoms' and `vf_equal`'s), the loop's `ensures` as a clause of its own and the `open` lines
// Line map (this file : VeriFast's):  25 : 1   26 : 2   27 : 3   28 : 4   29 : 5   30 : 6   31 : 7   33 : 6   34 : 12   35 : 13   36 : 14   37 : 15   38 : 16   39 : 16   40 : 17   41 : 18   42 : 19   43 : 19   44 : 20   45 : 21   46 : 22   47 : 23   (lines of this file with no VeriFast line: 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 32)
#include <cerastes.h>

CERASTES_PURE bool vf_same(int k, const char *a, const char *b, int i, int n)
{
  return !(i <= k && k < n) || a[k] == b[k];
}

CERASTES_PURE bool vf_equal(const char *a, const char *b, int i, int n)
    CERASTES_REQUIRES(0 <= i && i <= n && cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, !r || cerastes_forall(vf_same, a, b, i, n))
    CERASTES_ENSURES(r, r || !cerastes_forall(vf_same, a, b, i, n))
    CERASTES_DECREASES(n - i)
{
  return i == n || (a[i] == b[i] && vf_equal(a, b, i + 1, n));
}

int vf_memcmp(const char *p1, const char *p2, int count)
    CERASTES_REQUIRES(0 <= count && cerastes_reads_range(p1, count) && cerastes_reads_range(p2, count))
    CERASTES_ENSURES(r, cerastes_reads_range(p1, count) && cerastes_reads_range(p2, count) && (r == 0) == vf_equal(p1, p2, 0, count))
{
  int result = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= count && cerastes_forall(vf_same, p1, p2, 0, i) && result == 0)
  CERASTES_DECREASES(count - i)
  for (;; i++) {
    if (i == count) {
      break;
    }
    if (p1[i] < p2[i]) {
      result = -1;
      break;
    }
    if (p1[i] > p2[i]) {
      result = 1;
      break;
    }
  }
  return result;
}
