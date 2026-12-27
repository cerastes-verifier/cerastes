# edg-backend-4, report 2: S1 applied, the `noreturn` rule, H1c joined, 2026-12-27

S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1`. [R] = read or run this session; [I] = inferred. Counsel calls: none.

## Outcome

All four points are done. Frozen: `S/frozen/h2c` (H1c + H2, README last). Patch: `S/edg-backend-4/h2-final.patch`, all of Part H2 against `refs/tmp/s18-s1-h1c` (`diagnostics.{h,cpp}`, `encode.cpp`, `il_query.{h,cpp}`, `encoding.md`, `il-inventory.md`); [R] `git apply --check` passes on the worktree.

## 1. S1 applied; your last step holds: no finding

[R] **Every use of the pointer's value in code is a `lifetime` error without a `live`, `reads` or `owns` atom over `*p`**, not only a place formed from it. With a header contract `requires(p != nullptr && o != nullptr)` and a completed `struct s` (`S/edg-backend-4/live/`, Silicon on the h2c code):
- `lifetime`: `&p->a[1]`, `&p->m`, `p->a` (decay), `p + 1`, `p + 0`, `&p[0]`, `&*p`, `p == o`, `p != o`, `p < o`, `p - o`, `p == &x` (a local), `p == nullptr`, a plain copy `q = p`, `p` passed to a function with a body; in a ghost `check` too: `p == o || p != o`, `&p->m != nullptr`, `&p->a[1] != &p->a[2]`, `p + 0 == p`. The formed places give `null-dereference` as well.
- Two that do not: `sizeof(p->a)` (unevaluated, uses no fact of `p`) and a ghost `check(p < o || p >= o)` (no `lifetime`; it is reported as `check: may not hold` and forms no place).
- **Where:** `ptr_use`, `src/vir/lower.cpp:7967`; the obligation `p != null ==> live(p)`, category `lifetime`, at line 8013. A struct value's pointer leaves: `struct_ptr_uses` (`lower.cpp:22757`).
- No header atom gives that liveness [R `liveatom/`]: `cerastes_live(*out)`, `live(n->payload)`, `live(gp)`, `live(*out)` beside `owns(*out)`, `owns_block(*out)` are refused by the walk; `live(v[0])` by an older M8 refusal.

## 2. `noreturn`

**What the front end records** [R: `--il_display`, `nr/il/`]. `does_not_return` stands on the composite routine type only; no declaration's `declared_type` has it. But each declaration can still be told:
- `_Noreturn` (also the `noreturn` macro): an element position of kind `epk_noreturn` in `decl_pos_info->extra_positions`, of the secondary declaration or of the definition's `source_corresp`;
- an attribute spelling: an `ak_noreturn` entry of that declaration's attributes.
So your fallback is needed only for a form that leaves neither: it is then refused at the primary file's declaration (no such form found; fail closed).

**Built** (`added_noreturn`, `noreturn_writings`; `SecondaryDecl` gained `decl_pos_info`): for a function with an annotation of cerastes on a header declaration, whose type does not return, no user header's declaration saying so: refused at the primary file's writing. Text: "this says that `f` does not return, and the header that writes the contract of `f` (...) does not say so: the calls in this file would take `f` never to return, while the file that defines it proves a function that does: write it in the header, or remove it here".

[R, `nr/p/`] Refused: `_Noreturn`, the `noreturn` macro, `__attribute__((noreturn))` before and after the declarator, `__noreturn__`, a header's macro `NORET` written in the `.c` file, on the definition, C++'s GNU attribute. Accepted: the header writes it (keyword, attribute, `[[noreturn]]`, a later redeclaration), with or without the `.c` file repeating it; the contract is the `.c` file's own. Refused before this rule: `[[noreturn]]`, `[[gnu::noreturn]]`, `[[_Noreturn]]` on a redeclaration (#1846), a noreturn typedef (0011 item 7), a block-scope declaration. `volatile void f(int)` is not noreturn here (Silicon: the `check` after the call fails).

**The pair** (`nr/pair/`): [R] `a.c` (defines `f`, returns) and `b.c` (`_Noreturn void f(int x);`, `f(1); CHECK(1 == 0)`) **both verify with Silicon on h2b**; linked, `gcc` segfaults (exit 139) and `clang -fsanitize=unreachable` reports "execution reached an unreachable program point" at `b.c:3`. On h2c `a.c` is accepted and `b.c` refused at line 2.

For test-mutator: no test under `tests/` or `doc/modules/ROOT/examples` has both `noreturn` and a quoted include [R grep], and no draft covers the rule yet; `nr/pair/` and `nr/p/` are material.

## 3. H1c

[R] `S/edg-backend-3/h1c.patch` applied whole on top of h1b's (it holds only `src/` and `internal/`).

## 4. Checks [R]

- `drafts.py` on h2c: **97 of 97**.
- `corpus.py` (278 runs): as before: question 1730's 2 flips; `system_route_rejected.c` without a baseline text.
- `probes.sh` (193 files of `auditor-h2/p/`): the same lines as h2b-s1.
- H1's `own_text_*` tests of `tests/annotations` and the `includes_first_*` examples, h2c against h1c (83 files, 145 runs): 2 differ, `own_text_struct.c` in both modes: item 27 speaks before item 25, the same tag and line (item 28's order; the `expect:` line holds).
- `--selftest` 1460 passed; `format.sh --check` clean; build without warnings.
- **Not run:** regeneration, `run_tests.py`, `check.sh`, `run_contracts.py`, the self-test files, lint, costs, mutants.

No process of mine is left.
