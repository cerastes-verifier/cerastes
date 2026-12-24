# Re-read 1: the fixes of Audit F (B1, S2) and Audit FL (FL-1, FL-4), snapshot f2 = 4de1697573 against f1 = 65a6b349f9 (the lint against fl1 = f08393cee0)

2026-12-24, 17:09Z to 17:40Z. soundness-auditor (Opus). [R] = run or read by me this session; [I] = inferred. Programs `audit-r1/p`, outputs `audit-r1/out/<program>.<mode>.<binary>`, lint logs `audit-r1/mut` and `audit-r1/lint-f2*.txt`.

## Verdict: CLEAN. No blocking item. B1, S2 and FL-1 are fixed, FL-4 is tightened as described; one small should-fix (a missing test).
No wrong program verified and no correct program was refused by the new row. No `inhale`, `assume` or axiom in the `src` diff from 6d1f43fef3 [R, grep].

## Blocking
None.

## Should fix
**R1-1. No test pins S2's sentence, nor the row that carries it below the root.** `src/vir/lower.cpp:9696` (the allocator row) through `lower.cpp:11254` (the stem). A grep of `tests/`, `selftest.cpp` and the `.inc` files finds neither stem [R]. A block of vlibc's below the node handed over is a refusal that item 17 newly reaches (`a->next`), and no must-fail test has it. `audit-f/q/v02_vlibc_node_below.c` (L14 and L21, one `permission` each on f2) can be registered as it is; C23 only.

## Notes
- **R1-2. Time.** Nodes with three payloads beside two block sites gave no result in 280 s (`x01`, `x02`, and the correct `c01`), at a machine load of 47 to 70. The base gave none for `x01` either; `x02` and `c01` were not run on the base. With two payloads and one site f2 finishes: `y02` (correct) verified in 91 s, `y01` (wrong) refused in 120 s; the base took 59 s and 67 s, stopping at its held row. These times are no measurements.
- **R1-3. Two older false alarms of the lint** on correct encoder output, neither form in the corpus: a `cerastes_owns_vlibc_block` site beside a list (`s02`, 8 problems) and the literal `NULL` as the site's argument (`x17`, 1). Fail closed; the rules that refuse them are the base's [R code].
- **R1-4.** With one open node the record of the first node is still a false `lifetime` at a call and exit 3 at a `return`. The record and question 1208 say so; the line in `internal/notes/m8.md` is still owed at the close.

## 1. B1: sound
- **The auditor's five** (f2, C23): b01, b02, b03, b05, b08 give exactly one error each, `permission`, the payload's separation row, at the right line; b01 also shows the note at the `ensures` [R]. The three new root tests give their expected line in C23 and C++20, and `own_deep_limit_root_payload_site.c` and `own_deep_limit_null_test_after_call.c` in C23 [R].
- **Correct programs, all verified** [R]:

| form | program |
|---|---|
| record taken out of the first node, handed over beside the list | b07 (return), `c05` (`int` payload), `c22` (tree node) |
| record swapped for a new one, the old one handed over | `c02` |
| null payload | `c03` |
| a parameter's record passed through | `c04` |
| record of another node type, two lists open or held in one call | `c06` |
| two payloads in the node | `y02` |
| vlibc block as the site | `s02` |
| fresh record | b06 |

  The holder is itself a site in every one of them. Two plain sites beside one list: no verdict (`c01` timed out).
- **Further wrong programs, one true error each unless said** [R]: record of the second list's root (`x03`), parameter stored and promised back (`x16`), freed site (`x18`), freed root payload (`x19`), one branch only (`x20`), tree (`x21`), mutual pair (`x22`), second of two payloads (`y01`). `x17` (`NULL` as the site) gives two at the call.
- **No new exit 3 found with d > 1**, timeouts aside. The one gap I looked for is closed by the reader: a block site whose own `owning` leaf is the list's record (`x04` to `x06`) is refused, exit 2. An instance over a node parameter beside a block site is refused too (`z01`, `z02`), so the self-test's form does not exist in C.
- **d = 1 unchanged** [R, `d1.py` over f2's own regeneration]: 15338 files equal the base's (text and map), 180 differ, and every one of the 180 has a nested block. Against f1 exactly the three programs named by the il-analyst change, in both modes, plus the four new tests. The payload row stands in 12 files, all with nested blocks. `rejections.txt` is identical in base, f1 and f2.
- **Code** [R]: at a loop `sites` is empty, so the row and its empty `separation` function are never reached there.

## 2. S2: sound
The stem reaches a user only through the allocator row of a vlibc heap program: the block rows use the "without owning" text, and the value rows the "while ... has no value" text. Seen on f2: "calls `take`, which needs the list `a` owns, and folding it back needs `a->next` to be a block of the platform's allocator (`owns_block`); ..." and "... folding one node back needs `b` to be ...", also for a payload (`a->rec`). Each is true and English. The loop's and the return's sentences do not use the stem and read well (`s01`). No map of base or f1 held either stem, so no golden text moved.

## 3. FL-1, FL-4 and the root's rows in the lint: sound
- **FL-1:** every C23 program of the corpus with a clause over two roots: 30 files, 88 dropped units, 0 accepted (`units.log`). `drop_m.vpr`: 4 problems, as at the base.
- **Against the base lint, same mutants:** 48 base-clean list files, 2,722 mutants: none that the base refuses is accepted by f2. This run used the rules of `_lint_vpr_variants` (without the type-witness rules, which the diff does not touch) and was stopped by me at 49 of 482 files. On three files with nested blocks and a plain site (359 mutants, 47 accepted) the base has no problem that it did not already have on the unmutated file.
- **Older, unchanged:** a `requires` whose ONLY unit is dropped passes both lints (113 of the mutants above).
- **FL-4:** the value and flag cells must pair, over members whose length is stated; what is left open is what the lint-owner lists.
- **The root's payload rows:** on `deep_payload_d2.vpr` each of the 8 rows was dropped, doubled, altered five ways or moved to six places: all refused. The final lint refuses f1's old form.
- **No false alarm on f2's output:** all 370 files with nested blocks and the `s13f_*` self-test files (395), and the other files with a list predicate (1144 in that run): clean. The nine `deep_*` fixtures are byte for byte what f2 emits, maps included.

## 4. What else changed: nothing that should not have
The page texts for S3, S4 and the listed limit, `encoding.md`, the record and question 1208 agree with the code. The two console outputs in the pages (`lists_owning_second_unset_error.c:66`, `permission_payload_shared_error.c:62`) are what f2 prints. No `expect:` line changed; one `Pins:` comment did. The self-test floor 5225 is f2's own count (5225 / 1597, 0 problems, read in its log).

## Not reached
- The test suite, `test_lint_viper.py` and `test_lint_mutate.py`: not run by me. The lint-owner's logs (read) say 2920 and 138 OK, on files that equal f2's.
- The final lint over the 14,000-odd f2 files without a list predicate. C++20 for my own probes. A quiet-machine time for three payloads.
- The il-analyst's timing table of `own_tree_two_children.c`: not reproduced.

## Against the rules, and processes
- From about 17:16Z to 17:18Z four verifier runs of mine were live, not two: my second batch waited on a wrong process number.
- One Bash call held `cd /` in a subshell (no effect).
- I stopped two of my own runs (`x01`, `y01` on f1, no longer needed) with their java and z3 process groups, and three of my mutation runs. None of my processes is left. Nothing was written outside `audit-r1/`.
