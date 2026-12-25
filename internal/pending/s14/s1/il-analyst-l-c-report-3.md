# il-analyst-L (third instance), report 3: Audit CB should-fix 1
Patch `$S/il-analyst-l-c/kb-cases.patch` over snapshot cb (f1f912fe74): 2 reject cases in `selftest_cases101.inc`, `VIR_REJECTIONS_MIN` 1662 -> 1664; dry run passes on `cb-wt` [R]. It is over cb only: on $W today the `check.sh` hunk fails (W holds Commit 1's floors, not c2's 1662).
Self-test with it [R]: 5301 lowering + 1664 rejection cases, 0 problems; format clean (vir/viper sources of cb).
Cases [R]: `s14c_reject_loop_with_a_keeps_clause` (check.cpp's rule); `s14c_reject_head_unfold_in_a_loop_with_a_keeps_clause` sees `kept_walk`'s `keeps_clause` (the loop "is no kept walk"). With either source line disabled, its case fails.
No counsel call; no process of mine is running.
