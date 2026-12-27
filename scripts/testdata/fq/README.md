# scripts/testdata/fq

Viper the lowering wrote at 104d615009 (record 0082, M4.5e3 session 1), copied unchanged:

- forall_max_index.vpr: tests/memory/forall_max_index.c (C++20): reads that name no binder (`a[r]`, `a[j]`).
- forall_invariant_unframed_read.vpr: tests/memory/negative/forall_invariant_unframed_read.c (C++20): the one literal `false` the lint admits,
  a flag row that both framing runs of its loop assert with the consequent `false`.
