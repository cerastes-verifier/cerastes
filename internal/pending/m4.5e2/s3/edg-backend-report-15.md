# edg-backend instance 14, Task 16 (report 15): documents only

Edited: internal/encoding.md, doc/modules/ROOT/pages/dev/architecture.adoc. Nothing else (no src/, tests/, scripts/, other doc page; no build, no test run; the local lane not entered; no commit).

## diff --stat (git diff --stat -- internal/encoding.md doc/modules/ROOT/pages/dev/)
 doc/modules/ROOT/pages/dev/architecture.adoc | 25 +++++++++++-
 internal/encoding.md                         | 60 +++++++++++++++++++++++++++-
 2 files changed, 81 insertions(+), 4 deletions(-)

## What went where (encoding.md)
- New top-level bullet in section 3, after the Parts A and B bullet and before "## 4. Viper shape": "Pointer arithmetic in annotations (M4.5e2 Part C, record 0065 items 7 to 10 ...)", written in section 3's own form (bold lead, sub-bullets, prose with inline code; the long Viper lines as indented blocks). Sub-bullets: values, ordering, difference and the overflow row, element read, range atom at an offset (with partners), call rows, atom on one element, offset spellings (bool, enumerator, negative constants, W1), block sites (F1), quantifier and application arguments (index, tie, application, second pointer), what is refused.
- Section 8: in the Parts A and B paragraph the two sentences that said "a rejection until Part C" (the gates bullet, the rejections bullet) now say what Part C changed; a new paragraph at the end of the file, "Pointer arithmetic in annotations in the encoder (M4.5e2 Part C ...)": gate, what is built (function names), rejections, partner rule, what the encoder does not check.
- Draft's "VIR's bullet (L212)" and the section-2 sentence at L218 ("is refused by name (record 0065 item 7: Part C)"): NOT edited: that is check.cpp's position rule, the il-analyst's text; it is stale now (check.cpp has no such text any more). Orchestrator: have the il-analyst re-word L218 (and the position wording in L65: "a loop invariant admits it since Part D").

## How the quoted Viper was checked
- Every line of the draft's code blocks (85 lines) was grepped, stripped, against every kept .vpr under build/m4.5e2/edg/probe56k/ and the error texts against build/m4.5e2/edg/probe56-out/ (script build/m4.5e2/edg/checkquotes15.py): all found, except 5 lines that contain a placeholder (`<the clauses before it>`, `<the amount ...>`, `<the same body ...>`), which I checked by their non-placeholder parts (each substring found in probe56k files), and one tail substring (the `requires` tail of f_order_kept__0, found in ptr_spec_order_statement.c.c23.vpr).
- The 20 block lines and the long inline lines I put into encoding.md were re-checked the same way (one script, ran): all found except the two placeholder lines, as expected.
- The quoted rejection texts were grepped in probe56-out (each distinct text found); two were wrong in the draft (below), two are source-only.

## Where the record wins over the draft / corrections (a list)
1. Draft quoted "decisions 0065 items 1 and 10" in the negative-constant argument text and "decisions 0065 items 1 and 7" in the "over something other than a pointer parameter" text; the emitted texts say "decision" (singular) in both. Fixed (emitted text wins).
2. Draft said of W1 that "the file's registered rows say unsupported_annotation, which the probe reports as a tag difference": stale; tests/memory/negative/ptr_spec_reject_negative_constants_folded.c now expects cerastes-unsupported_expression at L11, L18, L25. Dropped; the text says unsupported_expression (checker) and unsupported_annotation (encoder's folded constant), as record item 8 and the probe show.
3. Draft said the argument may be `c + p` ("accepted by the encoder"). Record item 10 lists `&a[c]`, `&p[c]`, `a + c`, `p + c` only, and no test or probe names `c + p` as an argument: not claimed in the text (stated as "not listed, not claimed").
4. Added from the record (the draft lacks them): the same-width-cast note on the overflow row (question 528, audit round C-b); the offset's type (bool accepted in both modes, enumerator C23 yes / C++20 no, enumeration parameter no); `p + (2 - 1)` is 1; a symbolic always-negative offset held by the shape line; messages' spelling `p[1..4)`, `p[k..k + n)`; the element atom's spelling in messages; element atom against a written range refused whatever the count's type (F4); a range over rows at an offset (question 492/525); loops and markers built at an offset; a measure and `decreases` refused with the text that names Part D (this one is emitted: probe56 negative/ptr_spec_reject_new_forms).
5. Draft statement that `p - c` etc. "the record names ..." about c + p removed with 3.
6. Everything else of the draft agrees with record items 7 to 10 and their "As built (session 3)" paragraphs.

## Statements that rest on a READ (not on emitted text or a verdict)
1. (predecessor's) How the quantifier over a second pointer `q == p + k` is framed against `p`'s range atom: NOT stated; the text says only what the Viper and the two verdicts show and that an argument for the frame has not been written.
2. Enumerator offset (accepted C23, refused C++20) and enumeration-parameter offset (refused): from the record's "As built" paragraph; no probe of the joined tree runs it.
3. The three texts marked "source only" in the refusals bullet: the contract variant of "an element of a pointer argument of a quantifier that is not a bare pointer parameter of the contract", and "an offset that reads memory or names `cerastes_old`": read in encode.cpp (lines near 15804 and 15842), never seen emitted.
4. "none stays refused at an offset" for return rows, f__wf framing, loop range place, markers, owning(n)'s merge, and the lowering's internal error for rows at an offset (question 525): from the record, not from a run in this instance (probes ran nothing for markers/owning(n) at an offset that I looked at).
5. The two spike mutants of S52 (e) (second offset dropped from the tie, no tie) and "the sub-step's mutation": from the record.
6. In section 8: the function names (contract_pointer_offset, contract_element_value, contract_offset_element, make_range_atom, offset_base_form, argument_form_node, offset_argument_form, offset_argument_ok, forall_base_ok, argument_root, negative_constant_offset, front_end_integer_value, atom_element_, vir::range_offset / range_offset_is_zero / same_range_offset): each grepped in encode.cpp / vir.h (they exist); what each does is read from the draft and from comments in encode.cpp.
7. Statements of the draft's section 8 that a "check.cpp backstop" exists for question 515 were not re-read in check.cpp.

## Developer guide (architecture.adoc)
Three insertions (the draft's text, re-written as AsciiDoc: code with `+...+` literals, `{gh}` link to record 0065, no example block): after the range-atom paragraph (atom at an offset), after the explicit permission row paragraph (a value of pointer arithmetic in an annotation), and the sentence about a quantifier's pointer argument in "A user quantifier" replaced (constant offset, the tie, `pure` application). The docs build was not run (instruction: no build); a build_docs.sh run by the orchestrator would catch an AsciiDoc warning (I took care over `+` in code spans).

## Other
State file build/m4.5e2/edg-backend-state.md updated (Task 16 DONE). Script kept: build/m4.5e2/edg/checkquotes15.py (a checker only, writes nothing).
