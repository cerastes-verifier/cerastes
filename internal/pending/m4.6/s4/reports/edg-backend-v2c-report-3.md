# edg-backend-v2c report 3: the enk_constant tightening, frozen as v2d (2026-12-17)

Outcome: decision (1) built once and frozen as `build/m4.6/s4/frozen/v2d/` (README: sha256 sums; source tree object id **5ac3069d41602c03edaf10d5bb5332709a51d50d**, temporary index `build/m4.6/s4/v2d.index`; cerastes sha256 eaba5e09...; cerastes-vir-selftest unchanged, e1a5ef79...). **Nothing existing changed; `string_src.c` still reaches Viper; no STOP.** (Decisions 2 and 3 noted: the test-mutator's pin from my probe already exists as `tests/vlibc/negative/string_src_memset_typeof_cast_local.c` and gives `byte_range` @ L15 on v2d.)

## The change (`src/backend/encode.cpp`, `byte_param_in_expr`, `case enk_constant`)
`return o != nullptr && o != n && byte_param_in_expr(o, ...)` became `return o == nullptr || (o != n && byte_param_in_expr(o, ...))` with a comment: a constant that records an expression (`c->expr` or `c->local_expr_ref`) that `expr_node_from_constant` cannot fetch is "not shown free"; a constant that records none stays free (the earlier return); `o == n` (the node is the constant's own expression) stays "nothing more to read". One build (build2.log, rc 0, no warning outside third_party/edg), `scripts/format.sh --check`: 130 files conform [R].

## Proofs on frozen/v2d
| command | exit | counts |
|---|---|---|
| `frozen/v2d/cerastes --selftest` | 0 | 277 checks passed |
| `frozen/v2d/cerastes-vir-selftest` + `diff -rq base/selftest` | 0 | 4487 / 1205, 0 problems; identical |
| `regen_vpr.py --out build/m4.6/s4/v2d/vpr --cerastes frozen/v2d/cerastes -j 2` | 1 | expected 11348, written 11342, **missing 6** (485 s). The 6 are `tests/scalar/negative/sysroute_free_quoted_pre.c`, `tests/scalar/sysroute_free_quoted.c`, `tests/scalar/sysroute_twice_quoted.c` (x2 modes): new test files that appeared in the worktree after my v2c run (question 628's work, other owners); they need a refusal that is not in this tree (driver status 2 for them, "Compilation terminated"). Not an existing program, not mine. |
| `vprdiff.py base/vpr v2d/vpr` | 0 | **11322 identical, 0 differences**; 20 only in new = the 18 of v2c (`string_src.c` + 17 `string_src_*`) + 2 `sysroute_*` that were written. `vprdiff.py v2c/vpr v2d/vpr`: 11340 compared, **11340 identical**. |
| `rejections.py v2d/rejections.txt --base base/rejections.txt --bin-dir frozen/v2d -j 2` | 1 (the 2 MISMATCHes) | 4283 runs, 6408 lines; **0 removed, 0 changed, 38 added** = v2c's 37 + the test-mutator's new `string_src_memset_typeof_cast_local.c` (`cerastes-byte_range` @ 15, matches its own expect). `v2c/rejections.txt` vs `v2d/rejections.txt`: that one line is the only difference. The same 2 MISMATCHes as on v2c (`string_src_memset_local_array_bound.c`, `string_src_memset_typeof_local.c`: their expect lines are still the uncorrected pre-registered ones). |
| `rejtexts.py v2d/rej-out frozen/v2d -j 2` | 0 | 4283 files; against base: 0 of 4245 differ (command line dropped, `base-wt/include` rewritten); against v2c: 0 differ, 1 only in v2d (the new test) |

## The forms through the hook on v2d [R: `edg-backend-v2c/four-forms-v2d.txt`, `probes-v2d.txt`]
- `sizeof_function_type`: `byte_range` @ L14. `sizeof_array_bound`: `byte_range` @ L14. `local_array_bound`: `unsupported_expression` @ L15 (earlier refusal stands). `typeof_local`: `unsupported_type` @ L15 (stands). `typeof_cast_local` (the test-mutator's pin): `byte_range` @ L15, "named in a type of the local variable `q`". All as on v2c.
- `tests/vlibc/string_src.c` through the hook: rc 3 "Silicon did not finish within 0 seconds" (reached Viper, no diagnostic); its `.vpr` and `.map` are byte-identical to v2c's [R: `cmp`].
- My probes (scratch build of the same src/include: blob lists equal to `v2d.index`'s): `typeof((char*)__s) q;`, `typeof(sizeof(__s)) q;`, `char b[sizeof(typeof(__s))];`, `sizeof(char (*)[sizeof(__s)])`: `byte_range`; `typeof(__n) q;`, `char b[4];`: accepted (rc 3); `sizeof(struct S {...})`: `byte_range` + `unsupported_declaration` (fail closed, decision 3). As on v2c.

Housekeeping: `probe-wt` removed again; `build/m4.6/s4/v2c.index` was replaced by `v2d.index` (frozen/v2c's README keeps its tree id a34b0753...). No process of mine is running. Files changed in total this session: `src/backend/encode.cpp`, `internal/encoding.md` (unchanged by this step; the enk_constant line is not described there).
