Verdict: NO BLOCKING. I found no altered text that lints clean and that Silicon verifies though the program is wrong. 3 should-fix (none unsound), 4 notes.

Audit EL, S14 session 2, lint part of Commit E (164f7e57c2, parent 11ad2d1c84), 2026-12-25 12:14 to 12:26 New York time. [R] = run or read in this audit, [I] = inferred.
Files: `scripts/lint_viper.py` (LV) as in `chk-ce`. Scripts of this audit: `audit-el/atk1.py` to `atk7.py`, `mut.py`, `disp.py`; programs `p`, `p2`, `p3`, `p4`; texts `v`, `v2`, `v3`, `v4`, `sil`.

Why the design is safe [I, from the rule and the runs]: a removed run is lines whose code is exactly the encoder's `if` / `unfold acc(PL(x), write)` / `}`. An `unfold` only exchanges a held instance for its body, so hiding it cannot make a false row true.
What it could spoil is a leak row that ran before it, and no leak row may stand before `label l_end` (record 0067 item 15; tested).

## Blocking
None.

## Should fix
1. **The raw-line gate does not see a removed line** (LV:28949 `read_return_unfolds` compares `src.code[..].strip()`, `lint_vpr` then drops the raw line; the gate, from LV:26257, is `"\r" in raw`, `"/*"`, `"` and `@` in `_lint_vpr_once`, record 0067 item 15 (h), "G, never marked").
   Clean in `lint_vpr` [R]: `/* x */`, `/*/ */`, a `\r`, `// "@`, a `cerastes:struct-types` or `cerastes:inhale-ok` comment, a no-break space, form feed, vertical tab or NEL before the `if`, all on a run's line. Controls: a block comment on a body's own `unfold`, and `/*/ */`, a `\r` or a struct-types comment on a block row, are refused.
   Not unsound: the token-level check reads the file as written. In the full lint it refused the `\r` at the line's end, the form feed and the no-break space; what stayed clean (`/* x */`, `/*/ x */`, `/* a /* b */`, a `\r` inside a `//` comment) Silicon's parser reads as a comment too.
   It is one barrier where the record has two. Fix: take a run only when the three RAW lines equal the emitted ones (indentation, no comment).
2. **A malformed map row on a removed line vanishes** (LV:28961; `read_return_unfolds` gets `parse_map(...)[0]` and drops its problems; `without_lines` blanks every row of a taken line). Clean [R]: an extra row on the `if`, the `unfold` or the `}` with an unknown id, an unknown category, too few fields, a bad C line, or a marked `unfold.failed[assertion.false]`.
   Control: the same malformed row on the `if` of a body's own `unfold` is refused. Record: "none on its other lines". Fix: blank only the rows that were read and accepted, or keep the parse problems.
3. **A call passes as a statement of a return's tail** (LV:28855 `_RETURN_TAIL_LINE_RE`: `t__N := .*`), against the docstring of `return_tail_exit` ("a call" ends the tail) and item 14's "directly before the first block row of the tail". A run displaced WITH rows before `t__1 := f_has__1(v_h__0, 4)` at a body's end lints clean [R].
   Not unsound: `p4/w1.c` is wrong (it gives the node away, then promises it); its text with the giving call moved behind the rows, just before the snapshot, lints clean, token check included, and Silicon refuses it with and without `--exhaleMode=2` ("Postcondition of f_f__3 might not hold ... .tok") [R].
   Older than Commit E: 11ad2d1c84's lint accepts the same displacement in its own text [R]. In a landing the call was refused [R]. Fix: refuse a right-hand side that names a method of the file.

## Notes
4. (LV:26101) Line numbers INSIDE a message are those of the shortened text; only the leading `file:N:` is turned back. "entry for t.vpr line 179, which is blank" was line 182 [R]; the messages that say "(line N)" are affected the same way [I].
5. The text of the run's map row is not read ("the program is correct" lints clean) [R]; the same holds for a body's own `unfold` row, so this is not new [R].
6. False refusal, older than Commit E: a function that holds a string literal and whose `ensures` has a node's block (`l06`, `l22`), two problems each with 11ad2d1c84's lint and binary too [R]. As lint-owner-b reported; fails closed.
7. An `unfold` over the local, right after a call, lints clean [R], as the note for s9.md says.

## Attacked and held [R]
- Contents of a block: other pointer, other cell, guard `> none` or `true`, `1/1`, `1/2`, a second statement on the line, `assume` / `inhale` / `exhale` in the block, a statement, comment line or blank line between a block and the rows or between two blocks, an `else`, nesting, 8 other spellings of the `unfold` in and outside a run.
- Order and number: dropped, doubled, swapped, one of two, a third block over a formal with no site or over a local, the wrong one of two pointers.
- Place: before and in the `while`, before the `goto` in it, before and after a call, behind the first row, behind `label l_end`, between and behind the leak rows, into another return's landing, in a method without a site; both leak rows, each one, and mapped copies of each before a run.
- Map: doubled row, well-formed row on the `if`, other category, other C line, no map. Witness: renamed or dropped, with and without the block.
- 1,102 mutants of the real blocks in 60 of the 168 files with a block (the author's 7 classes and 6 of mine): none clean.
- An `unfold` over a formal outside a run: every spelling tried was refused.

## Reproduced
- The 168 files of the e2 corpus that hold a block: clean, token check included. `ReturnUnfoldTests` (13) and `ReturnUnfoldClassTests` + `LandingClassTests` (5): OK. Both new fixtures equal the frozen e2 binary's output byte for byte.
- False refusals: 29 texts of my own programs from the frozen e2 binary (lists, a tree, a mutual pair, a holder beside a node, returns in loops and nested loops, kept walks, struct results, two and three sites, function pointer, global; 2 in C++): 27 clean, 2 refused (note 6). They were not run through Silicon: only that the lint takes the encoder's text was asked.

## Not reached
- The whole corpus (22,117 files), the author's 1,413 mutants as counted, the base's 176 tails and the rest of `test_lint_viper.py` / `test_lint_mutate.py`: not run.
- A walk over a user's predicate (K2) in a function with a node site: the front end refuses the contract of my two programs, so no text.
- The hand-edited older fixtures (`node_folders`, `node_item_site`, `tree_site`): only their diff read (the added lines are blocks only).
