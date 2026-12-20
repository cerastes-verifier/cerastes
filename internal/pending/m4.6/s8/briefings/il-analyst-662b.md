# il-analyst-662b (M4.6 session 8): question 662's rule, redesigned (design only)

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s8`). Role `il-analyst-662b`: report
`$S/il-analyst-662b-report-<k>.md`, state `$S/il-analyst-662b-state.md`, scratch `$S/il-analyst-662b/`. **Machine share: 2
verifier runs** (direct `cerastes verify` of a probe under `setsid timeout 300` with `$S/frozen/base/cerastes`, or the
regeneration hook; never `run_tests.py`). **Design only: no edit outside `$S`.** This rule is built in a later session,
after the owner answers; your design is what the owner will be asked about.

**Start from** your predecessor's work: `$S/il-analyst-662/design.md` (all of it), `$S/il-analyst-662-report-1.md`,
`$S/il-analyst-662-state.md`, its probes `$S/il-analyst-662/p/` and scans `$S/il-analyst-662/cand/`, `scan2.txt`; and
`$S/briefings/il-analyst-662.md` (the original question).

**What changed.** The predecessor's rule B (design 3.3) walks `&&` and `||` operands and `?:` arms as "asserted" whatever
their polarity, so it does not implement its own criterion (3.2: the model's identity is stronger than C's equality
exactly at a positive `==` / a negative `!=`, and wherever the comparison's truth is tied to another value). The
orchestrator's probes, `$S/orch-662/pc_polar.c` (`ensures(r, (a == b || r == 0) && (a != b || r == 1))`) and
`pc_polar2.c` (`ensures(r, r == 1 || a != b)` and `ensures(r, r == 0 || a == b)`), are `pc.c`'s contract rewritten; B
accepts both, and the tip verifies each caller's `ensures(r, r == 0)` for `same(&x[1], &y[0])` (both `verified` on
`frozen/base`), which an honest `return a == b;` can falsify.

**Redesign** (`$S/il-analyst-662b/design.md`, every claim [R] or [I]):
1. The line by **polarity and operand role**: which occurrences of a pointer `==`/`!=` in a bodiless function's `ensures`
   are sound under the identity reading with no stated condition, as positive identification. Candidates to argue for
   or against, each with a program: (a) a top-level conjunct (`&&` from the root) in either polarity (`r == a`,
   `*pp == old(*pp)`, `r != a`); (b) a model-weaker occurrence anywhere a polarity is defined (`!=` positive, `==`
   negative: C's reading implies the model's), e.g. `x != &g || *x == 2`; (c) a model-stronger occurrence under `||` or
   in a `?:` arm when an operand is the result (`r == NULL || r == p`, `c ? r == a : r == b`: the function constructs
   `r`, it does not decide by comparing) versus when both operands are inputs (`r == 1 || p == q`: refused); (d) every
   value position (an operand of another operator, a `?:` condition, an argument, a `pure` function's body reached
   from the `ensures`): refused unless the row's condition is stated (predecessor's S1 to S3). Look for an escape of
   each accepted form (try to write `pc.c`'s claim through it) and show the probe.
2. The suite's impact of the redesigned rule (which existing tests and doc examples change verdict; the
   `old_loop_entry` pair flips under any rule): exact list, from the predecessor's scans plus your own.
3. The trusted `requires` dual (`$S/il-analyst-662/p/req_ne.c`): the same analysis in one paragraph, and whether the
   same line works there (not to be built unasked).
4. A one-paragraph statement of the rule a user would read (for `annotations.adoc`), and the record text (an amendment
   of decision 0037 item 12, with question 662).
Report 1 and hand back.
