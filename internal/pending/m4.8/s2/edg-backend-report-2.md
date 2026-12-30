# edg-backend instance 2 (M4.8 s2): origin of every check row of the base (question 2347 (b), measurement)

**Verdict: done. Every check row of the base has an origin (0 without), the patched regeneration is byte-identical to the base's, and all 60,279 mutant records of lane-m/all.jsonl so far join on (test, mode, Viper line) with the same row text. 682 (origin line, jump) pairs on 630 lines of lower.cpp; 29 of the 404 that hold a user-category row or an exhale have no mutant.** Nothing committed; nothing under W/src, W/scripts, W/tests edited.

## Patch and proof
- Patch: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s2/origin-patch.py (applies it) and /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s2/origin/origin.patch (the diff of origin-wt at 1a51161637): lowered.h (who built each LStmt, LClause, LInvariant, Check, Meta), 4 lines in obl() (lower.cpp), emit.cpp, pipeline.cpp. Active only with CERASTES_ORIGIN set. Binary: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s2/frozen/origin-patched/cerastes.
- Regeneration (/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s2/origin/regen.sh, -j 8, 1110 s, rc 0) into /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s2/origin/vpr: 19,893 .vpr + 19,893 .map, all byte-identical to s1/base/vpr, none missing on either side (/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s2/origin/identity.txt). No Silicon.
- Deviation from the briefing's wording: the sidecar <file>.vpr.origin holds return-address offsets (chains), not file:line; origins.py turns them into file:line with addr2line.

## Tables (/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s2/origin/)
- origins.tsv: test, mode, vpr_line, row, origin (lower.cpp:N), function, how, jump, callers (next one or two frames), category, flag. 2,570,773 rows.
- origins-by-line.tsv (per origin and jump, with rows_mutated), origins-unreached.tsv (the 29), origins-count.txt, origins-missing.tsv (empty), wrappers.txt.
- Line numbers are the BASE's (6a648313a2 / 1a51161637), not HEAD's and not the patched file's.
- Script: python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s2/origin/origins.py (about 3 min; reads lane-m/all.jsonl).

## Counts
- Origins by kind (pairs): clause 246, emit 211, obl 134, exhale 61, block_rows 13, named_const 9, stmt 4, check (a measure) 3, meta 1.
- Rows by kind: clause 892,974; obl 661,633; emit 556,604; block_rows 316,601; named_const 83,921; exhale 48,496; check 10,125; stmt 365; meta 54.
- 404 pairs hold a user-category row or are an exhale; 278 hold only internal or unmapped rows (never mutated by design).
- 29 unreached (no row of an error test at an expected C line, by check_rows / exhale_rows / measure_rows, first mode as load_case takes it, plus all.jsonl): 3 are measures (loop, lower.cpp:36708, 6,702 rows; pure function 42971, 1,936 rows: NO class drops a loop's or a function's decreases, so these can never have a mutant), the rest mostly exhales before a particular jump and static-owner rows (origins-unreached.tsv).
- 3,267 prelude/declaration lines (requires/ensures/decreases of prelude functions) have neither a map entry nor an origin: not check rows.

## Choices
- Origin: the obl() caller when the row's meta came from obl(); else for a measure the line that assigns the Check; else the first frame that builds the statement or clause and is no wrapper. An exhale: its line plus the next goto/label/block end at its level (suffix numbers removed). block_rows: the add(...) line.
- Wrappers skipped (origin = caller): assert_stmt, emit_assert, emit_ending_assert, emit_marked_row, emit_member_ground, auto_invariant, named_const_check, clause_checks, obligation_clause, internal_check, internal_guard, case_split, meta, inv_framing_meta, the first ending_row overload; and 47 of 79 lambdas, those handed the condition or a Meta (E cond/expr/e/body/first/perm, low::Meta): the alloc/freeze/program_start `clause`, the `row`/`add`/`emit`/`add_as`/`split`/`string_row` adders, push_contract (list: wrappers.txt).
- NOT skipped, a judgment the lane may revisit with the callers column: helpers that compute the condition from what they get (ending_row, exit_share_row, exit_leaf_share_row, wand_row, cell_held_row, global_held_row, leaf_held_row, push_clauses, call_atoms' leaf_marked_rows, wf_method's go and ni_row, wblock_rows' hoist): their own line is the origin, so all their callers share it.
- Flags: "also:" 1,337 rows (a line with more than one obl chain; the first is taken, the others listed); "emit_full-no-obl" 54 (a termination check whose meta was replaced after obl(): the line that built the meta).

## To do by others
- Rerun origins.py when phase 1 has ended: rows on lines that are no check row (walk, freeze, chain mutants) are listed only for mutants already in all.jsonl (about 60 % of phase 1), and rows_mutated counts them.
- The grouping (origin, class, category, diagnostic) and its open count: NOT DONE (test-mutator-M's join).
- origin-wt (1.1 GB, a registered worktree) and origin/vpr (3.1 GB of /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s2/origin) are kept; remove at the session's cleanup.
