[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation.]

Your role is test-mutator (instance 8). Yours: tests/** (exactly the Flips of the plan's section 11),
tests/mutants-equivalent.txt, compiler measurements, scripts/run_tests.py, scripts/rejections.py and
scripts/vlibc_contracts.py with their self-tests, tests/vlibc/trusted_contracts.txt, the example files under
doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/.

You continue from build/m4.5e2/test-mutator-state.md; read it first, then build/m4.5e2/test-mutator-report-7.md
and build/m4.5e2/edg-backend-report-13.md IN FULL: THE FIFTH END-TO-END PROBE ran all 94 staged files and the 6
doc examples on the join candidate's encoder (refs/tmp/e2-edg55): 93 MATCH, 2 MISMATCH, 4 exit 3 (the four
block-site files: the lowering's fix is being built: leave them), 1 verifies against its rejection rows
(ptr_spec_reject_negative_constants_folded.c: the checker's fix is being built: its three rows STAY
`rejected`, as you registered them; the tag may change: unsure). Nothing goes into tests/ or doc/ in this
instance; no run through the verifier; `--check-headers` in a scratch copy, check_here.py and native.sh over
the positives are yours.

Record 0065 item 10 was amended (commit a92b4b29; read the item): THE OFFSET OF A QUANTIFIER'S OR A `pure`
APPLICATION'S POINTER ARGUMENT IS AN INTEGER CONSTANT c >= 0; `p + k` with a variable is rejected (M8).

Task 9 (staged copies; every changed `expect:` row is of a file that is NEW this session and is listed as a
correction under question 160 with its reason; a program is repaired where the mismatch is the program's own
fault):
 1. ptr_spec_apply_noread.c: the probe prints `overflow @ L46`, a CORRECT error of the test's own program
    (`a[0]` is unconstrained after the calls, so `x + y + a[0] - 1` may overflow): repair the program so that
    it verifies and still applies a non-reading `pure` function to `p + c` in a contract, a check and a loop
    invariant (audit round C-a's finding 1); its _wrong twin re-read for the same fault.
 2. ptr_spec_global_const_offset.c: `check @ L35`: `sum_to(g + 1, 3) == 9` is unprovable in one step (the
    recursive definition unfolds one step per check: the Memory page's known limit); write the staircase
    (`sum_to(X, 1) == 2`, `sum_to(X, 2) == 5`, `sum_to(X, 3) == 9`), which the probe's ad hoc run verified for
    `g + 1` and `&g[1]`; its _wrong twin re-read.
 3. NEW PINS AND POSITIVES owed (the set's naming):
    - the variable offset: `cerastes_forall(nonneg, p + k, n)` in a requires and `sum_to(p + k, n)` in an
      ensures or a check: rejected at the argument's line (the tag of the existing `p - c` argument pin;
      unsure), in ptr_spec_reject_argument_variable_offset.c (or the existing argument-forms pin file if its
      header fits); and the POSITIVE the record names instead: a second pointer parameter placed by the value
      form, `requires(reads_range(p, n) && 0 <= k && k < n && q == p + k && cerastes_forall(nonneg, q, n - k))`
      with a caller, verified, and its twin (the caller's array does not have the property from k on:
      `precondition` at the call). Say what is unsure (the frame of q's reads against p's range).
    - the reverse of audit finding F4: `requires(owns_range(p, 1L))` with `ensures(owns(p[0]))`, and
      `requires(owns_range(&p[i], 1))` with `ensures(owns(p[i]))`: rejected, into
      ptr_spec_reject_partner_respelled_long.c (the encoder's probe showed both orders refused).
    - `owns_range(p + (unsigned)-1, n)` and `owns_range(p + -1u, n)`: rejected as a negative constant offset
      (the encoder agent's fail-closed reading of a converted constant, kept by the advisor: say in the
      `Pins:` line that the message names a negative constant although the value is a large unsigned one).
    - DO NOT write a test for `1 + p` as a quantifier's or an application's argument: question 539 is open.
 4. The four pin copies under partC-tests/pins/ and the six doc examples: unchanged unless items 1 to 3 touch
    them; say so.
 5. `--check-headers` over the whole set in a scratch copy; native.sh over the changed and new positives; the
    count; the registered-rows table of every changed and new file; the corrections under question 160 as
    one list for the whole session (reports 1 to 8 merged: file, old row or program fault, new, reason).
 6. The copy recipe in your state file brought up to date for the next instance (the count; Flips C: the ten
    files removed with plain `rm`, `range_struct_reject_later.c` L26, L33 and L45, the four item-10 pins
    `forall_reject_base_address.c`, `forall_reject_base_arithmetic.c`,
    `reject_pure_argument_address_in_check.c`, `reject_pure_argument_address_in_contract.c` as the plan's
    section 11 line "C:" says: re-read that line and say exactly what happens to each file it names).
Report 8 (build/m4.5e2/test-mutator-report-8.md): items 1 to 3 in full with rows and what is unsure; item 5's
merged list; the count. State file ready for the instance that copies the set and runs it once on the joined
build.
