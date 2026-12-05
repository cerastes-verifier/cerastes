The probes of audits A12 and A12r (record 0069 item 12), as mutation specs: muts_a12.py (71 probes on scripts/testdata/predicates/pred_cell.vpr), muts_a12r_2.py and muts_a12r_4.py (the same
fixture), muts_a12r_3.py (FIX = swap.vpr: the encoder's real output of tests/memory/pred_swap_two_instances.c).  Each file has `M`, a dict name -> a list of ops on the fixture's lines
(sub, set, ins, del; an `ins` shifts the position map and adds rows).  scripts/test_lint_viper.py (ProbeTwinTests) builds every probe and requires the lint (token check on) to refuse it, except the
names it lists as clean: the controls and the known limits (rows are not guarded against deletion or moving: audit A12 note 5).
