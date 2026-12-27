Proceed after the changes. Seven questions answered. Two matters go back for the owner (findings 4 and 5). Findings 1 to 5 block the commit.

"ma" is internal/notes/ma.md. Line numbers are the working tree's.

## Blocking

1. **plan.md:311 (A6), "What is trusted: nothing new": wrong, and it understates the trust.** A6 needs a leakage model (which instructions take variable time, what an observer sees). For C it also needs the compiler to keep the property: `references.md` section 12, Binsec/Rel, says "a proof on C does not carry to compiled code". Proposed: "the leakage model; for C, that the compiler keeps it". Add a "What is trusted" line to ma, A6 (204-209), which has none.

2. **plan.md:296, "C that uses intrinsics or assembly is verified, not refused": overstates.** By the table below it, A1, A2 and A5 are trusted. The same goal sentence is in status.md, second bullet. Proposed: "is accepted, not refused: its assembly is verified (A3, A4, A7) or trusted by a contract and counted (A1, A2, A5)". The text says today only that A2's blocks are counted; whether A1's and A5's contracts are named in the verdict is for A1's record, so drop "and counted" if that is not meant.

3. **ma:75-77 (rule 2): the proof has a hole.** It compares the Viper of existing tests. A refused program has no Viper, and lifting refusals is what the lane does, so a commit that wrongly accepts a refused form passes rule 2. plan.md:515 and `.claude/agents/orchestrator.md`:125 name both halves: "byte-identical regeneration, the rejection corpus". Proposed: "... and leaves the rejection corpus (`scripts/rejections.py`) unchanged but for the flips its plan lists". Same addition in handoff §3 (MA), questions.md 4367-4370, status.md.
   - An existing pin is affected: `tests/scalar/negative/reject_asm.c` is `__asm__("");`. A2 keeps it refused (no contract). A3 reads templates, and an empty one would be accepted unless its record says otherwise. A3's planning must list it as a flip or keep it refused (invariant 1).

4. **ma:78-81 (rule 3), sent back: a change of a standing rule.** CLAUDE.md ("must be green before ending a session") and plan.md's invariant 8 have no exception. The documents record the 2026-12-24 decision case by case (questions 1303, 840, 1705 "where the timing allows"; handoff:23 "your rule"), for sessions that close together. The lane makes it permanent, with no limit on how long a check is owed. The approved plan contains it, but it was not one of the three questions and has no number. The text should:
   - cite those questions, say that this extends them, and get a number; list it in handoff §2 step 7 for review, or in §8 as an open question if the planner is not sure the owner saw it;
   - stand in one clause of plan.md's MA section, since invariant 8 is there;
   - say what a lane session does run: the other stages of `check.sh` (format, Viper lint, script self-tests, docs), which "its own test directories green" does not cover.

5. **ma, rule 3, sent back with 4: nothing says whether lane commits may enter `main` before the joint check is green,** nor how they stay out of S10's tree (ma:220 says S10 evaluates M4 without them; execution starts at M4.8's close, beside S10). Fail-closed default: the lane stays on its branch until the joined check is green and S10's tree is fixed.

## Should fix

6. **ma:163-164, A3's first instructions lack `div`.** The acceptance is every function of `x86_64-gcc.c`, and ma:52 lists `bn_div_words` (it uses `divq`: from memory, not fetched). `div` faults on a zero divisor or a quotient that does not fit, so its entry needs a precondition. The table also needs a word on directives (`.p2align`).

7. **ma:134-135, A1's spike 3 cannot succeed as written.** clang 21's `bmi2intrin.h`:242-247 ends in `return (unsigned long long) __res;`. A written cast that loses value is a `conversion` error here (`integer-semantics.adoc`, "Conversions"; record 0022). Proposed: verify a copy with the reduction written out, or drop the spike.

8. **ma:130-133, A1's spike 2 mixes two cases.** A header can declare `_addcarry_u64` again. It cannot carry a contract for type-generic builtins (`__builtin_add_overflow`), which ma:113 itself says have no declaration. The table in `builtins.cpp` is needed for those in either outcome; the spike decides only the header intrinsics.

9. **ma, A1: an open owner question on the same header is not cited.** `vlibc-more:internal/notes/vlibc-more.md` section 2 (lines 82-124) asks, without a number, whether `<stdbit.h>` contracts may live in vlibc; it needs record 0048 item 2 amended. Cite it and say which row owns `<stdbit.h>`. A1's record also amends 0030 item 5 and 0046 item 10 ("the `__builtin_` functions stay rejected"), and A2's amends 0012 item 12, the record that refuses `asm`.

10. **ma:108-109, consumer rule.** "OpenSSL is the consumer of the forms named here" is not shown for `_pdep_u64`, `_pext_u64`, `_lzcnt_u64`, `_tzcnt_u64`, `parity`, `__builtin_addcll`, `<stdbit.h>`, `<stdckdint.h>`; section 1 shows only the `*_overflow` builtins and the inline asm. Proposed: "a candidate list; A1's planning names each form's use in OpenSSL or drops it".

11. **ma:147-149, A2's register rule is confused.** Naming a callee-saved register as a clobber is correct code (the compiler then saves it); the danger is a register the template writes and does not name, which cannot be seen and is trusted. Refusing the named ones fails closed, but refuses `cpuid` written with an `rbx` clobber, and `cpuid` is a stated consumer (ma:141). Proposed: refuse the stack pointer; list the unnamed clobber under "trusted".

12. **ma:36 "A4 is what discharges that trust"** (also line 36 of the approved plan, which stays as approved). Proposed: "A4 replaces it with the trust listed there". Add to A4's list that the program links the routine that was verified. A3's list (ma:166, plan.md:308) should name the reading of the template's text; A4's has "the assembler's reading".

13. **ma:85-87, memrun on the old computer.** The script caps the session's slice at 34 GB; that machine has 31 GB (handoff §4), so the session cap does nothing there (the 12 GB cap per run still holds). It also names the slice `cerastes-m47.slice`, and the handoff wants one name per session. Proposed: "a copy with its own slice name and 24 GB there; at most 12 runs, 5 heavy, over all workers (handoff §4)". The rest of rule 5 agrees with the handoff.

14. **ma never says when the lane may start** (planning from the pin move's Commit 1, execution from M4.8's close, one session at a time). plan.md, handoff, questions and status do, and ma is declared the text that holds. Add it to section 2.

15. **plan.md:257-258 changes the sense of question 632.** "Rocq for the facts Z3 cannot prove when floating point is planned" reads as decided. The answer was "could be worth pursuing" (questions.md:2757), and "in place of Lean" is gone while the FloatLib note still says Lean. Proposed: "Rocq instead of Lean perhaps, once floating point is planned (M8)".

16. **ma:70, the call path can be named now.** `call()` (`encode.cpp`:31562) reaches `callee_for_call` (39576), which calls `bodiless_callee_usable`; that refuses with `call_without_contract` when `routine_has_contract` is false.

17. **ma:91 against plan.md:** rule 7 reserves numbers "in `plan.md` and in the handoff"; plan.md has none for MA. Drop "`plan.md` and" or add them.

## Notes

18. The pin move's Commit 1 exists (`9e83b3fe0d`, on `m5b` and `s15`; pin `9a224d16f2`). There `an_asm_entry` is at `il_def.h`:13473 and the encoder's lines are about 27 further down. Function names hold. status.md's last line and handoff §2 step 5 treat the pin move as not started; the planner may add a word.
19. `_bswap64`, `_popcnt64` and `_rdtsc` are macros in clang 21 (`ia32intrin.h`:193, 267, 516) over `__bswapq`, `__popcntq`, `__rdtsc`; a contract goes on those. ma:118-119 already says the names are unread.
20. `bn_mul_mont` in `x86_64-mont.pl` chooses variants by CPU capability and falls into 4x, 8x and mulx paths (from memory). Question 1800 describes general registers only. A4's spike should say which paths the acceptance covers.
21. plan.md has one byte to spare; findings 1, 2 and 4 need cuts, and `m5b` has an uncommitted line for it (M7).

## Answers by question

**1. Facts.** Correct: the four refusals (48509-48511, 52210, 22730-22733, 40604-40606); `an_asm_entry` and its fields; `vir.h`:864 and the comment at 2203; `edg_il.h`:69; the five tests; the page passages; both pending files; records 0022, 0023, 0026, 0046 item 8, 0049 item 4, 0076 item 8. The IL display, run again, shows what ma says, "BAD ENTRY KIND" included. Counts correct: 45 reference rows in five tables, 12 Done rows, 11 rules, five places in `encode.cpp`. Not checked: the OpenSSL facts and the references.

**2. Hook table.** The place is right (finding 16). A builtin call is an ordinary `eok_call` of an `enk_routine` with `builtin_function_kind` set (`il-inventory.md`:1618-1622), and `reject_builtin_expect.c` and `reject_builtin_unreachable.c` pin `call_without_contract`. `enk_builtin_operation` is for `__builtin_offsetof` and type traits. Not determined: a call with constant arguments, which the front end may fold (record 0024); A1's spike should include one.
Missing from the table: `src/backend/il_query.cpp`:271-277, which collects file-scope asm entries (matters only if that refusal changes). These refuse asm by a `default:` and need no edit: `read_pure_statements` (from 15360), `lemma_walk_statement` (from 41455). `lemma_kind_text` only supplies a message. `walker.cpp` has no asm case. `scripts/mutate.py`:2036 handles asm by name and matters for A3's mutation class. EDG's statement walk visits asm operands (`il_walk.c`:4027), so the mention walk sees them.

**3. Consistency.** Rows, order, 41 and 65, A3's and A4's acceptance, the number split and the M8 entries agree everywhere. Mismatches: findings 14 and 17.

**4. Standing rules.** Findings 3, 4, 5, 10, 13. Naming: `A1` to `A8` are flat and pass "Against depth" item 1; but "A2" and "A3" already name parts and audits in records and notes, so write "MA A2" outside MA's own texts.

**5. Nothing lost.** Compared line by line: every line that left plan.md is verbatim in `done.md` or `references.md` section 13, except the header's chain (in git, as stated) and the "Deferred" line, which was only re-wrapped around the new clause. No sentence of the owner's was cut; finding 15 is a paraphrase of his answer. plan.md 45,598 bytes, handoff 240 lines.

**6. Live branches** (the uncommitted side reasoned from line ranges).
- `s15`, `m5b`: no committed change to plan.md or the handoff; both merge cleanly with HEAD today. **This commit will make both conflict:** they append at the end of `questions.md` (after 4325) and `m8.md` (after 1014), where this planning appends too. Keep both sides. `m5b`'s uncommitted plan.md line (402, M7) is far from every change here.
- `s18`: plan.md, Row 13 only (212-213 at HEAD); the nearest changes here are at 195-196 and 242, no contact. The handoff already conflicts with HEAD; this planning edits three of the same places: the question-number step, §8's first paragraph, and the "passages in this file" paragraph after §8's second. `status.md` conflicts already, at the same insertion point.
- `vlibc-more`: neither file. It conflicts with HEAD in `internal/notes/README.md` already; the new row there is not at its place.

**7. Soundness wording.** Findings 1, 2, 12. A2's and A4's trust paragraphs otherwise say plainly what is trusted, and no trusted thing is called "sound".

## Checked
In the sources: all of the above with a file and line. From memory: the OpenSSL details in 6 and 20. From the brief, unverified: that the owner approved the plan as written, lane rule 2 of it included. No build, test or verifier run; the front end ran twice, on the named probe only (its output, `il.txt`, is in my session scratchpad).

## Needs
The owner's approval message for the plan, to settle finding 4: did he see the full-check rule as a rule?
