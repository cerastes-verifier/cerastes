# Audit Q (soundness-auditor, Opus): S14 Commit Q, snapshot 9077700de8

**Verdict: no blocking issue.** The change adds assertions only, refuses none of the correct forms I tried, and turns every
wrong form I tried into `permission` at the user's line. Three should-fix items (a page sentence, a mutation class, a C test) and four notes.

[R] = reproduced or read by me this session; [I] = inferred.

## Issues
1. **should fix** `doc/modules/ROOT/pages/error-messages.adoc:783-807`: the page lists the separation texts for a list beside a block site, not the one for a node's payload
   ("calls `take` with the allocation `s->entries->rec` points to, but it may share a block with a block site of its `requires`"; at a return "promises the allocation ..."). S13 introduced the text for two open nodes;
   this commit gives it to the common case and changes the category a user sees (`lifetime` to `permission`). The diff has no file under `doc/` (invariant 8). One clause is enough. [R: grep over `doc/` at the snapshot]
2. **should fix** `scripts/lint_mutate.py:46, 2681, 2712-2722`: the class `deep-separation-dropped` drops payload rows only of blocks WITH nested blocks, so the lint's new demand at one level has no mutant in that tool.
   The unit tests in `scripts/test_lint_viper.py` do drop the rows. [R: read]
3. **should fix (small)** No C test verifies the row at a CALL at depth 1 with a node open. In `tests/memory/own_deep_payload_beside_site.c`, the twin of the turned pin, the call is at depth 2 and its two new rows are `take`'s own return (L28);
   `fnptr_node_payload.c` has returns only. The call's must-verify stands only in the self-test (`s13f_root_payload_site_one_level_has_its_row`, `src/viper/selftest_cases100.inc:601`). An int payload, two payloads, two sites,
   a tree and a return in a loop are in no test that reaches Silicon. `fresh`, `ints`, `taken_out` of `audit-q/p/good1.c` and `sites2`, `swap`, `either` of `good2.c` verify and could be taken.
4. note `scripts/lint_viper.py:6800-6809`: a text that drops a block site everywhere (the root's separation row and the payload rows) passes the lint. Not new: the base lint accepts the same text without the payload rows. The new test
   `test_the_block_sites_of_a_hand_over_of_one_level_are_not_demanded_of_the_text` pins it and leaves it to `viper_mutate.py`, which was not run for this commit (test-mutator's report 1, "Not run").
5. note `internal/questions.md:4229` ends "Not built yet." and `internal/handoff.md:195` speaks of Commit Q as to come: both are untouched in the snapshot and are stale once it lands.
6. note: il-analyst-l's [I] about a literal `NULL` handed over beside a site: I found no way to write it. An instance over a parameter beside a block atom is refused (`good3.c`, `unsupported_annotation`). [R for that form; I for "no other"]
7. note, cost **not determined**: the machine's load was 52 to 74 during my runs. Times new/base: good1 57/27 s, good2 145/202, d1 32/19, bad1 38/26, bad2 19/39, tree 13/13, `fnptr_node_payload.c` 17/15. What would settle it: the eight tests on both builds on a quiet machine.

## The five questions
1. **Where the row stands; only assertions?** Yes. [R] `fold_node` (`src/vir/lower.cpp:10795-10809`) calls `emit_assert` only; no `inhale`, `assume` or axiom in the `src/` diff. Sites: the callee's `requires` block sites at a call (11245-11257), the function's
   `ensures` sites at a return and its landings (11350-11361), none at a loop (35903-35912 passes an empty list). That a loop has none beside an instance is enforced for the two forms I wrote: a written site over the holder, and
   `(n == NULL || owns_block(n)) && owns_block(r)`, are both refused (`loop1.c`, `loop3.c`). Guarded sites, permission atoms and sites through a by-value structure beside a list are refused too (`ref1.c`: the cell atom; `ref2.c`: `b.r`; `check.cpp:5334-5349`: guards, read only).
2. **A correct program refused?** None found. [R, Silicon, c23, both builds verify] `good1.c`: record taken out and handed over beside the list, new record, null payloads, an int payload beside an int site, an int payload taken out.
   `good2.c`: two sites, the swap (new record in, old one back), two holders and a record, the holder as the result with the parameter in its first node, the taken-out record as the result, three returns. `d1.c`: the new lint fixture (two payloads, two sites).
   The holder as a site is in all of them. A "record of another node type" was covered only as a second holder beside the list.
   **Wrong programs** [R]: the nine wrong hand-overs in `bad1.c`, `bad2.c`, `tree.c` (int payload at a call and a return, second site, holder as the result, second holder, second of two returns, return in a loop, plain call, tree) are each one `permission`
   at the right line. On the base the four calls are a false `lifetime` and the five returns exit 3.
3. **The lint.** [R] Over two changed files I compared base and new lint on mutants (delete, duplicate, swap, move, copy, edit, other site, other argument, dropped rows and sites), in random order up to a time limit:
   `audit-q/lint/m2.txt` (330 of 488), `m3.txt` (174 of 715), and a first part in line order (`m1-part1.txt`). Each text that the new lint accepts and the base refuses is a text whose payload rows are exact; without those rows the base lint accepts it too.
   No moved, copied, edited or re-aimed row was accepted among those tried. The mutants past the limit were **not run**.
4. **The regeneration.** [R, own scripts `proof.py`, `mapcheck.py`] base0/vpr against q-vpr: 32132 files identical; 16 `.vpr` (eight tests, two modes) differ by inserted rows only, each of the row's shape and right before the `fold` of its own node; their 16 maps are the shifted
   base maps plus one `permission` entry per row. The other two changed files are `MANIFEST` and `.regen.lock`; new are the two new tests' files. Self-test: 10556 identical, four cases changed (one renamed), by the row and, in two, the shifted line in the `expect` comment.
   The frozen snapshot build writes the same Viper as q-vpr for the eight and the two new tests (c23), and the same two lint fixtures (maps equal but for the file name).
5. **`expect:` lines.** [R] One changed: `own_deep_limit_root_payload_site.c`, `lifetime` to `permission` @ L40. The others in the diff belong to the two new tests. I ran both new tests, the pin and the two `fnptr` tests on the frozen build (c23): each as its header says.
   The self-test case `..._has_no_row` is turned and renamed, as the owner's word allows.

## Not reached
c++20 runs in Silicon; the other five of the eight tests in Silicon (test-mutator reports them green); `test_lint_viper.py`, `lint_mutate.py`, `viper_mutate.py`; the lint over the whole of q-vpr (the lint-owner's, his report 1 was not there at 19:42).
