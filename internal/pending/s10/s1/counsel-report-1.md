# counsel, batch 1 (S10 session 1): four questions. Two answered (Q1, Q2: spawn both), two are the owner's (Q3, Q4), with the default to send

**Do first.** Plan §3.4: "No Mythos spawn after the last area closes." A5 is the last open area. Spawn both reserves (or log that you do not) BEFORE the commit that closes A5; hold that commit until both have handed back.
Each spawn: no `model` argument, the three checks of §3.2 at its hand-back, and a confirmation round of its own (§3.5).

## Corrections to the brief (the sources win)
- Unsound bug files: **six** (0001, 0002, 0005, 0007, 0008, 0009), not seven; **five** of them are the front-end class.
- "138 hypotheses, no unsound" is A2 to A5, four areas, and A5's confirmation is still running: do not log it as confirmed yet.
- Q1's open list is partly out of date. A6's confirmation has done: types in both modes (about 250 facts), macro *presence* in C++20 (`ungated-true-c++20.txt`), the pragmas (H17). Left of the differentials: macro *values* in C++20.
- H24 (the `__wf` gate, `lower.cpp` 1040 to 1046) is no front-end reading: it belongs to Q2's instance.
- A1's H35 rests on a callee with a body ("lifetime at its return"); a callee without one was not run.

## Q1. Settled: (a), one spawn, under condition (ii), but narrowed
- **Soundness:** no content in the choice itself; the class it sweeps is unsound.
- **Why a spawn:** 0001 and 0002 do not depend on the host. They hit gcc's C builds on Linux too (by reading), and they were met by CH2O's programs and a text search, not by an attack. What EDG drops *without* a warning is covered by nobody
  (`corpus/confirm.md`, last paragraph), and no later session may use Mythos (2401).
- **Why narrowed:** 0007 and 0008 are closed by a measurement on the host (`A6/confirm.md`, "Causes behind several"): a script of the fix part. A Mythos run on more macro names finds more rows of a known list.
- **Not (b):** the fix part closes what is known. **Not (c):** C++ has hard errors for most of these, and Q2 needs the other spawn.
- **The briefing says "settled, do not repeat":** every macro and pragma difference; sizes of library types; attributes (allow-list, `encode.cpp` 72); #925, #1609, #520, #951 and the table in `corpus/confirm.md`; the 401 constant expressions; lexical forms; `_Generic`, `_BitInt`, bit-fields,
  own `restrict`, `[static n]`, multi-character constants (refused).
- **It also gives these traps:** a class is a finding only if the gcc or clang binary acts on it (give the assembly or a run); run the build without sanitizers too (ASan hid F-A6-04 in clang); one question a program (one refusal hides others);
  EDG's own errors come before cerastes's gates; gcc at `-O0` and `-O2` both (0002 shows at `-O0` only).
- **Rank first:**
  1. *Below the warning level:* what EDG reports only as a remark (`es_remark`, `pos_remark`: 103 `es_remark` lines in its sources; `decls.c`, `declarator.c`, `expr.c` have most) or under the driver's own `--diag_suppress` list (`verify_main.cpp` 708, 718), and then drops or changes.
  2. *Redeclarations in C:* a later or block-scope declaration that changes the entity for gcc and not for EDG (`static`/`extern`/`inline`, `noreturn`, `_Alignas`, an array bound or qualifier in the composite type, a tentative definition). 0002 is one of these.
  3. *Qualifiers moved or removed* without #925: through `typeof`, a typedef of an array or function type, a cast, a conditional's composite type, a compound literal, a `const` or `volatile` lost before the encoder's refusal can see it (0001's mechanism: TQ_NONE before `encode.cpp` 42589).
  4. *Layout the user writes:* `_Alignas` that is too small (#1160, `layout.c` 734, 5060: not checked), C23 `enum e : T`, a flexible or empty member, a structure's tail; `sizeof` and `offsetof` against both compilers.
  5. *The SDK read in non-strict form* (no `__STRICT_ANSI__`, target 14.0): a declaration, an inline body or a typedef that differs and verifies; with it `-D` forms (H26) and macro values in C++20.

## Q2. Settled: (a), the second spawn, under condition (ii) (0005's class), from A1's `state.md`
- **Soundness:** as Q1. Silicon backs permissions; it does not back an `unsequenced` row, so a missing one is silent. This is the one area where a missing row was found.
- **Why not (b):** the auditor's breadth already ran ten positions of `live`. What is left is a search over `lower.cpp`, not a table. **Not (c):** it would leave the class with one program's shape searched.
- **Scope:** sequencing gets at least two thirds. Then H24. Then the null test of a formed address (22183). Leak, overflow and flags only with what is left: A3, A4 and A6 attacked them (A6: 1,140 functions, no row missing).
- **"Settled, do not repeat":** 0005 and its table; A1's sweeps s4 and s5, H21 to H24; A2's `h19_unseq`, `h30_unseq_block`; A6's `spec_seq.txt`; instances beside anything (refused, 0069 item 4); two sides of a structure copy with an effect (refused, `encode.cpp`, `copy_struct`, `unsequenced_calls`);
  blocks with array parts of structures or rows (stopped, `lower.cpp` 10602).
- **It also gives these traps:** the compilers here run operands left to right, so write the harmful order so that `=` or C++17 gives W1, else W3 with the clause; a wrong order written first is an error or status 3 and hides the hole: try both orders; a new program of 0005's cause is one line, a second *cause* is the finding.
- **Map to hand over:** records are made at six places only: 8786 (`ptr_use`), 21553 (`mem_read`), 21654, 21831, 26748 (a call), 28272/28292 (the statement's store). Anything that reads or ends an object elsewhere has no record.
- **Rank first:**
  1. *A structure value's pointer leaves* (`struct_ptr_uses`, 26777: a `lifetime` row, no `lv` record): a structure returned by a callee **without a body**, or whose leaf is live by another route than `cerastes_live`, beside a `free`. If it verifies, it is a second cause, and an `lv` atom for calls (0005's likely fix) would not close it.
  2. *The skip for equal keys* (21461: no row, "the static rule leaves no such pair"): two accesses with one key that the static rule does not see: a structure read whole beside a write of its member, `s.a[0]` against `s.a[i]`, a global by name and as an argument.
  3. *One C expression lowered as several statements:* `accs_.clear()` (28222) forgets the earlier part. Hoisted temporaries, compound literals, initializer lists in C23, `return`, conditions of loops and `switch`, `?:` arms (27192 rewrites owner and dependency).
  4. *`order_rel` (21081) says "ordered" when C does not:* the `after` shortcut (21086), two writes with a call on the way (21106), compound assignment through a call's result, nested `&&`, `||`, `?:` and comma.
  5. *A callee's record misses what its contract takes:* the gate at 26479 and `memory_fields` (20867) against the atoms written after it (guarded, string, `owning`, marked, function-type and global sites); a disagreement also loses the snapshot (`needs_snapshot`, 21061).

## Q3. The owner's: F-rule, with a narrower default than the brief's
- **Soundness:** unsound as it stands (W1); every option below but the status quo fails closed.
- **Why F-rule:** §3.7 makes a silent rule text an owner question, and 2412 repeats it. Your reading is right: the page promises the built program (`verifying.adoc` 1758), record 0011 item 4 speaks of macros.
- **The bug file misses the nearest rule.** Record 0083 item 7 governs sizes of *library classes* in C++: a size that no row of `scripts/stdlib_values.py` stands behind is refused. C is exempt in the code (`reject_uneven_size` returns at once for C), and `max_align_t` is no class here. Cite it in 0009, "Records".
- **Options to send:** (a) *recommended:* 0083 item 7's principle for C's and the platform's headers: a type declared by a system or compiler header has a size only if a row, compared on this host with gcc and clang, stands behind it; the confirmation's `ty.py` (about 250 facts) is the first list (it stands only in `build/s10/confirm/A6/`, which git ignores: copy it to `internal/pending/s10/eval/A6/`). (b) Refuse only `va_list` and `max_align_t`, and keep the
  comparison as a check. (c) Leave it, stated on the page.
- **Build order on (a):** the two types first, as a commit of its own; it closes every known program. The general part may move a verified test to a refusal: that is an `expect:` matter, so the fix session measures it first.
- **Traps for the fix:** refuse the *type*, not `sizeof`: `alignof`, `typeof`, an own typedef, an array, a structure with a `max_align_t` member (only the `va_list` member is known to be refused, `n10`), `malloc(sizeof ...)`. The right layout of `va_list` is a change in `third_party/edg`: a stop.
- **Brief's default:** the same direction, but "every object of a type" would refuse `FILE *` or `size_t` objects that carry no size into the proof. Limit it to what reads a size, an alignment or an offset.

## Q4. The owner's, and now, not at the close. (a) is not the right default
- **Soundness: unsound by the plan's letter.** §3.1: a verified program with W1 ("a contract that runs reports it") is always a finding unless a known entry names that very program. None does. No wrong behaviour of *code* is shown.
- **So:** file it as 0010 (F-rule; "by design of record 0037 item 12"), push it at once (§3.5, §3.7). Session 1 builds nothing, so no timer runs; "nothing changes until he answers" is a fact about today, not the recommended answer. §3.7 and handoff §4 ask for the fail-closed one.
- **Your (b) is too wide.** Record 0037 item 12 says why there is no row: `ensures(r, r == p || r == q)` would always be reported. A row for every `==` brings that back and would hit existing `expect:` lines.
- **Recommend (c) instead:** ask code's one-past-the-end row only where a *proved* clause relies on two pointers being **different**: `!=` in a positive place, `==` under a negation, and both where the comparison is a value (`r == (p == q)`). Identity in the model implies C's equality, so a proved `==` is never false in the run.
  It closes `id_requires.c`, leaves `r == p || r == q` alone, and the classifier by polarity exists (item 12, amended by 662 and 663).
- **For its text:** it applies to a `requires` at the call, an `ensures` at the `return`, and a `pure` function that compares pointers, applied in either; comparisons with null are exempt. Reported where 2414 puts such rows. S23 is changing the same comparisons (record 0090), so it is built after `git merge s23`, in S10 session 2.
- **With (a), (b) or (c):** `annotations.adoc` 219 ("For a function with a body that is safe") and the list of differences in `ordinary-compilers.adoc` (about 309) do not mention this; name the program there.

## Checked
Read: plan §1 to §5.1; the state log; `s10-fixes.md`; the hand-backs and confirmations of A1 and A6, A5's hand-back, the ledgers of A1 and A6, the corpus confirmation; bugs 0005, 0007 to 0009; records 0011, 0028, 0037, 0083 at the items named; `lower.cpp` and `encode.cpp` at the lines named.
`src`, `include`, `scripts`, `third_party` are unchanged since `16b59a7724`. The five hypotheses of each list are from reading; none was run.
Taken from you or the reports unverified: every run and witness; that Linux is unaffected by 0007 to 0009; the token counts.

## Needs
- For Q3: does a structure with a `max_align_t` member verify? One run of a variant of `n10_va_member.c` (by the confirmation's holder).
- For Q4: how many tests hold a relied-on `!=` of two pointers in a contract with a body. The fix session's regeneration gives it; the owner should see the number before code lands, not before he answers.
