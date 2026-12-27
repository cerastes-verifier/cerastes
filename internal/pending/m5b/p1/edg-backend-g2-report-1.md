# edg-backend-g2, report 1: Part F (Commit 2), the two registration flags

## Outcome
Both flags are set and `W/build` has them since 2026-12-26 17:52Z. No decision of yours blocks. No stop rule was met. [R]

## Change (`edg-backend-g2/commit2-f.diff`, against 9e83b3fe0d)
- `register_attributes.cpp`: `RAF_INCOMPLETE_PLACE_OPERANDS` in `kContract` (so exactly `requires`, `ensures`, `decreases`; `kTypeContract` includes it);
  new `kSpecificationMark` for `predicate` and `pure`, with `RAF_FIRST_DECLARATION`. Each attribute has one table entry. The four `#error` guards were already in from Commit 1.
- Comments made untrue: the three in `register_attributes.cpp` (the "first-declaration gap", "set on top of this") and `annotation_checks.cpp` (~3425: "not decidable from the IL").
- **No cerastes rule or message is made untrue or dead:** no diagnostic speaks of a complete structure or of a mark's declaration.
- **No reader sees a type before the unit's end:** no attribute handler or check function is registered; the only front-end hooks cerastes installs record pragma positions; all checks run in `back_end()`.

## Checks [R]
- Twenty verified tests (function types 6, `predicate` 4, `pure` 4, `decreases` 4, plain 2; c23 and c++20): `.vpr`, `.map` and output identical before and after (`edg-backend-g2/f/regen/`).
- Refused, at the line of the later mark, `error #1846 attribute "cerastes::pure"/"...predicate" did not appear on original declaration` (C and C++ where both apply): a later declaration; a definition after a plain one; a block-scope first declaration; after a `static_assert`; a template's definition; between a template's definition and its first use.
- Typedef declared again with a differing contract behind a pointer, a parameter, a result, and dropped: `#3607` (as before the flags).
- Structure never completed: `#70` at both operands, C and C++. A member before completion: `#833` (C: the `#70` of `*p` is gone; C++: unchanged). Only the body completes it: `#70`, as before.
- Verified, with Silicon: mark repeated and left out later (C, C++); two spellings of one typedef (C, C++); 745's program (3 functions); header plus source; `decreases` beside `owns(*p)` before completion. The wrong twin of 745 fails at line 18 (`null-dereference`).
- Build without warnings; `format.sh --check` 174 conform. Not run: `--selftest` (no driver change), test suites, lint.

## For you
1. Two later-mark shapes now give `#1846` where the pre-change build gave a cerastes tag (block-scope first declaration and the template: `unsupported_declaration`; after `static_assert`: `spec_call_in_code`). A test pinning one of them would move; the 20 files and row Q show none in the corpus.
2. Record 0006, the item-10 note: the sentence "stays open (the first-declaration rule ... an EDG feature planned for M5b)" is stale behind your pointer. `doc/.../annotations.adoc:2448` already says the new rule.
3. A limit for the page (il-analyst-4, note 2), fail-closed: before completion no member can be named, so a contract there carries permissions only.

`counsel`: 0 calls. Silicon: 8 short runs, one at a time.
