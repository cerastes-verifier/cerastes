# M4.5f2 session 1: details kept for later commits

- `partR-encode.md`, `partR-vir.md`: Commit R's classification of every source text that named M4.5f2 (by
  edg-backend and the il-analyst). Texts marked **MIXED** cover a form this row lifts and one that stays; each is
  split by the commit that lifts its form (audit AR, should-fix 1: encode.cpp ~24710, ~24720, ~9425, ~10265;
  check.cpp ~1296, ~1402, ~7087/~7093, among others). **Gate for the row's last commit:** `git grep -n 'M4\.5f2' --
  src/ scripts/lint_viper.py` returns only hits that are justified (history comments).
- Audit AR's note 2: encode.cpp ~8597's text holds only while invariant instances are refused earlier (~8419);
  Commit 4 (record 0070 item 10) must not route an invariant's instance through that branch with the text unchanged.
