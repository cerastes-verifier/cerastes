# S12 survey: records, tests and docs (read at main `849b4b64`)

No s16 branch remains. S16 is merged (`internal/handoff.md:1`, `:30`), so its lane B loop changes are already on main. [read]

**Shorthand used below:**
- `D/` = `/home/matt/Documents/cerastes/cerastes/internal/decisions/`
- `T/` = `/home/matt/Documents/cerastes/cerastes/tests/memory/`
- `N/` = `/home/matt/Documents/cerastes/cerastes/internal/notes/`
- `P/` = `/home/matt/Documents/cerastes/cerastes/doc/modules/ROOT/pages/`
- Record numbers stand for the full file names.

**Limits of this survey:** nothing was run. Every statement about what happens under the candidate is [inferred].

## 1. Records

### Must be amended, or limit lifted

| Place [read] | Sentence (short) | Verdict [inferred] |
|---|---|---|
| D/0038:22-23 (status, S28 F3 / B4) | "a `return` (or an outward `goto` …) inside a loop gives the loop the automatic invariant whenever the function holds a place" | The rule stays and is redundant for `return`. Its reason needs a pointer. |
| D/0038:74-77 (item 3, "When") | "the loop's body holds a `return` or a `goto` to a label outside … their scope exits and the `ensures` permission checks … run inside the Viper loop body" | **Amend.** The reason is false for `return` and still true for an outward `goto`, whose scope exits stay at the jump. |
| D/0038:131-132 (item 4) | "On a `break`, `return` or outward `goto` path Silicon checks no invariant … reported at its own later scope exit" | Stays true |
| D/0038:169-176 (item 7) | "At a `break`, `continue`, outward `goto` or `return`, lowering writes … the scope exit"; "the exit at the jump is the first and only failure of its path" | **Amend.** For a `return` in a loop the rows are written in the landing block. The reported position stays the `return`. |
| D/0038:224-226 (Consequences, N2) | "a `return` inside a loop whose `ensures` returns it, are reported (`permission`), a false alarm" | **Limit lifted** for the `return` half. The half about an access inside the loop stays. |
| D/0040:324-325 (Consequences) | "the three pinned false alarms of 0038's Consequences are gone (question 68)" | Pointer: the `return` case no longer needs the written atom. |
| D/0047:264-267 (item 7, "At the function's end") | "a `return` inside a loop runs its postcondition rows inside the Viper loop body, which sees only the invariant, never the frame" | **Amend the reason.** The rule (one leak row after the end label) stays. |
| D/0047:7-8 (status, B1) | "a `return` inside a loop that sees only the invariant" | History; leave |
| D/0056:279-286 (item 11) | "cells are left out only … when the loop's body and step have no `return` … and no `goto` to a label outside" | Redundant but harmless for `return`; still needed for `goto`. Pointer. |
| D/0071:145-147 (item 8, "Loops") | "no fold on demand runs in an ordinary loop, except on the path of a `return` inside it, which leaves the loop" | **Amend.** The fold now stands outside every loop. |
| D/0071:147 | "A `return` leaves its loops and meets the function's end rows" | Stays true, now literally |
| D/0071:206-209 (item 14, As built) | "a fold on demand on the path of a `return` inside an ordinary loop does not make the loop a predicate loop" | **Amend.** The lint exception becomes dead for emitted Viper. |
| D/0071:259-262 ("Listed limits", D4) | "a `return` inside a loop that does not carry what the function's `ensures` hands back … `permission` … home M8" | **Limit lifted** |
| D/0073:18 (Q-4) | "a `return` inside a loop becomes a new flat row before M4.8 (S12)" | Pointer: done |
| D/0073:238-239 ("Listed limits") | "a `return` inside a loop (S12)" | **Limit lifted** |

### Pointer only (the order of rows and jump changes)

- D/0012:112-114 (item 9): "asserts each user `ensures` clause at the `return` …, then jumps to a label at the end of the method". In a loop the jump now comes first. [read]
- D/0014:14: "a `return` is `goto l_end`". It becomes a `goto` to a landing label. [read]
- D/0015:61-64: the lint's list of gotos (`goto l_end` among them). Landing jumps are outward and forward, so the rule admits them. [read; inferred]
- D/0015:68-69: "each `return` and its closing brace get `assert false`" (`noreturn`). Decide whether this row also goes to the landing block; it holds no permission, so either place works. [read; inferred]
- D/0032:142-145 (item 8): "A `return` computes its value first, then leaves the scopes, then checks the postconditions". The order is kept. [read]
- D/0032:165 (item 10): the row "a `return` inside a loop while a cell … is live" was already lifted by 0038 (D/0032:198). [read]
- D/0064:1839-1842: "the scope-exit rule reads the rows before every `goto l_end` and before the end label". See the lint risk in the last section. [read]

### Stays true, no edit

- D/0013:81: a loop left by `return` is a `goto` out of the Viper loop.
- D/0014:127: code after a loop left only by `break` or `return`.
- D/0037:198-208: the order of the return rows.
- D/0044:89: results are assigned before the exits and postconditions.
- D/0052:152-158: owners at a `return`.
- D/0055:302-303.
- D/0069:88-89: instance rows "at the `return`"; the reported position is unchanged.
- D/0070:139-161 (item 11): does not mention `return`.
- D/0075:324: "a call followed by `return` inside a loop qualifies".
- D/0075:449-451: "A holder asserts its groups at every `return`".
- D/0075:534: "a loop carries the groups its function holds". It is stated without a `return` condition. I found no sentence in item 10 (b) (D/0075:396-403) that ties groups to a `return`.

**No sentence about a `return` in a loop** turned up in 0040 item 5 itself (D/0040:193-262), 0054, 0055 item 7, or 0065 items 19a-19d.
- The 0040 link comes only from the tests' `Pins:` lines and the Consequences.
- For 0054 and 0065 this rests on grep, not a full read.

### Natural home

- An amendment of **0038 items 3 and 7**, plus its Consequences. 0038 owns scope exits at jumps and the `return` trigger.
- 0012 item 9 owns the return sequence and 0037 item 10 the permission rows, but neither owns "in a loop". Give each a dated pointer. [inferred]

### Numbers [read]

- main: 0075. m5b: 0075. m4.7: 0076 (`0076-function-pointers.md`). A new record would be **0077**.

### Evidence already filed

- `internal/il-inventory.md:5698-5707`: with a cell not in the invariant, `break` returns the permission and the value after the label (`p1_break_ok.vpr`), while `p1_return_unframed.vpr` fails inside the body. This is the spike basis for landing blocks. [read]
- `internal/il-inventory.md:5770-5777`: S28 F3. `:7658`, `:7673`: the leak row after `label end` sees the frame. [read]

## 2. Tests

A read-only scan of `tests/memory`, `tests/scalar`, `tests/vlibc`, `tests/long` and the doc examples matches your 57 files. It also hits two C++ lambda examples whose `return` belongs to the lambda.

### (a) False-alarm pins and mended forms

| Test | expect / twin | C | Candidate |
|---|---|---|---|
| T/negative/own_list_limit_ordinary_loop_return.c | `error permission @ L29`; twin `own_list_loop_return_after_ordinary.c` | correct | **flips** |
| T/negative/own_list_limit_loop_return_frame.c | `error permission @ L30`; twin `own_list_loop_return_frame_mended.c` | correct | **flips** |
| T/negative/loop_reassigned_param_return_no_atom.c | `error permission @ L18`; twin `loop_reassigned_param_return.c` | correct (`q = p; p = q`) | **flips** |
| T/own_list_loop_return_frame_mended.c | verified (mend: `return` after the loop) | correct | stays |
| T/own_list_loop_return_after_ordinary.c | verified (mend; line 5 says the first draft returned inside the loop) | correct | stays |
| T/loop_reassigned_param_return.c | verified (mend: written `cerastes_owns(*p)` in the invariant) | correct | stays; the atom becomes unnecessary |

No doc example pins this false alarm. The two doc examples with a `return` in a loop, `memory/leave_block.c` and `memory/pointer_arithmetic_contract.c`, both verify. [read]

### (b) The 30 negatives

"Loop rows" means the expected error comes from rows of the `return` inside the loop.

| Test | Error | Loop rows? | Status |
|---|---|---|---|
| array_for_init_post | postcondition L20 | no (final return) | true, keeps |
| array_loop_nested_post | postcondition L36 | no (final return) | true, keeps |
| array_loop_return_keep | lifetime L21 | yes, scope exit | true, keeps |
| forall_search_wrong | postcondition L23 | yes, end row | true, keeps |
| forall_sorted_loop_reversed | invariant-preserved L19 | no | true, keeps |
| heap_loop_nested_return_leak | leak L36 | no (row after `l_end`) | true, keeps |
| heap_loop_return_leak | leak L28 | no (row after `l_end`) | true, keeps |
| jump_return_loop_cell_consumed | lifetime L20 | yes, scope exit | true, keeps |
| loop_cell_declared_after_post | postcondition L16 | yes, end row | true, keeps |
| loop_reassigned_param_return_no_atom | permission L18 | yes, end row | **false alarm, flips** |
| loop_return_owns_consumed | permission L20 | yes, end row | true, keeps |
| loop_return_param_cell_consumed | lifetime L20 | yes, scope exit | true, keeps |
| own_list_limit_loop_return_frame | permission L30 | yes, end row | **false alarm, flips** |
| own_list_limit_ordinary_loop_return | permission L29 | yes, end row | **false alarm, flips** |
| own_list_loop_handover_then_return_leak | leak L47 | no (after `l_end`) | true, keeps |
| own_list_loop_return_open_leak | leak L42 | no (after `l_end`) | true, keeps |
| own_list_loop_return_two_deep_leak | leak L48 | no (after `l_end`) | true, keeps |
| own_list_site_handover_after_loop_leak | leak L86 | no (`g2`; the return in a loop is in `h`) | true, keeps |
| owning_field_loop_local_drop | leak L22 | no (store row) | true, keeps |
| owning_field_loop_local_written_drop | leak L23 | no (store row) | true, keeps |
| owning_field_loop_plain_struct_uninit | uninitialized L30 | no (final return) | true, keeps |
| owning_field_loop_return_leak | leak L31 | yes, owner exit row | true, keeps |
| owning_field_loop_return_nested_leak | leak L36 | yes, owner exit row | true, keeps |
| owning_local_break_leak | leak L23 | no (`break`) | true, keeps |
| owning_local_continue_leak | leak L24 | no (`continue`) | true, keeps |
| ptr_spec_mut_range_offset_loop_read_holder_wrong | invariant-entry L13 | no | true, keeps |
| ptr_spec_range_offset_loop_invariant_wrong | permission L13 | no (invariant framing) | true, keeps |
| range_loop_element_unframed | permission L25 and invariant-preserved L25 | no | true, keeps both |
| range_loop_search_post | postcondition L16 | yes, end row | true, keeps |
| struct_literal_object_after_iteration | lifetime L25 | no (comparison) | true, keeps |
| scalar measure_loop_return_not_decreasing | termination L14 | no | true, keeps |

- The table has 31 rows because your list names 30 memory tests plus the scalar one. [read]
- Statuses are read from the source and the `Pins:` lines; "keeps" is [inferred].
- **Rerun first:** the nine true errors marked "yes". Their rows move, and the reported line must stay at the `return`.

### (c) Positives written with a workaround

- The three positives in (a) are the only ones found whose comments say so. [read]
- I found no test with a `(void)p;` inside a loop placed there for this limit, and no flag-plus-`break` form with such a comment. The `(void)x;` lines inside loops belong to unrelated rejects and leak tests.
- This rests on comment and pattern searches. A workaround with no comment would be missed.
- `(void)s;` in the two `stack_probe` tests stands before the loop, so it is not the mend `N/s12.md:13` describes.

### (d) Rules for a new test file (`/home/matt/Documents/cerastes/cerastes/tests/README.md`)

- **Header grammar:** `:41-66`. Header lines must come before the first line of code: `:43-46`, `:123`.
- **`expect: error`:** one line per error, an exact match, no extras: `:71-78`. `verified` stands alone except for `native-ok` and `frontend-warning`: `:68-70`.
- **`mode:`** `:119-121`; `.c` defaults to c23. Dual-mode rule for `.c`: about `:441`.
- **`native-ok`** is required on every positive in `tests/memory`: `:652-662`. No code only the verifier sees: `:667-670`.
- **Twin rule:** `:129-131`, `:898-911`. A test under `negative/` must expect at least one error; `verified` there is a header error: `:913-916`.
- **Reverse rule:** every positive must be named by an `error` twin in each of its modes, or carry `// twin-exempt: <reason>`: `:918-934`.
- **`// Pins:`** is mentioned only for `rejected` tests, `:939-943`. "Pre-registered" is not defined in the README; it is a convention of the files (line 5 of most tests).
- **Naming:** no written rule found beyond the paths in `:904-905`.

## 3. Docs

### User pages

- **P/memory.adoc:2895-2897** (under `#owning-lists`, `:2676`): "a `return` inside a loop, when the function's `ensures` hands back something the loop does not carry (a list, or a block of the `requires`): `permission` at the `return`; return after the loop instead." **Delete.** This is the only passage found that states the limit or its mend. [read]
- P/memory.adoc:2051-2059: a reassigned parameter "takes nothing into a loop by itself … Without it, an access inside the loop is reported as `permission`". It speaks of an access, not a `return`; stays true. [read]
- P/memory.adoc:1996-2004 (what a loop gets), `:2091-2094` (leaving a block), `:2329-2333` (owner lifetime end), `:2716-2718` (closing a node at a `return`): stay true. [read]
- P/error-messages.adoc:429 and P/annotations.adoc:1140 link to `#owning-lists` as "a listed false alarm", but for termination, not this limit. [read]
- No tutorial page states the limit.

### `/home/matt/Documents/cerastes/cerastes/internal/encoding.md`

| Lines | Content | Action [inferred] |
|---|---|---|
| 370-372 | Returns: "asserts each `ensures` clause …, and jumps to `l_end`. The end of the body appends …, then `label l_end`" | **amend** (main home of the new text) |
| 405 | scope exit: "`return` after its value and before the postconditions" | pointer |
| 442-444, 457 | the loop trigger "or the function holds a place and the body has a `return` or a `goto` out of the loop" | rule stays; fix any reason given |
| 463-466 | Jumps: "A `return` exits every open scope as before" | **amend** |
| 768-772 | owners at an exit | stays |
| 1099 | arrays carried under "`return`/outward `goto` while something is held" | stays |
| 1541-1543 | the emitted example ending in `goto l_end` / `label l_end` | check |
| 2399 | D7: "or in a `return`'s tail" | pointer |
| 2400 | the lint's loop rule: fold on demand admitted "in the tail of a `return`" (`return_tail_reaches_end`) | **amend** |

## 4. Notes

- `N/s12.md:7-13` (limit and mends), `:15-18` (diagnosis), `:20-35` (what planning decides): closed by the row. The candidate removes decision 1 ("what a loop carries"), and decision 2 is answered because predicate loops get the same landing blocks. [inferred]
- `N/m8.md:503-505`: "**Listed limit** (M8): a `return` inside a loop that does not carry …": **close**. [read]
- `N/m8.md:545-546`: "a `return` inside a loop is the row S12": update. [read]
- `N/s14.md:43`: "`break`, `continue`, a `return` inside the loop (S12), nested walks": update. A wand held by the loop would be in the state at the landing block. [read; inferred]
- `N/s9.md:260-261`: the null fold is required for any in-loop block "but a `return` tail": the exception becomes moot. [read]
- No matching items in `s13.md`, `s15.md`, `m4.8.md`, `m4.7.md` (main's copy), `standing.md` or `process.md`. [grep]
- Outside `notes/`: `/home/matt/Documents/cerastes/cerastes/plan.md:201` and `:226` (the S12 row, whose text assumes `ensures` sites are carried through loops), `internal/handoff.md:64`, `internal/questions.md:1750-1754` (Q-4).

## 5. Live branches

| Branch | lower.cpp | check.cpp | lint_viper.py | Total |
|---|---|---|---|---|
| m4.7 | 462 lines changed | 1,490 | 2,439 | +4,289 / -102 |
| m5b | none | none | none | none |

**m4.7 in the functions S12 touches** (three-dot diff) [read]:
- `ret()`: **changed**, one insertion after `postconditions(s.loc, out);`: `if (fn_.f->fn_dispatch != nullptr) { leak_row(*fn_.f, out); }` (hunk `@@ -22807,6 +23084,10 @@`). About 70 new lines (`in_dispatcher`, `each_check`, `function_type_rows`, `dispatcher_rows`) stand right before `ret()`.
- Function epilogue: **changed**, the same insertion after `postconditions(f.end_loc, m.body);` (hunk `@@ -34467,6 +34787,10 @@`). `prologue(...)` is now conditional (hunk `@@ -34432,7`).
- `postconditions`, `scope_end`, `leave_to`, `exits_of`: a grep of the diff finds only context lines, so no change to their bodies.

On main they stand in `src/vir/lower.cpp` at `ret` 22743, `postconditions` 25053, `scope_end` 6009, `leave_to` 22430, `exits_of` 25323, `struct_local_framed_in` 5340, `loop_places` 26498.

**Merge outlook** [inferred]:
- Two small textual conflicts are likely, in `ret()` and the epilogue.
- m4.7's lint requires a dispatcher's `label l_end` to be its last statement. Dispatchers hold no loop, so they get no landing block.
- m4.7 also changes `P/memory.adoc` (about 123 lines) and `encoding.md` (73). It does not touch 0038, 0071 or the three pins.

## Risks found on the way (for the lowering survey)

- **Lint, array scope exits** (`scripts/lint_viper.py:10038-10059`). The rule walks the text in order and needs an exhale of each array before every `goto l_end`, resetting after each one. Landing blocks in sequence break that textual assumption: a landing block for a `return` that does not leave a given array has no exhale of it, so a correct program could be refused. [read; effect inferred]
- **Fall-through into the landing blocks.** A `void` function's fall-through needs its own `goto l_end` before the first landing block. For a non-`void` function, the same lint rule expects the missing-return `assert false` directly before `label l_end` (`:10046-10053`). [read; effect inferred]
- **Outward `goto` keeps the old limit.** Its scope exits still run in the loop body, so 0038 item 3's trigger and 0056 item 11's exception must stay for it.

## Predicted flips

All three go from `error permission` to `verified`, in both modes:
1. `T/negative/own_list_limit_ordinary_loop_return.c` (L29): the site over `s` is in the frame, which the landing block sees.
2. `T/negative/own_list_limit_loop_return_frame.c` (L30): the same, from a predicate loop; `n == NULL` there, so nothing leaks.
3. `T/negative/loop_reassigned_param_return_no_atom.c` (L18): the place of the entry value of `p` is in the frame.

**What the flips force in the test tree:**
- Each file must leave `negative/`, since `verified` is a header error there, and each new positive needs its own `error` twin.
- `own_list_loop_return_frame_mended.c` and `loop_reassigned_param_return.c` lose their only twin, so each needs a new one.
- `own_list_loop_return_after_ordinary.c` keeps two others (`…_post_low.c`, `…_post_wrong.c`).

## Records and pages to amend

- **Main:** 0038 items 3 and 7, and Consequences.
- **Limit lifted:** 0071 (items 8 and 14, "Listed limits" D4); 0073 (Q-4, "Listed limits").
- **Reason corrected:** 0047 item 7.
- **Dated pointers:** 0012 item 9, 0014, 0015 items 3 and 4, 0032 item 8, 0037 item 10, 0040 Consequences, 0056 item 11, and 0064 if the lint's scope-exit rule changes.
- **Pages:** `P/memory.adoc:2895-2897`; `encoding.md` at 370-372, 463-466 and 2400, with pointers at 405, 442-457 and 2399.
- **Notes and plan:** `s12.md`, `m8.md:503-505` and `:545-546`, `s14.md:43`, `s9.md:260-261`; `plan.md:201` and `:226`; `handoff.md:64`.
- **Comments in kept tests that name the old limit:** line 4 of `own_list_loop_return_frame_mended.c`, `own_list_loop_return_after_ordinary.c` and `loop_reassigned_param_return.c`.
