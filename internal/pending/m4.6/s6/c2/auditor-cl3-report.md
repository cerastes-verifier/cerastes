Audit CL3 (M4.6 session 6): the lint's rules RO1 to RO7 for Part C2's read-only rows
Snapshot: build/m4.6/s6/audit-cl3-wt (2906dd51). Oracle: build/m4.6/s6/base-wt (cfe85aa1).
Time box: 13:28 to 13:48 EST (20 of 45 minutes). [R] = I ran it and read the output; [I] = inferred.

VERDICT: BLOCKING (one item, B1; three exhibit files).

Paths below: W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6,
A = W/build/m4.6/s6/audit-cl3-wt, ATK = /tmp/claude-1000/s/148884288000/scratchpad/atk (exhibits, each with its .vpr.map).
Lint command for every exhibit: cd A && PYTHONDONTWRITEBYTECODE=1 CERASTES_JOBS=1 python3 scripts/lint_viper.py <file>

---------------------------------------------------------------------------------------------------
BLOCKING
---------------------------------------------------------------------------------------------------
B1. A holder's return rows dropped whole: accepted when the body has no `label l_end` (criterion 3).
    This is C1's first blocking shape recurring for read-only groups.
    Where: A/scripts/lint_viper.py:19902-19903 (ro_body):
        labels = [x for x in lines if re.match(r"^\s*label\s+l_end\s*$", ...)]
        if len(labels) == 1 and labels[0] not in exits:
    The C1 rule it was ported from refuses the other case (lint_viper.py:19265, `if len(labels) != 1: add(... "a holder's
    body ends in exactly one `label l_end`")`); the read-only rule has no such branch. With no `label l_end` there is
    no `goto l_end` to check either, so a holder needs no return rows at all.
    Exhibits, all derived from scripts/testdata/part_c2/emitted_ro_chain.vpr:
    (a) ATK/R1_g_label_renamed_run_dropped.vpr: in `f_g__0` (names K) the three return rows deleted and `l_end`
        renamed `l_fin` (`goto l_fin`, `label l_fin`).            lint: "lint_viper: 1 files clean" [R]
    (b) ATK/X14_edge_holder_label_renamed_return_run_dropped.vpr: the same in `f_f__1` (holder by its edge), the
        pre-call rows kept.                                         lint: snapshot ACCEPTS (exit 0) [R]
    (c) ATK/X15_edge_holder_no_goto_no_label_return_run_dropped.vpr: in `f_f__1` the three return rows and the
        lines `goto l_end` / `assert false` / `label l_end` deleted (six lines, nothing renamed).
                                                                    lint: snapshot ACCEPTS (exit 0) [R]
    Silicon (pinned jar and z3, one verifier) on (a), (b), (c): "finished verification successfully" each [R]: they
    are valid Viper, not parse rejects.
    Control: the unedited twin with only the rows dropped (R0) is refused: "a `return` of a holder asserts the rows
    of the read-only groups it holds first" [R]. The C1 analog (emitted_keeping_holder.vpr, `f_f__0`: label renamed,
    both runs dropped) is refused by base and snapshot: "a holder's body ends in exactly one `label l_end`" [R].
    Fix (the lint-owner's): the `len(labels) != 1` refusal in ro_body as at 19265, with twins for a direct holder and a
    holder by its edge (renamed, removed). Related, not an exhibit: `goto <another label>` is not a return to either
    rule; ATK/R4b_g_goto_other_label_before_l_end.vpr is lint-clean [R], but its only path runs into a reachable
    `assert false` and Silicon refuses it ("Assertion false might not hold") [R]; with exactly one `label l_end` I
    found no verifying variant.

---------------------------------------------------------------------------------------------------
SHOULD FIX
---------------------------------------------------------------------------------------------------
S1. RO5's store check reads only the leading identifier of the receiver (lint_viper.py:19933,
    `recv = re.match(r"[A-Za-z_$][\w$']*", lhs)`): a store whose receiver is an expression over a tainted local is
    accepted. ATK/W1e_value_store_through_loc_of_tainted_temp.vpr (ro_mix_mutable; `t__0 := loc(block_of(ga_T__1),
    offset_of(ga_T__1) + 1)` then `loc(block_of(t__0), offset_of(t__0) + 0).v_int := 9`): snapshot ACCEPTS [R].
    Silicon refuses it ("insufficient permission to access loc(block_of(t__0), ...).v_int") [R], so no share above
    write / 2 exists: not blocking under the four criteria, but the rule's stated guarantee is not met. The twin
    `t__0.v_int := 9` is refused [R].
S2. The position of a read-only group among other rows is not pinned, and the mask (lint_viper.py:20147) hides the
    group from the base rules that pin positions. Accepted [R]:
    ATK/X8_groups_before_the_facts_row.vpr (a holder's groups before its global facts `requires`),
    ATK/X9_ro_group_inside_the_mutable_arrays_group.vpr and ATK/X9b_ro_group_before_the_mutable_arrays_group.vpr
    (in `program_start`, T's group between the rows of the mutable g's group, and before it).
    The stated facts are the same set, only the order differs, which is why I do not call it blocking. By the letter
    of criterion 1 ("a `program_start` row out of place") X9 can be read the other way: the orchestrator's decision.
S3. A clause row that names a read-only block and is no permission row is accepted in any form
    (ro_scan_rows, lint_viper.py:19648): ATK/P7a_holder_requires_extra_value.vpr (`requires loc(GB_A__0(), 0).v_int
    == 99` after the groups, where program_start says 5), P7b (the same as `ensures`), P7f (`requires false &&
    (len(GB_A__0()) == 2)`): lint clean [R]. The body form of a contract read is pinned (ro_body_line_problem); the
    clause form is not. Not a regression: the base accepts a raw value row of a mutable global in a `requires` of an
    untagged file (ATK/U7_untagged_raw_value_row_in_requires.vpr, base and snapshot accept [R]); the fact is the
    function's own precondition, which a user contract can state through the framed read. Where a clause is assumed
    it is refused: the entry's `requires` (P7c, P7d: "it takes no `requires`") [R]; a bodyless `ensures` (Y1, Y2 on ro_chain: "a bodyless
    method's `ensures` is assumed, and this one states a fact about a read-only block") [R]. By the letter of criterion 1 ("a value row the initializer does not give")
    P7a can be read as blocking: the orchestrator's decision. My reading: should fix.
S4. `program_start`'s value-row rule accepts `loc(GB_h(), 0)` of any declared global (lint_viper.py:1774, 1953, 2105),
    so a pointer global may be given a tagged block's address (the lint-owner's item 3.1). NOT reproduced: no file in
    c2/st has that row and I did not hand-build one. By reasoning [I] it is fail-closed (a reader through the pointer
    holds no group; nothing above write / 2), but it makes the holder set and RO5 blind to the block, and K12 means
    the encoder never writes it. Settled by: one hand-written file with a pointer global, through the lint and Silicon.
S5. No twin and no `ro-*` class covers B1's shapes, S1's receiver or S2's positions. The lint-owner's mutcheck weakens
    conditions that exist; a missing condition has no mutant.

---------------------------------------------------------------------------------------------------
NOTES
---------------------------------------------------------------------------------------------------
N1. `lv.lint_vpr` in process (what ReadOnlyBlockTests.problems calls) has no token stage; the CLI has. Dropped
    return rows with `goto l_end;`, `if (true) { goto l_end }` or `res := res; goto l_end` are accepted in process and
    verify in Silicon [R], and are refused by the CLI only by record 0067 item 17 ("one thing per line", `;` not in
    the allow-list) [R]. The return rule depends on that stage; nothing says so.
N2. The lint does not pin the presence of a read's bounds, permission, flag or overflow row, nor the result's range
    `ensures`: dropped in ro_two_blocks / ro_mix_mutable, accepted (G4 to G8, G12) [R]. The base does the same for
    a mutable array in an untagged file (U1 to U6, base and snapshot accept) [R]: old behaviour, not a regression.
N3. Criterion 4: no regression found. A tagged file with a defect outside C2's rows is refused with the base's own
    message: `inhale true`, tagged `assume false`, an added axiom, a mutable value out of range, a mutable liveness
    row twice (G2, G3, G9, G10, G11) [R]. Without a tag `lint_read_only` returns before masking anything [I: code].
N4. The orchestrator's run: cl3-lint/st.out ends "1 problems in 4588 files", the "no MANIFEST" line of the directory
    form (the lint-owner's item 5) [R]; cl3-lint/vpr.out was still being written when I stopped.

---------------------------------------------------------------------------------------------------
ATTACKS REFUSED (each by the rule named in its message) [R]
---------------------------------------------------------------------------------------------------
program_start: a value row mixing a tagged and an untagged name (P1a); a second liveness share behind `&& len(GB_g)`
(P1b); a second permission row or a value row with the bound variable named `GB_z` (P2a, P2b, P2c); a facts row that
makes two liveness cells one (P3); `program_start()` twice, in a holder, later in the entry (P4a, P4b, P4c).
Value row naming another block (C1's second blocking shape): in `program_start`, in a holder's `requires`, in its
`ensures` (P6a, P6b, P6c): refused, "byte for byte".
Calls: all rows of the holder by its edge dropped with the call in a one-line `if`, with `;`, as two statements, over
two lines, with a space before `(` (R5a to R5g); only the pre-call run dropped (R6a, R6b). Returns: `goto l_end` in
a multi-line `if` (R10c); a label after `label l_end` (R4).
Stores and permissions: W1, W1b, W1c, W1d, W1f, W2 (`inhale` through a temporary), W5, W5b (`ga_g := loc(GB_T(), 0)`),
W6. A function with a value postcondition (X12), a predicate holding a cell whole (X13, X13b): base rules.
Caveat: batches P, R and W ran in process (N1); every ACCEPT in this report was re-run through the CLI.

---------------------------------------------------------------------------------------------------
NOT RUN / NOT READ
---------------------------------------------------------------------------------------------------
The whole-corpus lint (the orchestrator's). test_lint_viper.py, test_lint_mutate.py, lint_mutate.py's `ro-*` classes,
mutcheck.py, lintcmp.py: none re-run, so the lint-owner's counts (2455 tests, 74 tests, 0 clean mutants, 0 newly
refused) are NOT reproduced. Not attacked: the map pins of the rows and of the lend row, the loop rows, the two
contract-read chains, the zero rest, tag placement (the lint-owner's twins only). Not read: part-c2-vir.md sections 2
and 4, and the CL / CL2 reports (I worked from the briefing's two shapes, the rule text and the emitted files).
Processes: every lint and Silicon run of mine has ended. A corpus lint (pid 1162149) and a Silicon on `program.vpr`
with 16 verifiers were running and are not mine: untouched. Nothing written into the repository or the worktrees.
