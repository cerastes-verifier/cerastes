# edg-backend-d report 1 (question 1549's rule)

**Outcome: built** (encode.cpp `reject_unrestated_const_leaves`, check.cpp `const_restated_rule`, +5 rejections in selftest_cases114.inc, encoding.md). Full build rc=0 no warnings, format.sh --check clean, self-test 6017+1939, 0 problems; build/cerastes e51f9b150a836e56; FIX-READY line. [R]
**Accepted (positive):** per whole-object `owns` of the `requires` over a const-leaf struct, `ensures` holds `owns` of the same term and `L == cerastes_old(L)` per const leaf (conjunct), conditions a subset of the atom's and reading no memory. Else refused at the atom. [R]
**Probes** (hook, C and C++, `edg-backend-d/p/`, `probe.txt`): use.c refused; deposit, contract type, owning, nested, two atoms, guarded, globals, member atoms accepted; silent, stronger guard, not given back, one of two, const array refused. [R]
**Tests:** no `const_mem_*` draft expecting verified/verify is refused by it; 11 `negative/const_mem_reject_{contract,silent}_*` refused at their expect lines (4 read rule, 7 new). Doc examples: none refused. Base: grep of base-wt finds const members only in the three approved-flip refusal tests. Silicon run: only the 6 self-test pair cases whose contract type needed restatements (all as headed); the draft tests NOT run through Silicon. [R]
**For you (all fail closed, built as your text says; widen only on your word):**
1. A `noreturn` function without a body is refused too (no `ensures` to say it in), though nothing follows the call: accepting it would be sound [I].
2. A `const` array leaf is never accepted, not even restated at every constant index (the existing read rule allows those reads; this rule does not count them).
3. A loaded place (`owns(*p->q)`) cannot be restated: refused.
4. An uncalled bodiless function whose atom is a global struct is not refused: its contract is not built [R: p/global_silent.c], so nothing assumes it.
**Note:** il-analyst-l-c edited lower.cpp and selftest_cases114.inc (+4 lowering cases) while I held 114; both sets of edits are present, the build holds its lower.cpp as of 19:37Z. Counsel calls: none. No process left.
