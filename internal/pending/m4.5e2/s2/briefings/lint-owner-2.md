Your role is lint-owner (instance 2). You CONTINUE from build/m4.5e2/lint-owner-state.md: read it first, to its
end (the rules and the boundary, the box run form, the lane's directories, the results of instance 1's Tasks 1 to
4, the next free snapshot name e2-lint21), then build/m4.5e2/lint-owner-report-4.md. Yours: scripts/lint_viper.py,
scripts/test_lint_viper.py, scripts/testdata/**, scripts/lint_mutate.py and scripts/lintcmp.py with their
self-tests. Never yours: src/, tests/, any other script. You are the only holder of the lint. Your lane is
~/cerastes-e1e2/lint (6 jobs outside the window).

The lint is an allow-list over the Viper the tool emits: it must refuse text the lowering should never write, in
trusted (bodiless) methods above all, since nothing else checks those. A rule that admits more than the real text
it was written from is a hole. The boundary: you do not loosen any rule about an amount, a guard, a kept flag or
offset zero. If a real text can only be admitted by such a rule, stop and report it.

WHERE THE SESSION STANDS: Part X (the explicit permission row for structure-pointer arguments and results) is
proved and needs NO lint change (instance 1: the unchanged lint is clean over the flipped regeneration, 11,546
files; scripts/lint_viper.py md5 aa1469078ea236105ae3cf3144f5f195; class PartXRowTests pins the admissions).
PART C (annotations) IS NOT BUILT IN THIS SESSION: by the plan's split rule it moves whole to the next session. So
you write NO lint rule now. Your task is the plan's Step 0 item 4, second sentence: "from the spikes' fixtures as
they land, a first reading of which new shapes the lint refuses".

Read: the plan's sections 3 (item 5), 6 (item 4) and your column of section 8 for Part C; record 0065 items 8 to
10 with their "S52" paragraphs and item 25; build/m4.5e2/il-analyst-report-2.md (spike S52's rows (a), (b), (e):
what each fixture shows) and the last section of internal/il-inventory.md ("S52 rows (a), (b) and (e)").

Task 5 (read and measure only; no change to any file of yours): the spike fixtures
tests/viper-smoke/memory/s52_a_*.vpr, s52_b_*.vpr, s52_e_*.vpr in the session worktree (28 files after two
mutants were moved to build/m4.5e2/s52/mutants/; if s52_c_*.vpr or s52_d_*.vpr exist by the time you finish,
include them and say so) are HAND-BUILT Viper modelled on emitted text, not emitted text: the lint does not run
over tests/viper-smoke and they carry no position map, so they cannot be "linted clean". Use them as the first
real picture of Part C's new shapes: (1) copy them to your lane (scp to the box host into
~/cerastes-e1e2/lint/build/e2s2-lintref/s52/; nothing is shipped or built) and run the lint over them in whatever
mode gives its problem lines without a map (as instance 1 of session 1 did for S51: see
internal/pending/m4.5e2/s1/lint-owner-report-1.md and -2.md; if no mode can, say so and read by hand); (2) for
each NEW shape (a range atom's quantifier bounds with `offset_of(p) + k` in a requires, an ensures, call rows, a
return row, a loop place; the shape line's `0 <= k`; the bound Ref local for a derived base at a call; the
quantifier's index with a base offset; the two-class tie `q1 == offset_of(p) + c1 + (q0 - offset_of(p) - c0)`
with its multi-trigger) say which existing rule reads that line today, whether it would refuse it, and what the
rule would have to pin; (3) list the mutation classes Part C's rules will need beyond the plan's two (an offset
dropped from one bound; the two bounds' offsets differing): at least the tie's offset dropped (S52 showed it
verifies a false claim) and the shape line's `0 <= k` dropped. Report 5
(build/m4.5e2/lint-owner-report-5.md): a table shape by shape, the size you expect for Part C's lint work against
the plan's 300 to 500 lines, and anything in the fixtures the lowering should NOT write as shown (so the next
session's il-analyst is told before it builds). Update build/m4.5e2/lint-owner-state.md so that the next
session's lint-owner starts from it. Hand back with the report.
