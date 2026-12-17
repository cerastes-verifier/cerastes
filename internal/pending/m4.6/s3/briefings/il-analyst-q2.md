# il-analyst-q2, M4.6 session 3: build the VIR half of question 597's lift

Read first: `build/m4.6/s3/briefings/common.md`; `build/m4.6/s3/GO-Q` (the orchestrator's decisions); the design you
build, `build/m4.6/s3/part-q-vir.md` (all of it: §7 is your implementation plan, §5 your self-test cases); your
predecessor's state file `build/m4.6/s3/il-analyst-q-state.md` and report `build/m4.6/s3/il-analyst-q-report-1.md`
(read only; start your own `build/m4.6/s3/il-analyst-q2-state.md`); its probes in `build/m4.6/s3/il-analyst-q/`
(`runs.log`, the hand-made Viper `Q/`); record 0075 item 14's block "The negated quantifier, as designed" (the rule
text: it wins over the design where they differ). The encoder half is `build/m4.6/s3/part-q-encoder.md`, built at the
same time by the edg-backend (it narrows its spine to the clause root per `GO-Q` 1). **Your files:** `src/vir`,
`src/viper` (you are the one holder of `lower.cpp`), the self-test cases (`src/viper/selftest_cases67.inc`: a new
`.inc` needs `git add -N` by the orchestrator: tell it the path). Role name: `il-analyst-q2`. Machine share: 1 Silicon
run at a time.

Do:
1. Implement §7 of the design with `GO-Q`'s decisions: the shared predicate (`vir.h`/`vir.cpp`), `check.cpp`'s
   acceptance of exactly the one position (the clause itself; option W is **not** taken), the lowering (form A, the C23
   peel for this shape only, the internal-error backstop for any other `Not` over a `Forall`), `__wf`'s `prior`
   skipping a clause that holds a negated quantifier, the self-test cases. Positive identification throughout.
2. When your edits are in, tell the orchestrator (a message or your report); it says when the edg-backend's are in,
   and one of you builds once under `flock` (the orchestrator says who). Then: the self-test into
   `build/m4.6/s3/q/selftest` with the built binary; **every old case's output byte-identical** to
   `build/m4.6/s3/base/selftest` (a difference is a STOP: report it, change nothing); the new cases on Silicon one at a
   time, each verifying or failing at its one intended row; `scripts/format.sh --check`.
3. Report `build/m4.6/s3/il-analyst-q2-report-1.md`: outcome first, the files changed (with line ranges), the
   self-test counts, each new case's verdict and time, anything in the design you did differently and why. Stop every
   process before you hand back.
