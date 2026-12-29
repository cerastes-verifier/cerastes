edg-backend, Step 0, report 1 (2026-12-29T15:25:49Z). Code: items 1 to 3 done, item 4 RUNNING, item 5 done. src/ not edited.

MAIN FINDING (scope: §2, §3 "The heap (C)", Context, the _heap flip). There is no heap block of several structures to open.
Measured on S/frozen/base (probes S/edg-backend/probe/, --cerastes_verify_selftest=silicon_timeout), with and without `const`:
- `malloc(n * sizeof(struct s))`: refused for EVERY structure ("a counted allocation of structures (M8, decision 0065
  items 1 and 20...)", encode.cpp 50318-50323 in counted_size; pinned by reject_malloc_count_struct.c).
- `malloc(2 * sizeof(struct s))`: refused ("a literal count: M8"). `calloc` of a count: refused for every type.
  `realloc`: call_without_contract. `owns_block(p, n)`: vlibc's own two-argument form, refused in a program.
- So the net at 50519 is unreachable for structures (counted_size refuses first), and the pin
  const_mem_reject_array_heap.c is refused today by the LITERAL-COUNT rule (L17), not by a const gate: it cannot give
  `verified` after Part E; §2's flip rule should not list it (7 pins reach a const gate at most, not 8).
What I would do: strike the heap view from Part E (§2 row, §3 "The heap", the Context sentence, the page), leave 50519 and
the _heap pin alone. A C heap block of ONE structure with a member array of such structures (`malloc(sizeof *s)`) is the
heap form that does open (through struct_info). Orchestrator's decision (scope).

OTHER THINGS §1 / §3 LEAVE OUT OR GET WRONG (encoder)
1. A second net, not in §1: apply_owning, encode.cpp 9822-9830, refuses `cerastes_owning(n)` over const-member elements
   (measured, with a body and without). §1/§3 speak of 11077's implicit range atom, which is unreachable while 9822 stands.
   §2 does not list the counted `owning` parameter. Question (scope): open it (C only; with a body it is
   `p == NULL || owns_range(p, n)`, without one 1552 refuses it) or keep it. Default until answered: keep 9822.
2. Quantifier and `pure` arguments: the encoder has no test of a `const` leaf at the argument (by reading); today the
   declaration and range nets close it. Once array_vtype opens, a named local or global array of such structures may be an
   argument. I will refuse it in the encoder (interface note O2) until table T-F says which forms open (1558). A getter on a
   pointer to ONE such object is accepted today and must stay.
3. §3 "Which arrays" lists "a row" among an element's const leaves. Item 7's test (const_element_struct_reason, 24572)
   refuses an element with a row member even in a `const` array (measured: const_arr_rowmember.c). The positive list at
   array_vtype 1405 should be that function's answer, unchanged: cells and one-dimensional array members of cells.
4. has_new_pointer_cells (24704): confirmed by reading; an array not `const` as a whole answers false, so
   array_initializer (6294), and the static-storage reader (25982), would take a front-end constant for a `T *const`
   element member. The fix is `vir::has_const_leaf(t)` for an array too. A structure holding such an array already answers
   true (has_const_leaf recurses through arrays). Cannot be probed before the net opens.
5. A pointer to a row of such structures goes through array_vtype (row_pointer_vtype 910) and stays refused afterwards by
   vir_row_of_structures, with the matrix text instead of the const text (by reading).
6. No other change needed, by reading: the freeze decision at 54709 already gives (frozen, members) for an array local and
   places C's freeze at a declaration without an initializer; a `const` member holding such an array stays refused
   (const_member_form, 26661); memset/memcpy over structures are refused by byte_range for every structure (measured).
   1552: the test goes before the early return in reject_unchecked_const_reads, over vir::contract_atoms(f); its callers'
   condition (bodiless or contract type) is the checker's.

BUILD. s1 to s4 deleted. `bootstrap.sh --build-only` rc=0 (S/edg-backend/bootstrap.log). Submodules at their pins.
TOOLS. S/tools (README); shellcheck clean. Dropped session 5's scripts tied to its commits. baseline.sh and proof.sh now
derive the refusal record from the raw outputs (rejrecord.py), one verifier run for each test and mode instead of two.
Watchdog (session 4's, this worktree only) pid 1151339, 24 h from 15:18Z; logs S/watchdog.log, S/memory.log.
BASE. S/frozen/base of ff9789120b (README 15:20:27Z), sources S/base-wt.
BASELINE (S/base/, logs S/base-logs/; detached, survives this agent):
  nice S/tools/baseline.sh base ff9789120b 8 2
  self-test: rc=0 in 47 s, 12402 files (S/base/st). Regeneration: running, 2404 of about 19700 .vpr at 15:25Z (S/base/vpr).
  Then rejtexts (S/base/rej-out) and rejections.txt, 2 verifier jobs: NOT YET RUN; duration not known. Each step writes a
  line to S/base/steps.txt; done when it ends with ALL. Counts of refusals: not yet available.
No counsel call. OPEN: the two scope questions above; the baseline's end (check S/base/steps.txt; a rc != 0 line needs a look).
