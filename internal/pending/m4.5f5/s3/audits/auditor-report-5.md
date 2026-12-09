# Re-read C (M4.5f5 session 3): the fixes after Audit C (SNAP 267a617f against c252b5c7; binaries c4 / c3 / base)
(saved by the orchestrator from the auditor's hand-back, in substance; probes in
/tmp/claude-1000/s/204128943183/scratchpad/rr-c/)

## Verdict
No blocking issue: c4 refuses at the member in every declaration order generated, nothing c3 refused is accepted by
c4, and every base test's Viper is unchanged. One should-fix (a self-test case), five notes.
Process fault (the auditor's): for about 4 minutes (~15:03-15:07 UTC) up to 8 real Silicon runs at once (peak 9 java,
load ~30): it had copied Audit C's "front end only" trick (CERASTES_JAVA=/bin/false), which the driver ignores; it
stopped both batches and killed one orphaned JVM it proved its own; later runs used the regeneration hook (no Silicon).

## Answers
1. Termination and complete types: yes (edg_multi_node, edg_holds_node over the field lists with seen sets; an
   incomplete pointee refused earlier; a 300-holder chain into an 8-cycle 0.09 s; 40 mutually owning structures 0.08 s;
   6960 generated runs, no hang or crash).
2. At the member in every order: 1740 programs in 5 shapes (orders, first use, back pointer, site or none), both modes:
   c4 3480 refused at the member, 0 at the backstop, 0 accepted; c3 2292 / 594 (with a site) / 594 accepted (no site).
   The three new tests one rejection each at L23, L19, L27; base vs c4 trees identical (9638), 128 new; samples
   re-emitted match; own_list_marked_holder_uncovered.c verifies with c4 (real Silicon), Viper identical to base.
3. The restriction only adds refusals (the one executable change: the added disjunct at encode.cpp:36248-36251; the
   other hunks comments); no c3-refuse / c4-accept pair; edge shapes same as c3.
4. The self-test cases pass; site 2 unreachable but not by the argument written (issue 1). c4 self-test 4314 + 1028,
   c3 4314 + 1025, lowering identical.

## Issues
1. Should fix (self-test, small): selftest_cases59.inc:751-762, partc_by_value_cycle_through_an_array_stops_at_the_
   array_rule: the comment says the element needs "no array member at any depth" (for a member array, check.cpp calls
   local_array_type(m.type, true), which lets the element hold arrays of scalars); the case's cycle is by-value only
   (X { U arr[2]; }, U { X x; }), which without the array rule would reach the contains-by-value branch, never site 2;
   site 2's own shape needs an owning member on the way back (X { U arr[2]; }, U { owning X* p; }). Why site 2 is dead:
   an accepted array means struct_has_marked(element) is false, so no owning member in the element's by-value nest, so
   owning_reaches(inner, st) == contains_by_value(inner, st), which the preceding branch takes. Fix the comment, add the
   owning-member shape as the stand-in.
2. Note (fail closed; not on main): a marked owning member over a mutual-cycle node, declared before the cycle and
   covered by no site, verified with c3 and is refused by c4 (edge/e20_mutual_uncovered.c, L5); the 594 no-site
   variants are that class; self-loop lists keep the order-dependent listed limit (e3 accepted by c3 and c4). The
   uncovered mutual case has no test of its own (e20 a candidate).
3. Note (comment): selftest_cases59.inc:730-732: beside site 3 fires site 1 only for a structure member; for an array
   member the array rule or the contains rule.
4. Note (cost): edg_holds_node recurses per structure on a holder chain; edg_multi_node not memoized.
5. Note (text, as Audit C note 4): the member refusal says "holds a list or a tree" for a mutual-cycle node.
6. Note: Audit C's fe.sh "Silicon replaced by /bin/false" is false (the driver ignores CERASTES_JAVA): its accepted
   probes ran real Silicon under timeout 30.

## Not run
rejections.py --base (read c4/rejections.log), the full regeneration, run_tests.py, mutate.py, viper_mutate.py,
lint_viper.py, check.sh, format.sh; shapes beyond the five; c4 built from exactly SNAP checked by counts and symbols.
Left behind: /tmp/cerastes-silicon-oph0uT (136 KB), the scratchpad rr-c/.
