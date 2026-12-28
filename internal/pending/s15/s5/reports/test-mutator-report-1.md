# test-mutator report 1 (S15 session 5): question 1540, table T-F of Part M, the drafts

**Outcome: all three parts done.** `$S` = `build/s15/s5` of the worktree.

1. **Question 1540** [R: `$S/test-mutator/t1540.log`: `118 passed, 0 failed`, native-ok clang 31 / GCC 31]. In the tree: `negative/const_array_reject_ptr_global_init.c` (now `error permission @ L13`; the `// <- here` moved with it), `memory/const_ptr_init_scalar.c`, `negative/const_ptr_init_scalar_wrong.c`; `negative/const_stat_scalar_reject_ptr_global_init.c` deleted by `rm` (not staged). No `twin:` line pointed at it. Run with them: the 18 other `const_ptr_init_*` positives and 10 negatives, both modes, on a frozen copy of BUILD-READY's binary. `tests 1540 done` is in `$S/P-READY`.
2. **T-F** (`$S/t-f.md`, no run) [I, predictions from item 10 as filed]:
   - `reject_struct_const_member.c` L8 -> `verified` (then it must leave `negative/` and get an `error` twin). High.
   - `struct_array_reject_members.c`: the `const int a[4]` row goes, the file stays `rejected`. **It is L26, not L31** as the plan and my briefing say (L31 is the `volatile` member) [R: grep].
   - `fnptr_cell_reject_const_member.c` L16 -> `verified`. `fnptr_node_reject_const.c` L13 -> C `verified`, C++ open (heap).
   - **A fifth pin the plan's §2 does not list:** `const_arr_reject_element_leaves.c` L39 (`const int x` in `struct fixed`) goes or moves to L62. An `expect:` line: needs the owner's word.
   - No VIR self-test case is affected (`vir` has no const flag on members); no `verified` test has a `const` member.
3. **Drafts** (`$S/test-mutator/m/`: 17 positives; `m/negative/`: 80 files; written by `$S/test-mutator/gen.py`, pre-registered, NOT run through the verifier) [R: `native.sh`: positives compile with `-Wall -Wextra -Werror` under gcc, g++, clang (not clang++) and exit 0; negatives pass `-fsyntax-only`; `parse.sh`: the front end prints only the warnings listed in headers]. gcc here is 15, not the harness's gcc-16.

**For item 10's amendment (each is a prediction marked UNSURE in a draft; decide before the first run):**
- a. **A caller forgets a `const` member over `owns(*p)`.** A local holds the leaf at `write / 2`, the atom "asks and gives the const share", so the lend gives everything away and the value survives only if the callee's `ensures` says `p->id == cerastes_old(p->id)`, though no callee can write it. `const_mem_lend_owns.c` restates it; `..._forgets.c` predicts `check`. Is that wanted, or should the caller keep a part (or the lowering state the equality)?
- b. What `owns(p->id)` over a `const` member asks: drafts assume `write`, so the call fails `permission` (`const_mem_lend_member_owns_const.c`).
- c. A `goto` or `case` past a declaration of such a structure: drafts assume `rejected unsupported_statement`, as for frozen locals (`const_mem_reject_goto.c`, `_case.c`).
- d. C++ heap: the refusal's tag and line (`const_mem_reject_cpp_heap.cpp` guesses `unsupported_expression` at the allocation).
- e. In a heap block, `owns(*p)` gives a callee the share only, so a store that C allows fails (`const_mem_heap_callee_store.c`, `permission`; fail closed).
- f. `const_mem_reject_forall.c` (M4.5e3's pin) guesses `unsupported_annotation`; `forall_argument_mismatch` is also possible.
- `memset`/`memcpy` over a whole structure are `byte_range` today whatever the members (record 0075 item 12): those six drafts are refusal pins, not Part M twins.
- For edg-backend: in `struct_info` the `const` branch stands before the `volatile`/`_Atomic` one (both for members and array members); removing it must leave `const volatile` refused (`const_mem_reject_volatile.c`).

**Incident:** my first 1540 run had `timeout 560`, was killed (output lost, buffered) and left one verifier run with its z3 alive in my scope `run-p1033508-...`; I stopped that scope and reran unbuffered. Nothing of mine is running now.
**Counsel calls:** none. **Not done:** `scripts/viper_mutate.py` (not in this briefing). State: `$S/test-mutator-state.md`.
