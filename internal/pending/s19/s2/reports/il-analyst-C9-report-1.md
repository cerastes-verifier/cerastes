# il-analyst-C9, report 1 (S19 session 2): the repairs after Audit C, in S/c-wt

S = build/s19/s2, C = S/c-wt. Line numbers are C's (frozen/c3).

**Outcome: B1, B2, S1 and S2 are built. All 45 new tests pass, no wrong program verified, the changed units keep their verdicts. Frozen `S/frozen/c3`; `refs/tmp/s19-s2-c3` = 336aedec48; both named in `S/audit-c/BUILD`. Nothing is committed.**

## Built
- **B1** (`C/src/vir/lower.cpp`): `rows_read_bound_values` (25107) has no `bound_args` branch; a clause row that reads a local bound for the call joins all the arguments' sets (`Deps cdep`, 25751); the accesses are built over `written`, the values without those locals (25584).
  - The eight right programs of B1's table verify; E6's own forms (p10/u1_S, u1_W, u3_S, p2/m3; exit 3 on a2) verify too; p2/m5 is `precondition`, the six p12 programs `unsequenced`.
  - N3 (p6/q1) is taken: the same join covers the quantifier's base; it verifies (audit: exit 3 on c2). No tree file changes from it.
  - `order.py`: whole regeneration (19,975 files) 0; self-test files only a hit inside a comment; audit and E6 programs one hit, p10/u8_R, whose Viper is byte for byte a2's (a2's own early read; verifies on both).
  - A second path the report did not have: `gs(&v[c?1:0], h1()) + gs(&u[c?1:0], (h2(), 1))` read its local early on c2 and ends in exit 3 on a2; verifies now.
- **B2**: `points_to_struct` (25446): no `WF` at a pass or return of a structure pointer; `loop_stepped_value` does not count such a leaf of a literal; per leaf in `aggregate()` (21995) under a new flag `agg_wf_stepped_`, so a struct store's `agg_wf_` is unchanged. p8 s1 to s4 give `permission`; k1_n and k2_n both errors, as on a2. Regeneration: **10 files** (was 86).
- **S1**: `reads_state` (25147), `assigns_read` (25186), used in `unbind_gapped_values`: a value of variables, operators and domain functions alone is written out only where a variable it reads is assigned. p/a1, a2, a4, a5, p8/a1_cxx verify, their wrong twins fail.
  - **Limit, unchanged from a2:** a value that reads memory with a sibling call between (`one() + gi(&v[g ? 1 : 0])`, also `*p`, `f->flag`) still ends in exit 3 ("'not' cannot be used in patterns"). Programs `S/c9/s1/mem_*.c`; no expected line can pin an exit 3.
- **S2** (`C/src/backend/encode.cpp`): `fn_routine_signature` reads with `reading_fn_type_`, under which `signature_vtype` does not apply the 256 limit; `indirect_call` refuses a call through a pointer that passes or returns such a structure (`unsupported_type` at the call: "a call through a function pointer passes or returns it by value; ..."). Member never called, parameter or typedef never called: verified. Called through a member, a local or a parameter, and returned: refused at the call. A real function's signature: refused as before.

## For the orchestrator
1. **Two edits outside the letter of S19's column**, in functions no row of the table lists: `aggregate()` (one condition, one flag) and, in encode.cpp, `fn_routine_signature`, `indirect_call`, one member.
2. **Record 0086 item 10 (a) needs its text changed**: a function type that is only read is not limited; a call through it is refused at the call. Item 10 (c): 10 files, and no `WF` for a structure pointer; "Existing Viper that changes" likewise.
3. **A crash is back as on a2**: `S/audit-c/e2/3000_callback_contract.c` (a contract typedef over a 3,000-cell structure) ends in signal 11 on a2 and on c3; c2 refused it. Fail-closed. 257 cells: accepted.
4. A2 accepts at emission the programs that call through a pointer with 257 cells; c3 refuses them (the brief's rule). Whether a2 *verified* them was not run; the 256-cell twin gives no verdict in 300 s.

## Tests
`S/tests-c/c9/` (45, expected lines in the headers): 91 + 2 harness cases pass, both modes where listed, native runs clang 22 and GCC 22 (lane runs il9-rt3, il9-rt5). Unused declarations of the audit's programs were removed and unused parameters named, for the warning-free rule (`S/c9/strip.py`, `S/c9/mktests.py`). Self-test: 4 new cases at the end of `define_lend_cases` (`selftest_cases119.inc`): `lend_bound_conditional_order`, `_sibling`, `_sibling_asks`, `lend_loop_pointer_structure`.

## Ran
- Self-test here: 6255 lowering, 2012 rejection cases, 0 problems; its 16 lend cases through Silicon on the lane: 16 passed (il9-cases2). The first Silicon run of my new cases failed on an overflow row of my own `+` (now `==`).
- Lane binary il9c1 (cerastes byte-identical to frozen/c3's). 219 audit, C6, C8 and new programs (il9-new2): 73 `_wrong` programs, none verified. Compared with a2 (il9-a2): every non-verified "right" program there gives the same error on a2; no program that verified on a2 is refused but those of point 4. Not measured: the 256-cell called member (time limit).
- Regeneration with frozen/c3 (19,975, 0 missing; `S/c9/vpr`, list `S/c9/cmp.txt`): 10 files differ from S1's base, all E5's kind, `S/c2/inv_e5.py` gives back 10 of 10. The files: const_obj_local_loop_reads_keep, ptr_spec_invariant_unbounded_wrong, str_call_walking_wrong_post, ptr_spec_invariant_walk, str_call_walking_pointer (each c23 and c++20). Through Silicon (il9-units): 10 of 10 give their expected verdict and line.
- `format.sh --check`: clean.
- Two of C6's tests are flawed, not the tool: `tests-c/e6/p_method_*.cpp` use an incomplete type; `v_fnptr_right.c` stores a function with a contract in a plain function-pointer type (`function-type`, on a2 exit 3).

## Not run
The rest of the tree through Silicon (its Viper is the base's), mutants, the lint and its suites (3L: no new shape in any tree file; a new test with S1's or B1's form has call rows over a local beside accesses over the expression), C++20 for the audit programs other than m1 and a1.

Patches against c2: `S/il-analyst-C9-{lower,encode,selftest}.patch`. State: `S/il-analyst-C9-state.md`. Counsel calls: none.
