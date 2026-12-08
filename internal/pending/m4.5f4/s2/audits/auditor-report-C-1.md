# Audit C round 1 (soundness-auditor), Part C, snapshot 0bb151a7 over df80d0ce — saved by the orchestrator (condensed)

**Verdict: no blocking finding.** ~110 hand-written attack functions and 78 feasibility markers; no wrong program
verified; checks 1-8 HOLD. ~50 of 120 minutes; output /tmp/claude-1000/auditC/ only (nothing in the worktree);
frozen c/bin (md5 checked); one probe at a time.

- D4, D5, D6 (the diagnosed limits): none can let a wrong program verify (extra failing asserts; nothing assumed);
  diag v1/v6 verify, v2 `termination`; the converse (`swap_forever` relinking two nodes each iteration) reports
  `termination` (p/b1.c:97); h2.c verifies; c1.c `permission` at L13 on c/bin and b3/bin (pre-existing, not list).
- 1 (no cell or token twice with sites in the frame): HOLDS. No inhale/assume in the diff or in 15 probe Viper files;
  holder aliasing the site's node: permission / invalid-free (p/b1.c L24, L38; p/t1.c L139); two holders over one
  list: permission at loop entry; user's predicate beside a site: permission / invalid-free; the site's pointer used
  in the loop refused (11/11); other `requires` atoms refused (load, non-list owning leaf, permission atom, static
  local, guarded, vlibc, by-value holder). Code: vir.cpp:2604, :2675; encode.cpp:27410, :27442; check.cpp:8012.
- 2 (every fold meets a leak row, back edge and end, nested): HOLDS. lower.cpp:27392, :27403, :21901; vir.cpp:2700,
  :2739. Outer loop with no instance dropping a list: leak; three deep: leak; continue skipping a free: leak; inner
  break with a node open: leak; two list predicates (C++): leak; returns out of one and two nested loops: leak of the
  outer/intermediate frame's block; forward goto past free(s): leak.
- 3 (the plugin's reads framed): HOLDS. back_edge_not_held: termination L34 + permission L39, exit 1;
  entry_not_held one permission; report.cpp:185-190 makes any other termination.failed reason a tool failure.
- 4 (two spellings one meaning): HOLDS. implied and written measures give identical Viper (diff empty); errors at the
  keyword / the clause; S58 (m) twins one "Loop might not terminate" each. Near-miss spellings refused (12 errors),
  except SF1.
- 5 (folds on demand at entry/back edge): HOLDS. one and two deep per the tests; feasibility: check(0 == 1) fails at
  8 places; a marker at the end of every loop body and function of the 25 positive Part C tests: 78/78 fail, nothing
  else: no positive is vacuous.
- 6 (break/continue/return; switch; D4 closed): HOLDS. D4's return rows demand the resource; the site's row fails first.
- 7 (behaviour-neutral): HOLDS on disk: b3/vpr vs c/vpr differ only in MANIFEST/.regen.lock; rejections identical
  (5116); selftest 4264/962/0, all 4252 b3 pairs identical.
- 8 (Audit BL N5): HOLDS: an allocating ordinary loop in a list program verifies, back edge carries the list row;
  without the free: leak at L69. `invariant_holds_instance` claim: HOLDS (one caller, encode.cpp:11404; :11528).

**SF1.** `v == NULL || cerastes_owns_vlibc_block(v)` over a list node is read as the platform list instance (C mode):
`list_site_pointer` (encode.cpp:8357, test :8367) checks `OwnsBlock` only, not `vlibc_block`; Part C's
`convert_list_loop_sites` (:8474, called :27306) extends it to invariants (p/s2.c verifies with `PL_node__0` invariant
and measure). The contract half predates Part C (p/s4.c verifies on b3/bin; a plain `cerastes_owns_vlibc_block(s)`
over a list holder is accepted with its list closure, against the reader's own message, p/on2.c). Fails closed in
cerastes's model (a real vlibc token cannot satisfy the predicate); a spelling the record does not admit (item 5
"exactly this spelling"; invariant 3). Fix: `!at->vlibc_block` in `list_site_pointer`, a rejected pin each for an
invariant and a contract.
**SF2.** Audit BL N5 has no C test pair (an ordinary allocating loop in a list program: p/b3.c `alloc_loop_ok`,
`alloc_loop_leak` ready); also missing: a leak through `continue` in a list loop (p/t1.c T3, T4) and a `return` out of
two nested loops (p/ret2.c).
**N1.** `is_predicate_loop` (vir.cpp:2739) does not read the loop's condition; item 8 holds there only through 0069 item
4's stand-alone rule (reader; check.cpp:2049; p/cc1.c three loops refused): a comment or a backstop.
**N2.** Record item 8 "no fold on demand runs in an ordinary loop": a `return` inside an ordinary loop emits one (sound:
the path exits); the wording should carry the exception.
**N3.** Message grammar at a loop's fold rows: "...folding one node back needs this function to own the whole
allocation `n` points to, without owning it" (lower.cpp:31644 `who_needs`; benh.c:39).
**N4.** A back-edge leak in a loop with a `continue` is reported at the loop keyword (pre-existing, p/k1.c on b3).
**N5.** `--strict-init`/`--strict-owner` reject the consumer with diagnostics, not a tool failure. Nothing to do.
Not determined: the lint (CL); viper_mutate kills (lane held); C++ beyond p/w1.cpp; regen/rejections compared on disk.
