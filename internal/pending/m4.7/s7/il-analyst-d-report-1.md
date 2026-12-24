# il-analyst-d report 1, M4.7 session 7: Part S2 (questions 824, 828, 831; record 0076 items 8 and 19), final (2026-12-24)

**Outcome.** The final code changes **exactly one existing test**, `tests/memory/static_local_ext_live_no_output.c` (`verified` -> `rejected cerastes-unsupported_declaration`, c23 and c++20). `owning_field_cover_static_leak.c` is unchanged. The patch is `$S/part-s2.patch`.

## The survey, against `$S/base` [R] (`$S/il-analyst-d/survey2-compare.txt`, `survey2/`)
| What | Result |
|---|---|
| Viper of tests and doc examples (31064 files in both) | 0 changed; only the 4 files of the one test are gone |
| long tier (152 files) | 0 changed |
| VIR self-test | 5205 lowering (base 5200 + 5 new), 1608 rejection (1597 + 11 new), 0 problems; **all 10400 base files byte-identical** |
| `rejections.txt` (8280 lines), rejection texts (5880), other rejected tests' texts (114) | 0 changed |

Before the last point of "What leaves is" (`survey1-compare.txt`), case (2) touched exactly two tests: that one and `tests/memory/negative/owning_field_cover_static_leak.c`.

## What is built [R]
Patch against HEAD `4c7c8b52c2` (`src/` only; `lower.cpp` untouched; `git apply --check` passes). Side tree `$S/s2c-dev` (at `4ae916ed68`; `src/`, `tests/`, `scripts/` are the same at HEAD). `format.sh --check`: 159 files conform. **Binaries: `$S/s2c-dev/build/{cerastes,cerastes-fe,cerastes-vir-selftest}`** (final code; one comment changed after the build).

- `src/vir/vir.cpp`: `class AddressFlow`, `static_address_leaks(program)` (one walk for every local, a least fixpoint over variables and function results), `static_unplaced_block(f)` (824), `static_leak_refused_on(...)` (828's two cases). `static_refused_on` returns `ResultBlock` after (A), (B), (C).
- **Droppable by one branch each:** the variable that keeps it (`AddressFlow::keeper`, `return nullptr`); the result of a function only this file can call (`AddressFlow::keeps_result`, `return false`).
- `src/vir/vir.h`: `Function::{vlibc_routine, definition_runs, all_calls_here}`, all false by default (the refusing side).
- `src/vir/check.cpp`: `marks(f)` (each mark against the function's shape; `all_calls_here` refused on a function that is an implementer of any type) and the recompute of both rules.
- `src/backend/encode.cpp`: `definition_runs(r)` (false for a C `inline` function without internal linkage, `extern inline` included); `vlibc_routine` from `lib != nullptr` and in `heap_view`; `mark_all_calls_here()` after the last body (internal linkage, not in `fn_routines_`); `refuse_handed_out_static` walks every `static` local: (A) to (C), then 824, then 828.
- **The last point rests on question 832** (no second name for a function): `alias`, `used` and a file-scope `asm` are refused already [R, `$S/il-analyst-d/alias/`]; the `#pragma` forms are edg-backend-d's.

## Self-test cases, `src/viper/selftest_cases97.inc` (new)
5 lowering `static_leak_ok_{in_place,variable,param,accessor,library}` (each verified under Silicon here, `lint_viper` clean) and 11 rejection `static_leak_rej_*`.

## Edits to existing self-test sources (under the owner's yes to 831; no expected result changed)
| File, function | Before | After |
|---|---|---|
| `selftest_cases17.inc` `heap_alloc_view` | `f->allocator = al; ...` | the same, then `f->vlibc_routine = true;` |
| `selftest_cases17.inc` `heap_alloc_counted_view` | `f->result_init = InitMarker::RefToUninit;` | the same, then `f->vlibc_routine = true;` |
| `selftest_cases17.inc` `heap_free_view` | `f->allocator = al;` | the same, then `f->vlibc_routine = true;` |
| `selftest_cases24.inc` `owning_cover_pick_leak` | `Function* f {k.fn("pick", ...)};` | the same, then a comment, `f->definition_runs = true;`, `f->all_calls_here = true;` |

`get` in that case is without a body, as in the base; its `.vpr` is byte-identical and its expectation stays at L199. Three hand-built views in single cases (inline `k.trusted(f, "vlibc: ...")`) are unmarked: no case needs it.

## Probes, no Silicon [R]
- Tables S2 and S3 and P1 to P3 (`probes-new4.txt`): every hole row and P1, P2 refused; P3 and the `ctl_*` controls accepted.
- The advisor's F4 and F5 programs and the controls (`gen.py`): as the rule says. `id(id(&s))` with a `static` identity function is now accepted (the last point).
- The last point (`gen4.py`, `probes4-new.txt`), all 16 as expected. Accepted: `cfg()` beside a declared-only function with an output, through two internal functions, recursive, `static inline`, C++ unnamed namespace, under `owns(*r)`, result discarded. Refused: `keep(cfg())`, `gp = cfg();`, `gp = mid();`, an exported `return cfg();`, `x ? cfg() : NULL`, `cfg` converted after its definition and in a global table's initializer, `cfg` without `static`, a `cfg` returning a structure that holds `&c`.
- test-mutator's drafts under `S2/tests` (42 files, every mode): all come out as they expect (`drafts.sh`); the "error check" ones only reach Silicon here and were not run under it.

## Points where the code reads the record, for you or the audit
1. **A declared function that nothing calls counts, and refuses for nothing** [R: `uncalled_struct_param.c`]. The VIR holds a method for a declaration with a struct-pointer parameter, a marker or a block atom even where nothing calls it. A positive "is called" test: `f` is the callee of a `Call` node in the body of some function of the program (dispatchers included); about 20 lines. No corpus file needs it.
2. **A discarded value** (a whole expression statement, the left of a comma) lets nothing out. The list does not name it; without it `p;` would refuse.
3. **A pointer as a condition** (`if (p)`, `!p`, `p && q`) is `ToBool` in VIR; it is read as the comparison with null that it is (decision 0032 item 7).
4. **A pointer difference** `p - buf` is not on the list, so it lets the address out. Adding it would be sound (a difference carries no address); not done.
5. **C's `assert`** is walked as code; `check` and ghost code are not.
6. **824's harmless roots** are a parameter or any global, a `static` local's encoder-written block included (the record's "Harmless" paragraph); its bold sentence says "file-scope global".
7. **The `pure` point is unreachable from code:** a call of a `pure` function in code is refused (`spec_call_in_code`). The branch is there as the record says.
8. A `static const` array has no atom and is not looked at, as the record states.

## For the landing
- Against B1's side trees (`b1-wt`, `b1c-wt`, `b-dev`) everything applies but `src/viper/selftest.cpp`: add `#include "selftest_cases97.inc"` after the last case include and `define_static_leaks();` after `define_two_instance_cases();`. B1's new case files declare no global, so the parts do not meet in the self-test.
- Tests and the flip are not in the patch (test-mutator's drafts).
- Seen in `$W`, not mine: `internal/questions.md` modified, uncommitted.
- No process of mine is left. `$S/s2c-dev` can be removed once landed.
