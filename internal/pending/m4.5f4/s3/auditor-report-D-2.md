# Re-read D (Audit D's fixes; soundness-auditor, scoped, 10 min) — saved by the orchestrator from the hand-back (condensed)

Snapshot build/m4.5f4/s3/audit-D2 (5e9f6b37 over c56cfa01), frozen base/bin; 09:29-09:36 ET; output /tmp/claude-1000/rereadD/.
**Verdict: no blocking finding.** Every fixed passage says what the tool does; every new pin gives exactly its rows
for its stated reason (17 runs: beside_site 3 rejections; strict_owner 7; strict_owner_direct verified;
direct_leak leak L34; comma_deref permission L21; global_deref permission L51; reject_restrict 6 rejections (L24/L31
record 0064 item 19; L25/L26 0069 item 4 / 0071 item 4; L32/L33 0071 item 5); invariant_reads_first permission L22;
contract_reads_first permission L42 + postcondition L47). Passages checked: N1 (p/n1_prev_link.c verifies), SF5, SF1
(tutorial stack under --strict-owner 7 rejections; an `owning` local over a list node refused, record 0071 item 3),
SF2 (marked_holder rejected at the member; declared_later at the first covering clause; uncovered verifies), SF3, the
hand-over bullet, the uninitialized paragraph (all four texts printed by the tool; the iteration-end one only by a
probe), the C++ type name, the two tutorial line pointers.
- **SF1** two limit pins are not correct programs: comma_deref's `return v + c;` and global_deref's `return v - 1;` may
  overflow (probes p/comma_mended.c, p/global_contrast.c: overflow once the limit is mended). Suggest `return v;`,
  `return 0;`.
- **SF2** own_list_reject_restrict.c's first-run correction from 2 to 6 rows (same cause, other lines) is recorded only
  in the file; question 160 names "another line or a neighbouring category", question 498's precedent settled a count;
  wants an entry in internal/questions.md and the status. Its Pins line still says "once per function at its head".
- N1 beside_site pins live/reads/range, not `cerastes_owns` (probe: rejected, same message). N2 the uninitialized
  paragraph gives no `return` text ("returns `s->head->value` without a value, but its contract promises the whole
  allocation with its contents") and sits right above the general listing. N3 the C++ note only on the first leak
  quote. N4 the `postcondition` of a read in an `ensures` is reported at the `return` (note at the clause). N5
  strict_owner.c names direct.c as twin; it copies own_list_stack.c.
