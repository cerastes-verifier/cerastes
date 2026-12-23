# Audit X2 (M4.7 s5): `&x` of a pointer local, object 5a636374fe (refs/tmp/m4.7-s5-x1), binary `$S/frozen/x1/cerastes`

## Verdict
**No blocking issue. No wrong program verified.** The one claim holds on everything I tried: each temporary is read immediately before its statement, after any label, and none serves two statements. Two should-fix items and four notes follow.

**Blocking list: empty.**

## Should fix
1. **`fold`, `unfold` and `return f(x)` are not wrapped in a Block; the implementer's report says they are.** [R]
   - Cause: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s5/x1-wt/src/backend/encode.cpp:37077` (fold/unfold) and `:43201` (return) construct `CellTempScope` after the temporary was made and counted (`address_local_copy` at `:37046`; `expr(s->expr)` before `:43201`). So `before == cell_temps` in the destructor (`:13758`) and nothing is wrapped. Only `expression_statement` (`:42480`) builds the scope first.
   - Effect: fail closed, but with a diagnostic about a declaration the program does not have.
     - `goto done;` over `CERASTES_UNFOLD(nodes(head)); CERASTES_FOLD(nodes(head));` or over `return drop_first(head);` is refused: `a goto to "done" that jumps past the declaration of "head"`.
     - An unbraced `case`/`default` after a fold, unfold or such a return is refused: `a declaration in the body of a switch that this case label jumps over`.
   - Probes: `c_goto_over_fold.c`, `c_switch_fold.c`, `n_switch_unfold.c`, `n_goto_over_return.c`, `n_switch_return.c`, `j_label_assign.c`, C23 and C++20 alike.
   - Fix: build the scope (or take `before`) ahead of the temporaries, and pin a goto over a fold.
2. **No `tests/` file for item 17 in the commit (invariant 2).** [R]
   - The diff touches only `src/` and `internal/`. Must-verify and must-fail exist only as self-test cases (`selftest_cases86.inc`, 7 `local_instance_*`; "3 verify, 4 fail under Silicon" is the implementer's hand run, [I]).
   - Not determined: whether `check.sh` runs those cases through Silicon. Reading how `cerastes-vir-selftest` cases are verified in `check.sh` would settle it.
   - The twins in `$S/edg-backend-f/src*` and mine below can become the `expect:` tests.

## Notes
3. `push((struct node **)&head, 2)` (a written cast to the same type) is refused, and every other `&head` of the function is then refused as "also taken for something else" (`k_cast_same.c`). Fail closed. [R]
4. A list held at `continue` in an inner block is reported as `leak` at line 115 in C (the `while`) and line 113 in C++ (the invariant), not at the `continue`. `break`, `return` and `goto` report at lines 126/127 in both. [R]
5. In C the operand of `sizeof(&c)` stays in the IL: a fourth `eok_address_of`, under `enk_sizeof`. Whether the scan counts it as "taken for something else" I did not probe; either way it is fail closed.
6. The removed pin `placerej_addr_of_local` (cases85) is consistent with the form now being accepted; I did not re-run the self-test.

## Reproduced [R]
113 probe programs, 73 Silicon runs, all through `memrun timeout 300`, 3 at a time. Every program marked MUST FAIL failed or was refused.

- **Staleness**
  - `same(&head, head)` with `v == *n` verifies and a following `check(1 == 0)` fails; with `v != *n` the precondition fails.
  - `head = zero(&head)` (callee keeps the list, returns NULL) reports `leak`, so the store follows the call. `head = take(&head)` with an unknown result fails at the fold.
  - `head = drop_first(head)` in a bare `if`/`else` is sound.
  - Refused: nested call (`push(&head, pop(&head))`, `use(head, pop(&head))`), `if`/`while`/`switch` condition, `?:`, `&&`, `head = y = create_list()`, `r += pop(&head)`.
  - A pointer handed out by the callee (`ensures r == n`): `*pp = NULL` gives `leak`; dispose through `*pp` then `dispose_ref(&head)` gives `permission`; `*pp` after the cell's block gives `permission`.
  - Evaluation order: `is_null(head, clear_ret(pp))` gives `unsequenced` (existing rule; the `int` twin too).
- **`x = f(..)`**
  - An uninitialized `x` then `x = create_list()` is fine, and the check after it fails.
  - C++ `{}`, `auto` and `()` initializers: only the check fails.
  - A cast result is refused. `[[noreturn]]` with `ensures` is refused by the existing `ensures_on_noreturn`.
  - `for (head = drop_first(head); ...)` is accepted and sound.
- **Control flow**
  - `goto` into a labelled `nodes_dispose(head)` verifies; in the `.vpr` the label (line 74) precedes the read of the cell (77) and the call (84). Its twin fails.
  - An unbraced `switch` with by-value calls and `head = create_list()` verifies; the fallthrough twin fails (`lifetime`).
  - A backward `goto` is refused.
  - An inner-block list held at `break`, `continue`, `return` or `goto` gives `leak`; the variant without the early exit verifies.
  - `do { } while (0)` is sound. A bare `if` with a double dispose gives `permission`.
  - A place function with a cell local (`first = *n; push(&first, 1); *n = first;`) verifies; both twins fail.
- **Address forms, all refused in C23 and C++20 where the form exists**
  - Compound literal (scalar and array), `_Generic`, `typeof(&head) pp = &head`, statement expression, `?:`, comma, `pp = &head`, `&*&head`, `(void *)` cast, struct and array initializer, `memcpy(&head, ..)`, a `static` pointer.
  - A second `struct node **` parameter of the place function, a function pointer, `&head` in an invariant.
  - C++ `T *&`, `auto &`, `decltype(auto)`, `T *&&`, a reference parameter, `T **const &`, a lambda.
  - A GNU nested function (front-end error) and `__attribute__((cleanup))` (`unsupported_attribute`).
  - Cells of another struct type, `void *`, pointer to `const`, a `const` object, `volatile`, `_Atomic`, `restrict`, each reached through a cast.
  - Array decay and `&l.first`.
  - Accepted and sound: a typedef'd pointer local, `push(ADDR(head), 1)` and a `PUSH(head, 2)` macro.
- **Vacuity**: `check(1 == 0)` after each of 10 statements of a longer program and in its caller (`v_long_00`..`10` in C23; 02, 07, 10 in C++20) fails every time. The positive verifies in both languages.
- **Two instances**: `fold` twice over `head == NULL`, then nothing, `push`, `dispose_ref`, `nodes_dispose` + `push`, or `unfold` + `push`: `check(1 == 0)` fails each time. A false `r != NULL` postcondition fails. A leftover `nodes(NULL)` at `return head` gives `leak`.
- **Loops**: `push(&head, i)` in a loop gives `permission`, and a `check(1 == 0)` placed before it in the body fails (not vacuous). `head = NULL` in a loop gives `leak`. A by-value call in a loop gives `lifetime` + `leak`.
- **Emitted Viper**: the three positives' `.vpr` files contain no `inhale` or `assume` at all.
- **`il-inventory.md` line**: `--il_display` on `$S/il-analyst-g/src/il.c` and `il.cpp` shows three `address_taken: TRUE` and `eok_address_of` for `f(&a)`, `f((&(b)))` (`is_parenthesized`) and `pp = &d`. Its sentence that `traverse_statement` skips attribute expressions I did not reproduce; the scan does see `&head` in an invariant (`m_attr_invariant.c`).
- **The `const` exclusion** (the implementer's report, decision 2): a `const` local is refused.

## Not reproduced [I] / not reached
- The self-test counts (5144 / 1568), lint, `format.sh`, and the regeneration and rejection-text comparison against `n2f`.
- `run_tests.py`, `viper_mutate.py`, `check.sh`.
- The spike's twins (not repeated, as briefed).
- `(push)(&head, 2)` on its own (my probe was masked by `(*dispose_ref)(&head)`, refused as `enk_routine`).
- A cell declared in a `for` init (masked by `missing_decreases`).
- C++ `if (T *y = f(x))` is refused (`unsupported_statement`); not pursued.
- EDG configuration and layout: not touched by this diff, not re-audited.

## Housekeeping
- No advisor call, no agent spawned, no process of mine left, nothing written in the repository.
- One command of mine began with `cd /tmp` (to edit my own generator); it entered no worktree.
- I wrote no report file (harness rule): this hand-back is the only copy.

Everything is in `/tmp/claude-1000/s/390942999864/scratchpad/x2/`:
- `gen.py`, `prelude.txt`, `probe.sh`, `sil.sh`
- `src/` (113 programs)
- `probe1.txt`, `probe2.txt`, `probe3.txt` (no-Silicon hook)
- `sil1.txt` to `sil5.txt` (Silicon)
- `out/p`, `out/s` (outputs and `.vpr`)
- `il_c.txt`, `il_cpp.txt`

One Silicon run as I ran it (`$S/x1-wt/build/env.sh` sourced):
`$S/tools/memrun timeout 300 $S/frozen/x1/cerastes verify <file> --std=c23|c++20 --keep-vpr=<out>.vpr`
