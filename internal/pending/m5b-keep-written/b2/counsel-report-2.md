# Counsel report 2 (half B, session b2): checkpoint before Commits 2 to 4

**Proceed after the changes: 1 to 4 before the commits. Item 5 is unsound and older: it goes to the owner now, but it does not hold the commits.**
By reading and greps only; I ran nothing and wrote no file. P = `W/doc/modules/ROOT/pages`.

## Blocking
1. **Your conditions are still open.** When I looked, `proof/asm3` had only its self-test step done and the regeneration had just started. There was no report Z. `COMMITS.md` was still E's version of 11:44: it lists four `reject_array_bound_call_library_*` files that F dropped, and lacks F's new ones. All three messages name Z as an audit.
2. **A page sentence is false since Commit 1.** P/`verifying.adoc` 203-204 says that cerastes passes by a header linked to `/dev/null` and reads the system's. `404ac20508` closed that and changed no page; `pages.py` does not touch it. Correct it in Commit 2 and say so in the message.
3. **Two added page sentences are false** (`pages.py`, part c7):
   - *"accepts ... a call of a function that you declared"*, under a heading that begins with `sizeof`. `sizeof(f(1))` outside a C++ bound stays refused (0084 C4; your `reject_sizeof_call_outside_bound_wrong.cpp`). Limit it to `__typeof__` and `decltype`.
   - *`T{}` listed under "Rejected there"*, that is, in what nobody runs. The gate asks it of evaluated code too (`node_names_no_other_type`; C7 (v)). Give it its own bullet and name `std::size_t{}`, which the rule refuses by its text.
4. **The new message gives advice that fails.** `kLaterContract` (c7.diff 37-39) ends "write the contract once, or in the same words". Your `redecl_contract_later_judged.cpp` L16 pins a refusal *in the same words* (`std::size_t`). Drop "or in the same words". This changes one string: rebuild, then rerun the two `redecl_*` negatives and the self-test.

## To the owner (unsound, older, not asked yet)
5. **A library function that only one C++ library declares, in an evaluated call.** B2's `bd/lib_eval.cpp`: `<stdexcept>` plus the program's own `int toupper(long)`; `toupper(1)` verified as 7, all four binaries return 1.
   - Its only home is half a sentence in C8 ("Not closed here"). Question 1617 and the page speak of *types*; `cxx-library.md` does not have it.
   - **Default until he answers:** state it as a known gap on the page, and make it a fourth test of the C++ library row's switch, beside the three `e_lib_*`. By reading, the switch closes it only where the build uses the library that cerastes reads.

## Should fix
6. **Page, incomplete:**
   - Later contracts have no text at all, although C3's report asks for it. P/`annotations.adoc`, "Declarations that repeat a contract", needs a third limit: library names and types, builtins and members of template instances are refused in a repeated contract.
   - "`sizeof` of an `_Atomic` structure": the code refuses every `_Atomic` type (`never_a_type_operand`).
   - "includes no header of the C++ library": add that `<stdlib.h>` and `<cstddef>` count.
7. **Messages:**
   - *literals:* "Each verified a program ..." has no evidence for `__imag__`. The log and `orch/real` show wrong programs for `__real__` only, and il-analyst-3 notes "operand gone" for `__imag`. Write "each but `__imag__`". The page's "drops the word" has the same doubt.
   - *commit3:* add to C4 "and no header of the C++ library is read".
   - *commit3:* state the result of the asm3 comparison. Commit 1's message promised it "on the session's final code".
   - The rest of the three messages is backed by the log.

## Invariants (question 3)
- **Existing `expect:` lines:** among the drafts only `own_text_false_include_raw_string.cpp` (2037) overwrites an existing file with other content. The four moves are 2035's. No golden file.
- **The three diffs** touch only `src/backend` and `src/driver`: nothing in `src/vir`, `src/viper` or the lint, and no emitted `inhale`, `assume` or axiom.
- **Must-verify and must-fail:** present for C7, `T{}`, C8, the numbers, 2029, 2034, later contracts and the lengths. C5's drafts are all negatives; their must-verify is the existing `system_pragma_macro_operator.c`.
- **Note:** no set was run at its own commit, only with all diffs in one binary. Say so in the status entry, for whoever bisects.

## What S15's joint check has to know (question 4)
Its log already has the pin, the push, the five changed expectations and the shared encoder places. Not written there:
- **Tests new on `s15`, `m4.5e3` and `cxx-library` have never met C7, C8 or the literal rules.** Your proof covers `89aeba1843`'s tests. A new refusal that names record 0084 there is ours to explain, not an `expect:` line to edit. My text search of the committed tests found no likely victim; it did not look for repeated contracts, and Part M's tests are not committed.
- **`const` members (Part M) open code that C7 has not been tested on.** T3 found 1,122 operand rows that today's `const` member refusal stops before C7's gate, and asks for a rerun of `S/auditor-T3/ql/run.sh` when they land. Tell S15 now and keep that script.
- `c7.diff` does not compile over the old fork, so every joined tree needs a bootstrap first.
- By `COMMITS.md`, no floor or count of `scripts/` moves with our sets.

## Findings without a fix, a pin or a home (question 5)
I count 12 reports on disk, not 13; Z would be the 13th. Every *blocking* item has a fix or an owner's answer (2036, 2038, 2040). What is left:

| Finding | Soundness | Proposed home |
|---|---|---|
| B2, `lib_eval.cpp` | **unsound** | item 5 |
| T2 should-fix 1: `std::make_signed_t<std::streamoff>` picks an overload (4 here, 3 in the binaries) | **unsound**, 1617's kind | add to 1617 (its text says "another size"; this is another type of one size) and to the switch's tests |
| T3: the rerun for `const` members | unknown until run | `s15.md`, and tell S15 |
| F3 note 6, F5 question 1: in a template instance a computed type counts as written; F4 item 7: dependent `sizeof` operands compare as equal | closed today, templates are refused | `m5.md` (it has half A's paragraph only) |
| Front-end crashes: Q note 2 (`lexical.c` 5566), Q2 note 1 (`util.h` 3796), F1 note 4, and the two in F3-agent's report ("No bug note written") | fail closed | one line each in `m8.md` or `edg_bugs/` |
| Right but refused: an element's address; `__typeof__(*p)` over `const`; a raw literal over a line's end as a macro's argument; a splice in a macro's string; `sizeof` of a local in a bound; library names in later contracts; `std::size_t{}` | fail closed | your log says "M8", but `m8.md` has no block from this session |

**Also for the close:** questions 2034, 2036 and 2038 cite `internal/pending/m5b-keep-written/b2/orch/...`, and that directory holds only `compiler-headers/`. File the programs of `real`, `passedby`, `auditB` and `auditB2`.

## Checked
- **Read:** the state log, the four messages, all 12 audit reports, C3's and F3's reports, record 0084 C4 to C8, the three diffs, `pages.py` against the pages, and the drafts named above.
- **Compared:** `final/` equals `drafts/asm3/`; `c7.diff` applies on HEAD (`git apply --check`).
- **Commit 1:** contents and message agree with the log, apart from item 2.
- **From your log and the agents' reports, unverified:** the suites' 6 and 5, the 9,580 runs, the self-test counts, and every prover result.

## Needs
1. Report Z, `proof/asm3` complete, and F's `COMMITS.md` with the asm3 results. Send me anything that is not "identical" or "as expected".
2. One hook run of `std::size_t{}` in evaluated C++ code, to confirm the wording in item 3.

