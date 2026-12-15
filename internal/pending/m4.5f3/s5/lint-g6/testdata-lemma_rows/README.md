# lemma_rows: the emitted Viper above a lemma's call (M4.5f3 session 5, the lint-owner's rule `lemma_row_problems`)

Both files are the encoder's own output, NO hand edit.  `LemmaCallRowTests` (`scripts/test_lint_viper.py`) mutates them by line.

`seq_drop_argument.vpr` (and `.map`) is `build/m4.5f3/s5/base/vpr/tests/annotations/negative/lemma_seq_argument_drop_past_end.c.c++20.vpr` (the session's baseline, `bc7b702e`), copied unedited.
Lines: 44 to 46 the lemma `anything` (`requires sq_in(...)`, `requires 1 == 1`), 65 the check of `sq_drop`, 66 the `sq_in` row of the argument `sq_drop(v_s__1, 1)`, 67 the callee's clause, 68 the call.

`check_then_lemma.vpr` (and `.map`) is the Viper of this C program (mode c23), written by the baseline driver (`build/m4.5f3/s5/frozen/base/cerastes verify check_then_lemma.c --std=c23
--keep-vpr=... --cerastes_verify_selftest=silicon_timeout`, no Silicon run), copied unedited; the map's source name is `check_then_lemma.c`:

    #include <cerastes.h>
    #include <limits.h>
    #include <stddef.h>

    CERASTES_PURE int dbl(int n)
        CERASTES_REQUIRES(0 <= n && n <= 1000)
        CERASTES_ENSURES(r, 0 <= r && r <= 2 * n)
        CERASTES_DECREASES(n)
    {
      return n == 0 ? 0 : 2 + dbl(n - 1);
    }

    CERASTES_LEMMA(void dbl_is_twice(int n)
        CERASTES_REQUIRES(0 <= n && n <= 1000)
        CERASTES_ENSURES(dbl(n) == 2 * n)
        CERASTES_DECREASES(n)
    {
      if (n != 0) {
        dbl_is_twice(n - 1);
      }
    })

    int branchy(int k)
        CERASTES_REQUIRES(0 <= k && k <= 1000)
        CERASTES_ENSURES(r, r == k)
    {
      CERASTES_CHECK(k >= 0);
      CERASTES_GHOST(dbl_is_twice(k));
      CERASTES_CHECK(dbl(k) == 2 * k);
      return k;
    }

Lines: 25 the overflow check of the argument `n - 1`, 26 the callee's clause at `(v_n__0 - 1)`, 27 the call (in the lemma's own body);
45 the row of `CERASTES_CHECK(k >= 0)` (a row that is no clause of the callee), 46 the callee's clause at `v_k__0`, 47 the call.
