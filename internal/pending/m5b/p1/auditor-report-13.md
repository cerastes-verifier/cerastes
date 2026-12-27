**Audit T (vlibc's twelve trusted contract lines, Commit 4): PASS. Blocking: none.** No line promises more than C23 and none asks less. Tree `C` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/c4-wt` (HEAD `5408be799f` + `vlibc-more`, vlibc `3d992b4`); 41 of the 75 minutes used. Marks: [R] run or read here, [I] inferred.

**Binaries.** Every run below used `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/test-mutator-5/bin/cerastes` (`--version`: vlibc 3d992b4). One run (`abs` of `INT_MIN`) was first made with `frozen/c4/cerastes` (vlibc 3e4d20f: `call_without_contract`) and repeated after your correction: `precondition`. Nothing here rests on frozen/c4.

**1. Each line against C23** [R by reading, clause by clause, and by probes]
- **`abs`, `labs`, `llabs`:** `requires` excludes exactly the value 7.24.6.1p2 leaves undefined; `ensures` is the absolute value. The literals are `int`, `long` and `long long` at this front end (`cerastes-fe --dump_configuration`: `TARG_SIZEOF_INT 4`, `TARG_SIZEOF_LONG 8`, `TARG_SIZEOF_LONG_LONG 8`).
- **`strncpy`:** all six `ensures` clauses hold for every admitted call (`n == 0`, `n` at, below and above `strlen(src)`, `dest` exactly `n` long). `must_init` is true: all `n` bytes are written, and a byte past `n` stays uninitialized (`uninitialized` error). The source and the rest of the array are kept.
- **`strncmp`:** `(r == 0) == …` is right in both arms. `__vlibc_bytes_equal`'s bounds are guarded by the left conjunct in both. Saying nothing about the sign is sound (`strncmp("a", "b", 1) > 0` fails).
- **Helpers:** `__vlibc_byte_same_below` and `__vlibc_byte_zero_from` say what the header's comment says.

**2. Twins** [R]
- The five pairs are token-identical; `vlibc_contracts.py check` exits 0, and `list` equals `C/tests/vlibc/trusted_contracts.txt` (36 entries, 12 new, equal to the note's block).
- `string_n_src.c` verifies (119 s under load), `stdlib_src.c` in 4 s.
- No clause is trusted in a body's proof: the proved `f_vlibc_strncmp` and the trusted `f_strncmp` of a caller's unit have byte-identical `requires`/`ensures` (49 lines; `strncpy` 48), and neither Viper file has an `inhale` or `assume`.

**3. A compiler that knows the name** [R]
- **Fortify:** the handover's item 3 holds.
  - Apple's published `secure/strncpy_chk.c`, `_string.h` and `_common.h` (fetched): abort iff `dstlen < len`, with `__builtin_object_size(dest, level > 1 ? 1 : 0)`, or iff `dest[0..m)` overlaps `src[0..m)`, `m = min(strlen(src) + 1, len)`.
  - glibc's `debug/strncpy_chk.c`: abort iff `s1len < n`.
  - cerastes side: an over-size `strncpy` into a member array or a matrix row fails `permission`; every overlap probe fails.
- **Native:** 30 admitted calls built with gcc-16 `-O2 -D_FORTIFY_SOURCE=3`, gcc-16 `-O0`, clang-21 `-O2` fortified, and gcc-16 ASan+UBSan: every contract claim holds, no abort, warnings only.
- **Other routes to the name**, all refused: user contract before or after the include, user definition, `static int abs`, macro rename, asm label, alias, `#pragma weak`, function pointer, `__builtin_*`, both fortify macros defined in the unit, and in C++ `abs(-5)` (folded) and `abs(long)`.

**4. Callers** [R]
- Not verified: 50 wrong programs fail with a verification error and 35 are refused. Per function: `abs` family 19, `strncpy` 28, `strncmp` 13.
- Verified: 23 right callers, 2 of them for the `abs` family (6 functions).
- Not determined: 4 wrong programs are not refuted in 240 s (exit 3, not verified): `r == 0` implies `a[n] == b[n]`; two wrong `strncmp` bodies; `owns_string(d)` kept after `strncpy(d, s, strlen(d))`.

**Should fix**
- **S1. Missing must-fail callers (invariant 2).** `llabs` has none; `labs`'s bound has none (`abs_call_wrong.c` is a wrong postcondition); `vlibc_labs`, `vlibc_llabs`, `vlibc_strncpy` and `vlibc_strncmp` have no caller test at all. Ready to pin from my scratch: `a03_labs_min.c`, `a03b_llabs_min.c`, `a14_vlibc_abs_min.c`, `s29a_vlibc_strncpy_short.c`, `c17_vlibc_strncmp_unterminated.c`.
- **S2. `vlibc_strncmp`'s result clause has no must-fail twin on the body side.** `string_n_src_strncmp_past_n.c` seeds the loop bound, and its note says a false result is not refuted in time. A body that is only `return 1;` is refuted (`postcondition`, 114 s under load: `m3_strncmp_body_one.c`); "always 0" and "last character not compared" are not, in 240 s.
- **S3. Record and page not yet in `C`.** `C/internal/decisions/0075-chars-and-strings.md` lines 596-599, 619-621 and 652 still say three parenthesized names, "for the three calls that is sound", and that no other name of `<secure/_string.h>` has a contract: false once `strncpy`'s line lands. `C/doc/modules/ROOT/pages/verifying.adoc` names none of the five functions (invariant 8).
- **S4. `frozen/c4` reads the old pin.** `tools/mkwt-c4.sh` line 13 copies `CERASTES_VLIBC_DIR` from W's CMake cache, so Commit 4's proof must name the binary it ran.

**Notes**
- **N1. `long`'s width rests on the driver.** The merged fork's front end carries targets with a 4-byte `long` (`TARG_SIZEOF_LONG_win64 4`, also `linux_i686`, `win32`, `linux_armv7`), where `-9223372036854775807L` is a `long long` and `labs` would admit `LONG_MIN`. Fail closed today: `cerastes verify` refuses `--target=…` and `-m32`. A test of that refusal would pin it.
- **N2. Stricter than C23** (as the header says): unterminated arrays; all of `src` outside `dest`'s `n`. `strncpy(d, s, 0)` needs a live non-null `d` — needed, not only allowed: 7.26.1p2 asks for valid pointers at `n == 0`, and glibc's `__nonnull((1, 2))` lets gcc drop a later null test. One past the end with `n == 0` verifies.
- **N3. Fortified `strncpy` draws no refusal of its own.** With both fortify macros the unit is refused at `string.h` lines 57 and 60 only (`memcpy`, `memset`). What a unit with only a fortified `strncpy` body would do: not determined (glibc 2.43 offers no such unit).
- **N4. Not determined:** everything on macOS (no Mac: the SDK's attributes on the five, the `-D_FORTIFY_SOURCE=0` path); musl's and Apple's `strncpy`/`strncmp` sources (fetch returned 404; from memory only). glibc's `string/strncpy.c` and `strncmp.c` were fetched and read.

**Scratch:** `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/auditor-t/` (`q/` probes, `out/` one result per probe with exit status and seconds, `vpr/`, `native/admitted.c`). No process or unit of mine is left; nothing written outside it.
