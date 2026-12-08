# Re-read of the Audit C fixes (soundness-auditor, scoped), snapshot 21e74eb4 over 0bb151a7 — saved by the orchestrator (condensed)

**No blocking finding.** SF1, N3, N1 fixed as described; ~30 min; output /tmp/claude-1000/rereadC/; c2/bin = c3/bin
(md5), both hold the SF1 and N3 strings; c/bin neither; no inhale/assume in the diff.
- **Check 1, SF1: HOLDS.** Every place the vlibc spelling was read as the list is refused on c3/bin (C23,
  `unsupported_annotation`): loop invariant (while, for, a local), `requires` (also `n == 0`, in a conjunction, beside a
  plain site), `ensures`, a plain vlibc site over a holder or node; the written measure refused by an earlier rule (as
  before). Already-refused shapes still refused; C++ refuses every vlibc atom (M7 rule). `list_site_pointer` has three
  callers (encode.cpp:8411, :8508, :8924), each handles the flag; a non-list pointee returns before the vlibc test.
  Nothing that verified fails: 640 runs (320 own_list*/pred_loop* files, both modes) c/bin vs c3/bin: 178 rejected runs
  byte-identical output, 462 .vpr byte-identical; tests/vlibc/owning_field_vlibc.c and own_list_loop_dispose.c verify.
- **Check 2, N3: HOLDS.** 108 of 462 map pairs differ in 1540 rows: only the message; exactly two old-to-new patterns
  (entry, back edge), 770 each; 308 internal and 1232 permission unchanged; call/return callers (lower.cpp:10217,
  :10296) pass no `loop_why`; no call or return row changed. benh.c: termination L34, permission L39 (new text).
- **Check 3, N1: HOLDS** (two comment lines, vir.cpp:2739-2740; `call_alone_ok_` exists, check.cpp:2033, :2045, :8414).
- **SF-A.** The SF1 refusals have no test: encode.cpp:7707 (vlibc site over a holder/node), :8424 (contract), :8514
  (invariant) can be deleted with every test green. Pins: /tmp/claude-1000/rereadC/p/s2.c (L13 invariant, L23
  contract), s4.c (L15, L16, L22, L23 site over holder and node; L30 ensures); `mode: c23` only; the invariant pin
  needs a written measure (N-b).
- **N-a.** The fix report's "c vs c2 9114 identical" covers no list-loop file (c/vpr holds none); the re-read's own 462
  pairs close it. **N-b.** A refused invariant without a written measure also reports `missing_decreases` (existing
  path). **N-c.** A third message changed: a loop fold's heap-mismatch row in a vlibc-heap program now reads correctly
  (vh.c verifies on c3; no test has it). **N-d.** `|| vlibc` in `list_measure_instance` (encode.cpp:8925) unreachable.
  **N-e.** In `close_source` the vlibc reason now comes first (guarded or by-value vlibc sites: same category, new
  reason). **N-f.** The four list_loop* lint fixtures hold the old loop text.
