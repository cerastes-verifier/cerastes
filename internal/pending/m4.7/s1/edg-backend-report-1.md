# edg-backend report 1 (M4.7 s1): build done, P94 (a), (b), (c), (e) done: every row takes its first branch, with refinements; no stop

## Outcome
- [R] Build: `scripts/bootstrap.sh` exit 0 (about 4 min). `$S/BOOTSTRAP-DONE` and `$S/SILICON-READY` written. Submodules with `--reference` (EDG f6ef17b29e, Silicon 6b540aa45e, silver f02e701, vlibc 3e4d20f).
- [R] Baseline binaries built from `$S/base-wt` (b22e7529) and frozen in `$S/frozen/base/` (README, SHA256SUMS; 21:23 UTC). `$S/base-wt/build/env.sh` points at them.
- **Baseline outputs are still running** (driver `$S/edg-backend/baseline.sh`, its own session, leader pid 1215481; left running on purpose across this hand-back so the three lints do not wait): VIR self-test done (rc 0, 16 s); then regeneration (-j 3), lint of st + rejections, lint of vpr + rejtexts. Progress in `$S/base/steps.txt` (last line `ALL`), logs `$S/edg-backend/<step>.log`. `$S/base/DONE` is **not** written yet. By session 8's step times, about 22:20 UTC.
- [R] P94 table written: `internal/il-inventory.md`, new section "M4.7" at the end (my only edit in W). Probes, IL dumps, two readers (`ilread.py`, `exprs.py`): `$S/p94/`.

## P94 (see the inventory section for file:line)
- (a) [R] The typedef chain survives in each declaration's own type at every position and spelling, both modes (`a_types.c.types`, `a_types.cpp.types`). `seq_shape` takes none of the probed types (`a_seq.out`: `unsupported_type`). **But the composite type loses it** (`routine->type` params and result, `variable->type`) when redeclarations differ in spelling; each `declared_type` keeps it. So item 1's first branch holds only for a reader of `declared_type`.
- (b) [R] Operand 0 is a plain value expression; no conversion node. `eok_indirect` with type == operand type is the designator indirection; over a pointer-to-pointer it is a load.
- (c) [R] Only `enk_routine`, `eok_address_of` over it, or the `abk_routine` constant. The constant occurs **in C too**. Casts, `1 ? f : g`, `_Generic`, choose_expr, comma, statement expressions, `+f` fold to the same constant and differ only in `a_constant::expr`: the reader must check `expr` positively (absent: refuse) and the routine's own signature.
- (e) [R] All readers of `edges_` run after the `encode_body` loop; completion point between `encode.cpp:44674` and `:44675`; no move or pre-pass needed. [I] how to hold the marked and atoms-only edges (in the inventory).

## Decisions I need (none blocks the baseline)
1. Item 1 compares only a function's declarations. Variables (globals, block-scope extern) also lose the typedef (`ext_tr`, `ext_arr`, `a2.c`'s `g_blk`). I would extend `annotation_mismatch` to every declaration of a variable and to results. It needs the variable secondary `declared_type` in `il_query.cpp:245-250` (today positions and attributes only).
2. A parameter `F p` (function type, adjusted to the pointer; `declared_type` is a routine type): accept it as `F *p` (the same type) or pin it? Not named in §1. I would accept: it is a function-pointer parameter.
3. A user's `typedef int X(struct cerastes_seq_tag_ *)` is taken by `seq_shape` (`a_seqtag.out`: `cerastes-sequence`). I would have Part B refuse a contract on it, so none is dropped.
4. `(**p)(v)` on `F *p` stacks two designator indirections. Item 6 names `(*e)`: I would accept one and pin more.
5. Item 4's text "in C++ also the folded address constant" should read "also the folded address constant (C and C++), whose source tree is `f` or `&f`". In C, `&*f` in a `return` or an argument is folded to `f` and cannot be refused (the same value); likewise a static `(F *){f}`.
6. [I] not checked: that cerastes's collector reaches block-scope secondary declarations (`il_display` shows them), and that EDG never shares one constant between two sites with different `expr` (separate entries in every probe).

Aside, existing behaviour, not changed: `require_measures_in_cycles` picks the callee it names in address order of a `std::set` (`encode.cpp:44913`); the new cycle refusal should pick by `to_verify_` order.

## Processes
Only the baseline driver above (and its children) is mine and running. Java processes of session 10 were not touched.
