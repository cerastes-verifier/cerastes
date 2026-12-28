# edg-backend-d report 2 (Audit M3)

**Outcome: hole closed.** Build rc=0 no warnings, format.sh --check clean, self-test 6017+1941, 0 problems; build/cerastes 5826038dc0e1532f; FIX-READY line. [R]
`ToBool` is out of both peels (encode.cpp `unchanged_read_of`, check.cpp `kept_read`). t1, e1, e3, e4, f5, h7 are refused by 1547's read rule at the clause. [R, hook]
**What still passes between `==` and the read, the same on both sides** (nothing else): `BoolToInt` (0/1, one to one on a `bool`; below it only a `bool` read now); `ReportAt` (moves an error's position, no value); `Convert`, new `whole_conversion`: int to int only; lowered as its operand, so a lossy one has a `conversion` row that the unsaid post value fails (t3, t4, t6, i4 and a contract type: `conversion` under Silicon [R]); out of an ENUMERATION only where the target holds the whole representation (there the value range can fit, so no row, while bits are lost) [R: p/enum_narrow.c refused].
No node for parentheses; a comma, `!`-pair, pointer cast and a cast to `bool` or an integer from a pointer are not peeled, so refused; a pointer conversion that returns its operand is the same address. Address walk: `MemberAddr`, `ElemAddr` with an index reading no memory; anything else refused.
Claim and guard level (`unwrapped`/`bare_claim`: `ToBool`, `BoolToInt`, `ReportAt`): truth contexts, so each peel keeps the truth; unchanged.
(3) the `end()` dereference is an `internal_error`. (4) `const_mem_rej_contract_truth` and `_truth_type`.
Also: the new rule is skipped where an `ensures` clause of the contract was itself refused (h1 printed a second, false "does not give the object back"); the unit is refused all the same.
Rechecked: 12 `negative/const_mem_reject_*` refusals at their lines, no verified/verify draft or doc example newly refused; my 60 probes as before. [R, hook] Not run: draft tests through Silicon.
Counsel calls: none. No process left.
Audit M4 closed (supersedes the `Convert` lines above): between `==` and the read only `ReportAt`, `BoolToInt` and a `Convert` whose target holds every value of the operand's REPRESENTATION and for which no `conversion` row is written (both functions; int to an enumeration with a row goes out too, function-pointer types too).
w1-w3 (and w4-w6) refused; t3, t4, t6, i4 change from `conversion` (at Silicon) to `unsupported_annotation` at the clause: all still fail. A lossy cast is now always refused where it stands. [R, hook]
Plain `a->m == cerastes_old(a->m)` accepted for bool, char kinds, every integer width, wchar_t, enumerations (int, negative, fixed uchar/short/ulong, scoped in C++), pointer, function pointer, in C and C++ (39 of 39, `edg-backend-d/kinds.txt`). [R, hook]
New case `const_mem_rej_contract_cast`; self-test 6017+1942, 0 problems; build rc=0, format clean, build/cerastes 44411befbe6cb62d; FIX-READY line. 17 draft-test refusals at their lines, none newly refused. [R, hook] Silicon on draft tests: not run. No process left.
