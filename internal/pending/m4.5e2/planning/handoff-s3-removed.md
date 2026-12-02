# Handoff §3: what the regrouping left out

Line numbers are those of `internal/handoff.md` at `9b785a0a` (old §3 = lines 106 to 891).

- 108–109 "One line per note, its origin in brackets …; Notes that a session consumes move into its plan's "Inputs"" — duplicate of the new opening paragraph
- 111–116 "The notes that name M4.5e2, since the re-plan of 2026-12-01 …" (question 428) — marker text only
- 118–122 "From the third and fourth sessions of M4.5e1e2's continuation: consumed by the plan of 2026-12-01 …" (block heading; `.claude/plans/m4-5e1e2f-arrays-of-structures.md`, `git show 2e622c8f`, the reports `internal/pending/m4.5e1e2e/` and `internal/pending/m4.5e1e2d/`; its four live bullets are kept, the fourth session's report directory in the sub-labels) — M4.5e1e2 is done; consumed by its plans
- 127–128 "[Re-plan of 2026-12-01: question 348 is M8 unless needed, theme (e); this note goes with it.]" — marker text only
- 145–147 "From the second session of M4.5e1e2's continuation (2026-11-26; record 0064 item 15; …)" (block heading) — duplicate of the italic sub-labels "From the second session of M4.5e1e2's continuation" (S9, M4.8, Any session)
- 148–149 "The next session (Parts E and F), beyond the plan's section 13 …" — M4.5e1e2 is done; consumed by its plans
- 150–158 "An encoder draft of Part E exists and is NOT proved end to end …" (branch `m4.5e1e2c-part-e-encoder-draft`, `src/backend/encode.cpp`, `edg-backend-report-{3,4,5,9}.md`) — M4.5e1e2 is done; consumed by its plans
- 159–165 "The plan's premise "`check.cpp` refuses each construct until the lowering is joined" …" (`edg-backend-report-3.md`, `array_vtype`) — M4.5e1e2 is done; consumed by its plans
- 166–171 "Two enumerations of a structure value's cells must become one" (record 0064 item 12, question 353; `expand_value_cells`, `struct_value_leaves`, `param_vars`, `result_vars`, `elem_value`, `leaf_span`) — M4.5e1e2 is done; consumed by its plans
- 172–174 "`Builder::elem_addr` types an `ElemAddr` over `Ptr(Array)` …" (`elem_addr_of`, `const_cast`; no `elem_addr_of` left in `src/backend/`) — M4.5e1e2 is done; consumed by its plans
- 175–177 "The draft accepts shapes outside the plan's section 8 list …" — M4.5e1e2 is done; consumed by its plans
- 178–181 "Rulings for Part E already taken: 352 …; 353 …. Pin rows owed: `int (*restrict a)[3]` …, `int *restrict a[restrict 2]` …" (`unsupported_type`; the pins exist in `tests/memory/negative/array_rows_reject_restrict.c`; 352's rejected form and 353's limit kept, see below) — M4.5e1e2 is done; consumed by its plans
- 185–188 "Part D's lowering took four il-analyst instances …" (`array_block_possible`) — M4.5e1e2 is done; consumed by its plans
- 189–190 "Audits in two rounds per part read more than one round did …" — M4.5e1e2 is done; consumed by its plans
- 191–197 "Mechanics: a snapshot for a lane is composed with a temporary index …" (the auditor's report from the transcript; the harness's trailer reminder overridden by `CLAUDE.md`) — M4.5e1e2 is done; consumed by its plans
- 203 "[Re-plan of 2026-12-01: both are M8 unless needed, theme (c), the rest]" — marker text only
- 225–226 "M4.5e2 (with the earlier list below): the quantified zero line of `calloc`'s contract, which lifts the cap of 24 (question 354)" — consumed by the M4.5e2 plan, section 15
- 230–232 "[Re-plan of 2026-12-01: the zero line stays M4.5e2's, theme (b); …]" — marker text only
- 239–241 "From the first session of M4.5e1e2's continuation (record 0064; the reports are in …)" (block heading) — duplicate of the italic sub-labels "From the first session of M4.5e1e2's continuation"
- 242 "The next session (Parts D, E, F), beyond its plan's section 13:" — M4.5e1e2 is done; consumed by its plans
- 256–258 "Part E: a pin row for `int (*restrict a)[3]` and `int *restrict a[restrict 2]` …; an array of structures declared through a `typedef` …" (`typedef`; record 0064 item 13's "Computed types" builds it) — M4.5e1e2 is done; consumed by its plans
- 262–265 "Mechanics that cost time: a snapshot composed with a temporary index needs `git rm -r --cached -q -f` …; an agent that waits on a ref another agent is to cut …" ("the harness cannot pin an exit 3" kept, see below) — M4.5e1e2 is done; consumed by its plans
- 263–264 "never pass `--help` to `cerastes-vir-selftest` (it writes its output into a directory of that name)" — duplicate of §6, "Tool pitfalls" (M4.5d2b2d)
- 266–270 "From round C2b, left alone so that Commit 3's `src/` stayed the audited snapshot: a stale name in a comment …" (`src/vir/lower.cpp`, `global_fact_quantifiers`, `k1`, `k2`, `global_facts`; no `global_fact_quantifiers` left in `src/vir/`, and `internal/encoding.md` describes `k1`, `k2`) — M4.5e1e2 is done; consumed by its plans
- 288–291 "`internal/encoding.md` does not yet describe two things Commit 3 built last …" (`global_fact_clauses()`, `length_binder`, record 0064 item 3; `internal/encoding.md` now describes both) — M4.5e1e2 is done; consumed by its plans
- 292–294 "M4.5e2: `&g[e]` and `&p[e]` in a contract; an atom on one element of an array of structures (`owns(g[1].x)`); question 343's row …" with its marker (section 15 sends `&g[e]` and `owns(g[1].x)` to M8 by question 452 and question 343 to item 11) — consumed by the M4.5e2 plan, section 15
- 319–322 "From M4.5e1e2's first session (record 0064). What the continuation needs has moved into its plan …" (block heading; `.claude/plans/m4-5e1e2b-arrays-of-structures.md`; its origin and report directory are in the sub-labels) — M4.5e1e2 is done; consumed by its plans
- 343–344 "From M4.5e1e1 (record 0063; its plan's sections 14 and 15; …)" (block heading) — duplicate of the italic sub-labels and tags "[e1e1; record 0063]"
- 345–346 "M4.5e1e2: moved into its plan (`.claude/plans/m4-5e1e2-arrays-of-structures.md`, sections 1 and 14) …" — M4.5e1e2 is done; consumed by its plans
- 347–351 (part) "M4.5e2: … `&g[2]`, atoms on one element, `g + i`, `int *gp = s.a;` and `&g[k]` as global initializers" — consumed by the M4.5e2 plan, section 15
- 349–351 "[Re-plan of 2026-12-01: a range on part of a global array or of an array member is M8 unless needed …]" — marker text only
- 368 "From M4.5e1d (record 0062; its plan's section 13):" (block heading) — duplicate of the italic sub-labels "From M4.5e1d"
- 369–376 (part) "M4.5e2: … pointer-argument forms beyond a parameter, a pointer variable or a local array (`&a[1]`, `p + 1`)" — consumed by the M4.5e2 plan, section 15
- 377–379 "[Re-plan of 2026-12-01: the pointer-argument forms `&a[1]` and `p + 1` stay M4.5e2's …]" — marker text only
- 469–470 "From M4.5e1b, for later sessions (record 0060; …)" (block heading) — duplicate of the italic sub-labels "From M4.5e1b"
- 471–477 (part) "M4.5e2: an atom on one element (236); a range atom written in a loop invariant (237); the assigned range parameter's false alarms (`range_loop_pin_assigned_param.c` …, audit round 4 `c/d2c.c`) …; `owning(n)` beyond parameters; `&p[e]` and `p + i` in contracts" — consumed by the M4.5e2 plan, section 15
- 478–481 "[Re-plan of 2026-12-01: questions 236 and 237 with the assigned range parameter's false alarms … stay M4.5e2's …]" — marker text only
- 482 "M4.5e1f: questions 238 and 242, in the block below." — duplicate of the M4.5e1f block
- 500–503 "question 237's copy (a false `permission` at the call): `peek` taking and returning `reads_range(p, n)` …" (the probe is verbatim in section 15) — consumed by the M4.5e2 plan, section 15
- 543 "From M4.5e1a, for later sessions:" (block heading) — duplicate of the italic sub-labels "From M4.5e1a"
- 552 "M4.5e2 Pointer arithmetic and heap arrays (needs e1a and e1b; e1e2 for arrays of structures on the heap)." (block heading) — consumed by the M4.5e2 plan, section 15
- 553–554 "[Re-plan of 2026-12-01: this block's notes have three homes …]" — marker text only
- 555–556 "Signed/unsigned and enumeration variants through `void*` cannot be written …; `&s.x < &s.y` is reported" — consumed by the M4.5e2 plan, section 15
- 557–558 "`vlibc_realloc`, `vlibc_aligned_alloc`, `vlibc_free_sized`, `vlibc_free_aligned_sized` get contracts …" (`free_sized`, record 0050 item 6) — consumed by the M4.5e2 plan, section 15
- 559–563 "The `offset_of == 0` backstops rest on two facts M4.5e2 breaks …" (0059 item 10) — consumed by the M4.5e2 plan, section 15
- 564–571 (part) "From M4.5e1b's planning (questions 236 and 237 …): an atom on one element in a contract (`owns(p[i])` … `place_root` …); a range atom written in a loop invariant …; `&p[e]` and `p + i` in a contract" — consumed by the M4.5e2 plan, section 15
- 569–570 (part) "a range whose base is `result`, a global, a member or a loaded pointer; a count that reads memory; a partnerless `ensures` range and one with another count than its `requires` partner" — duplicate of the M8 bullet joined from 471–481 ("ranges whose base is not a pointer parameter …", tagged "[e1b; record 0060 item 1; e1b planning]")
- 572–576 "[Re-plan of 2026-12-01: … M4.5e2's planning searches vlibc for a function that returns an allocated array …]" (the search is in `plan.md`'s table, row (c)) — marker text only
- 577–581 "From M4.5e1's plan: whether `*p` gains a bounds row (question 229); `owning(n)` on results, locals, fields and globals; the pins `reject_malloc_size_*.c`, `reject_calloc_size_count.c`, `reject_realloc.c`, `reject_struct_member_arith.c`, `global_address_arith_cpp.cpp`, `tests/vlibc/negative/reject_vlibc_realloc.c`; 0047 item 6's … `free(p + 1)`" — consumed by the M4.5e2 plan, section 15
- 583–585 "[Re-plan of 2026-12-01: `cerastes_old` in loop invariants and the base forms `&a[1]` and `p + 1` stay M4.5e2's …]" — marker text only
- 586–593 (part) "`cerastes_old` in loop invariants (cut 1, question 260: … record 0061 item 12 …, S45 (g) … `s45_g_*` …, N17 …, Step 0 R2's five further shapes …; pins `old_loop_invariant_reject_{cell,elem,scalar}.c` …)" and the base forms `&a[1]`, `p + 1` (`while`) — consumed by the M4.5e2 plan, section 15
- 601–639 "Part D's tutorial example, for the arrays chapter's "in-place loop" section …" (`inc_all`, `#include <cerastes.h>`) — consumed by the M4.5e2 plan, section 15

## Kept though unsure

- 145–147, 239–241, 319–322 (report directories in the old block headings) — carried verbatim into the sub-labels, although the opening paragraph says the reports are under `internal/pending/`: on 2026-12-02 `.claude/worktrees/m4.5e1e2b/build/m4.5e1e2b/` exists, `.claude/worktrees/m4.5e1e2c/build/m4.5e1e2c/` and `.claude/worktrees/m4.5e1e2/build/m4.5e1e2/` do not (only their `-audit`/`-e` worktrees remain), and `internal/pending/` holds `m4.5e1e2c/` to `m4.5e1e2f/`
- 123–128 (question 348's 14 sites) — under M8; its label "For M4.5e2, when it lifts question 348 …" became "When question 348 is lifted …", and the marker became "(M8 unless needed; `plan.md`'s table, theme (e))"
- 178–179 ruling 352 ("a `const` row parameter stays rejected, M4.6 …") — kept under M4.6 as "Ruling for Part E already taken: 352 (…)"
- 178–180 ruling 353 ("whole copies of the new structure types cell by cell, limit 7 cells") — a limit with no session named, kept under M4.8; M4.5f3's array values (questions 295, 309) may be its real home
- 182–184 "Question 348 applies to Part E's types …" — a rejected form that still exists; kept under M8 (question 348, theme (e))
- 198–208 "Should-fix items the audits left …" — split: the guard that reads an address-taken local went to M8 (its "(M4.5e2, …; [Re-plan …])" became "(with the written `reads` forms: M8 unless needed; `plan.md`'s table, theme (c), the rest)"); the exit 3, `owns(r->a)` and the on-owner erase went to M4.8 (the on-owner erase names no session)
- 228–229 with 230–232's marker (the false `permission` of a loop invariant reading an element of an allocated structure or of a moved written atom) — under M4.8, the marker's condition written into the note ("M4.5e2's planning reads it with question 237's false alarm, and it is M4.8's if that work does not remove it")
- 222–224 and 259–261 (costs to shape tests by) — under Any session; 299's "the two costs above" in the M4.8 note now reads "the two costs of this session listed under "Any session""
- 243–248 "The sequencing rows have nothing behind them …" — addressed to Parts D and E (done), kept under Any session as a test-shape rule for each new storage or depth
- 252–253 "The length facts of a global array of structures are clauses of their own …" — a fact, not a limit; kept under M4.8 beside question 347's pair, which it explains
- 264 "the harness cannot pin an exit 3" — kept under Any session as "Mechanics that cost time: the harness cannot pin an exit 3."
- 279–283 "Question 346's two forms touch the code Part D works in …" — rejected forms that still exist; kept under M8 (`plan.md`'s table, theme (e), names 346), wording unchanged although it still says "Which session lifts them is not decided (§8)"
- 284–287 "Question 347's pair, for whoever revisits the global facts' clauses" — kept under M4.8 with question 347's cost (the M4.8 note of the same session)
- 361–362 "the lint's `bool` array of unknown value with no listed element (audit 2, N4)" — split out of e1e1's M4.8 bullet to S9 by the lint rule
- 372–376 R4-S5 (question 287) — under M4.8; "placed here by the owner" became "placed in M4.5e2 by the owner and made M4.8's by the re-plan of 2026-12-01, with its other internal errors" (from the marker)
- 421–424 "Three lint shapes of the marked closure … Question 225 …: here, by a mode comment …" — left under M4.8: the owner's answer says "here", and the fix emits a comment from `src/`, which S9 ("lint only, no `src/`") excludes
- 495 "The three probes the notes above name" — now "The probes the notes above name" (two of the three stay; question 237's copy is consumed)
- 592–593 "base forms (… a loaded or address-taken pointer)" — named by no marker; kept under M4.8 as "`forall` base forms: a loaded or address-taken pointer. [e1c; record 0061]" (it may be theme (d)'s "memory-reading arguments", M8)
- 782–784, 832–836, 869–870 (lint notes already in Standing: the `Addr` rule for struct-global rows, the "*Lint:*" bullet, `owner_assignment_ok`) — left in Standing by the same-named-block rule, although the lint rule would send them to S9

## Counts

- Old §3 (lines 106 to 891 of `internal/handoff.md` at `9b785a0a`): 786 lines
- New §3 (`handoff-s3.md`): 660 lines
