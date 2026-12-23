# edg-backend-b report 1 (M4.7 s2): item 8 bullets 1 and 2 are built; the fences all refuse

Written about 02:00Z 22 Dec. Point 3 (the proofs) not started: it waits for the freeze.

## Outcome
- [R] `fnptr_ext_<k>`, the dispatcher and every caller through K carry the `static` locals' atoms of the **escaped functions**
  (`src/backend/encode.cpp`: `escaped_functions()` and `complete_fn_types`). (a) every function with a number; (b) every
  function in `to_verify_` whose `name_linkage != nlk_internal`, global `main` apart. `fn_rows_` of `k.call` and `k.ext`
  hold the set; `atom_edges_` goes from every caller in `fn_callers_` to every escaped function with a body. The atoms are
  a set (`add_static_local_atoms` keys them by global id); no read-only or literal group is added.
- [R] il-analyst-b's `check.cpp` equality of the two implicit lists is in; the tree builds.
- [R] The advisor's program, exported: `check` fails (line 15); `static`: verified; my predecessor's `h1.c`: `check` fails.
  Real Silicon, c23 and c++20. Files: `build/m4.7/s2/edg-backend-b/for-tests/adv_exported.c`, `adv_static.c` (no expect
  headers: the test-mutator writes them).
- [R] All 18 `fnptr_*` tests with a `static` local (33 runs) give their expect lines (`edg-backend-b/vrun-static.out`;
  my script does not compare the row category inside `function-type:<...>`). The 58 `fnptr_reject_*`/address-taken pins
  match (104 runs, hook only; `edg-backend-b/rejected.out`).
- [R] My own probes (`edg-backend-b/probes/`, c23): the whole-set clause (owner behind an exported caller) fails; a caller
  through K that is not the owner verifies; `p(x) + g(y)` is `unsequenced`, its twin verifies; a loop around a pointer call
  loses the value for an exported owner and keeps it for a `static` one; a converted `static` owner loses it.

## What happens to a function whose body is refused or not verified
[R] It adds nothing: it is not in `to_verify_`, or it is and the unit has a rejection, and `back_end.cpp:51` runs no
verification when anything was reported. `pure` functions and predicates are not in `to_verify_`; [I] they hold no `static`
local (`spec_scan` refuses one) and call only their like, so they add nothing.

## One consequence to know (conservative, by the record's rule)
[R] `p11b`: a `static` owner converted nowhere, called by an exported function, fails its `check` after a call of a local
pointer set to `inc`. The exported caller is escaped and reaches the owner; the rule is type-blind and does not look at
what the pointer holds.

## The fences (each probed this session: `edg-backend-b/fences/`, c23, all exit 2; lines are `src/backend/encode.cpp`)
| Form | Refusing site | Text names M4.7? |
|---|---|---|
| signature of a function without a body (also by typedef) | `:7201` (in `check_signature`, `:7097`) | yes, "not built yet" |
| pointer to a struct with the member, in such a signature | `:45059` (member) | "come with M4.7" |
| global, `static` or extern | `:6349` | yes |
| `const` global | `:16785` "a pointer global variable" | **no** |
| member (local, pointer parameter, by value) | `:45059` | "come with M4.7" |
| result (also by typedef, also declared only) | `:7132`-`:7135`, text `:6349` | yes |
| `static` local | `static_local_decl` `:18925`/`:18938`, text `:6349` | yes |
| array element: local, global | `:1091` "an element type that is not ..." | **no** |
| `const` array | `:920` "a `const` array of pointers (S15 ...)" | **no, names S15** (item 10 is Part R) |
| array parameter `(*t[])(int)`, `K **` parameter and local | `:6349` | yes |
| address-taken local / parameter | `:36579` / `:42078` | yes |
| type's parameter / result is a function pointer | `:25679` / `:25657` | M8 |
`check.cpp`'s `FnRules` (`:1281`) is a second refusal behind these (il-analyst's; I did not probe it).

## For you
1. The three "no" rows are wording only (they refuse). The briefing's rule asks "M4.7, not built yet" for them; changing
   `:920`, `:1091`, `:16785` touches shared texts that existing tests may print, so I left them. Say if I should.
2. `scripts/format.sh --check` names `src/vir/check.cpp` and `src/viper/selftest_cases75.inc` (il-analyst-b's).
3. 717 stays open until Commit 2, also in a unit with function pointers (a declared-only function that calls back by name).

Also changed: `internal/encoding.md` (the lowering subsection folded into section 3; the encoder subsection's escaped-function
text replaces "Part X adds to both"), `internal/il-inventory.md` (which routines have `nlk_internal`), the `encode.cpp`
comments at the two graph members. Not run: lint, self-test, full suite, regeneration, `rejections.py`, box.
