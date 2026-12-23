# Audit D (M4.7 s5): pages, chapter, `CellTempScope` fix

**Verdict: no blocking issue.** The fix loses no row, and no wrong program verified through it. The pages have 7 should-fix items; fix 1 to 3 before the commit, because they concern what is trusted.
Build: `$S/frozen/c9/cerastes` with `$S/c9-wt/build/env.sh`, as corrected. Nothing was run on x1-wt; `frozen/x1` was used for contrast only. C23 unless said. `D=$W/doc/modules/ROOT/pages`.

## Point 2: the fix (`encode.cpp:37025`, `:43190`)
- **[R] 23 bodies, each with `head` as a cell local and as a plain local.** Same exit status and same C line in all 23 pairs; 18 wrong pairs fail, 5 correct ones verify.
  - Covered: unbraced `if`/`else`; `switch` (leak, postcondition, missing return, fallthrough, unbraced body); `do … while (0)`; `return` in a loop; after a label (leak, postcondition, second fold); `[[noreturn]]` ending in a fold; a void function's early return; `main`; `check(1 == 0)` after a fold; a lost node; double use.
  - The category differs in two pairs (`r_loop_ret`, `r_ret_twice`): `lifetime` for the cell, `permission` for the plain local.
- **[R] C++20:** 11 of the cell bodies run through Silicon, same results as C23. The other 12 only encode and lower.
- **[R] Also failing as they should:** an inner-block list held at a wrapped `return` (`leak`, both modes), `return NULL` with the list held (`permission`), a label before a last `unfold` (`missing-return`).
- **[R] Emitted Viper** (`r_label_post_c`): the label precedes the cell's read; each return has its postcondition row and `goto l_end`; `assert false` for the missing return and both leak rows are present. No `inhale` or `assume` in any `r_*` or `v_*` file.
- **[R] Contrast:** x1 refuses `n_goto_over_return`, `n_switch_return` and `c_goto_over_fold`; c9 accepts all three.
- **[R]** Tests exist: `tests/memory/pred_addr_jumps.c` and `negative/pred_addr_jumps_leak.c`. I read them but did not run them.

## Should fix: the pages
1. **The trust page does not say what is trusted about a pointer.** [R] `verifying.adoc`, "The single-unit assumption" (1631 on), never says that a pointer from another file is trusted to meet its type's contract. Record item 18 requires it there. The chapter (177) and `annotations.adoc` link there for it.
2. **`function-pointers.adoc:175`: "cerastes proves every function that this file turns into a pointer."** Too strong. [R] A function that is only declared is accepted by its contract, and its body is never looked at (`x_declared_lies.c` verifies). True: cerastes proves that the function's *contract* meets the type; the contract of a function without a body is itself trusted.
3. **`memory.adoc:1930`: "A call that could come back to its caller through a function pointer is refused".** False as written. [R] `set_hook(again); fire();`, where `again` calls `fire`, verifies (`x_recursion_hook.c`) and may never end. `verifying.adoc:1729-1733` has it right. Say "where this file shows it" and link there. The chapter (180) hedges ("where cerastes can see it") but does not say that the rest is trusted to terminate.
4. **`function-pointers.adoc:69`: a function without a contract "satisfies only a type that promises nothing"; and `:82`: an action whose contract "says nothing about the balance does not satisfy the type, whatever its body does".** Both false. [R] `void nothing(struct account *a) { }` satisfies the chapter's own `action_fn` (`z_nocontract_empty.c`), and so does one with only `cerastes_reads(*a)` (`z_contract_silent_reads.c`). This is sound: what the function does not own cannot change. True for one that *owns* the account and does not mention the balance.
5. **A limit that readers of the chapter will meet is on no page.** [R] Its `filter` is refused when the callback has a `static` local (`x_filter_static.c`), and also when the file merely holds an unrelated exported function with one (`y_filter_next_id.c`). With that function `static` it verifies. The message points at `filter` and speaks of "an atom beside an instance in the contract of 'filter'", which the user never wrote. Record item 13 calls it a limit "that a user meets".
6. **Refused but not listed** (`verifying.adoc:1793-1802`, `memory.adoc:1933` on). `verifying.adoc:1800` implies that any function's name works where a pointer is expected. [R] Refused:
   - as a callback: a library function (`abs`), a `noreturn` function, a `pure` function, `main`;
   - a typedef of a function type with an array parameter (`int sum_fn(const int a[], int n)`);
   - `(**f)(x)`;
   - `owning` in a function type's parameter list (`annotations.adoc:408` names only "a marker").
7. **`annotations.adoc:985-1011` contradicts the by-reference part and does not link to it.** It says that an instance's argument is "a pointer parameter" or the result, that "every ownership annotation is an instance", and that `fold`'s argument and `x = f()`'s target are locals "whose address is not taken". `nodes(*n)` beside `cerastes_owns(*n)`, and `&head`, are now accepted. [R]

## Notes
8. `memory.adoc:3423`, "write the loop over a local whose address is not taken": refused in the same function as `&head` (`n_loop_beside.c`). It needs a function of its own; there the loop itself drew no error (`n_loop_own_function.c`, whose one error is my probe's missing bound at the later `push`).
9. `memory.adoc:3425`: `struct node *head; make(&head);` is `uninitialized` [R]; the page does not say to write `NULL` first.
10. `function-pointers.adoc:188`, "with VeriFast's own comments beside each change": false. The bodies of `byref.c` and `functions.c` hold no such comments; the changes are listed in the headers. `functions.c` is also ported without its predicate families, which the chapter does not say. [R]
11. "An index inside the table and nothing more" (chapter 113, `memory.adoc:1838`): the type's `requires` is needed too (`q_table_requires.c`: `precondition`), and so is a test where the table has a hole. [R]
12. Comparing with a function's name is also a place where it must meet the type (`f == neg` gives `function-type`) [R]. The chapter (45) lists only argument, assignment and initializer.
13. `function-pointers.adoc:185`, "Contracts that take a function pointer in a function type": should read "a function type that takes a function pointer".

## Reproduced [R]
- Every printed message of the chapter, of the memory page's sections in scope, and of `annotations.adoc` "function-types": text and line match. The chapter's 5 positives, `predicate_address.c` and `function_pointer_table_pass.c` verify. `fnptr_filter.c` and its error twin also in C++20.
- True as the pages say: a wrong function in an unused global, table or member is reported; a plain-type call tells nothing about the value; an external `hook` needs a test and a `static` one starts null; `static struct ops` needs a test; a copy of `head` works in a `check` (and its wrong twin fails); `head = create()` as an initializer; `push(&head, i)` in a loop fails; `&p`, a kept `&head`, a conversion between two contract types, a callback that takes a callback, `qsort` and `atexit` are refused; `steps[2 - 1]` as a value is refused (as a direct callee it is accepted and verifies: the front end did not fold it).

## Not determined / not run
- `run_tests.py`, lint, `check.sh`, the self-test and the docs build. C++20 for the page probes, except those named.
- Claims on the memory page that I did not probe: two whole-table reads in one expression, the typedef declared twice, the cost of many `static` locals [I, from the record and earlier audits].

About 120 Silicon runs, at most 2 at a time through `memrun timeout 300`; none timed out. No process of mine is left, nothing was written in the repository, no advisor, no agents. No report file (harness rule): this hand-back is the only copy. Probes: `/tmp/claude-1000/s/390942999864/scratchpad/d/` (`src/`, `out/`, `sil_r_c23.txt`, `sil_2.txt`).

