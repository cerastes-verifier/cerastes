[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": by the owner's word this session's runs are on this workstation.]

Your role is test-mutator (instance 6). Yours: tests/** (exactly the Flips of the plan's section 11),
tests/mutants-equivalent.txt, compiler measurements, scripts/run_tests.py, scripts/rejections.py and
scripts/vlibc_contracts.py with their self-tests, tests/vlibc/trusted_contracts.txt, the example files under
doc/modules/ROOT/examples/. Never yours: src/, scripts/lint_*, scripts/testdata/.

You continue from build/m4.5e2/test-mutator-state.md; read it first (section "Task 6 (instance 5)"), then
build/m4.5e2/test-mutator-report-5.md. Nothing goes into tests/ or doc/ in this instance: the copy, Flips C
and the one run of the set are a later instance's, on the joined build. No run through the verifier in this
instance (edg-backend probes your files next); `--check-headers` in a scratch copy, check_here.py and
native.sh over the positives are yours.

Since your predecessor: the lowering has built LOOPS in a function whose requires holds a range atom at an
offset, and the MARKERS (CERASTES_MUST_INIT, CERASTES_REF_TO_UNINIT) on a parameter whose range atom is at an
offset (record 0065 item 8: "the loop's range place (bounds at their entry values) and markers follow the
bounds"; record 0060 items 11 and 12). Invariant 2: each is an encoding rule and needs a must-verify test and
a must-fail twin from C; the staged set has none.

Task 7 (staged copies under build/m4.5e2/partC-tests/memory/ and .../memory/negative/, in the set's naming
`ptr_spec_range_offset_*`; every `expect:` row pre-registered from the record before any run, with what is
unsure said in the header):
 1. ptr_spec_range_offset_loop.c (verified, native-ok): a FILL loop over `cerastes_owns_range(p + k, n)` writing
    `p[k + i]`, with the invariant that states the bounds of `i` and a `cerastes_forall` over what is written
    ONLY if a quantifier over a range at an offset needs no base offset as its ARGUMENT (the quantifier's
    `p + k` argument is not built yet: prefer an invariant without a quantifier, e.g. a counter and a read
    `p[k]` of the first element kept); a SEARCH loop over `cerastes_reads_range(p + 1, n)` whose invariant
    reads `p[i]` inside the range; a caller with a local array for each.
 2. Its twins, ONE error each unless the record says otherwise, each in a file of its own or one file with one
    row per function: the loop writes `p[k - 1]`, below the range (`permission`; state `1 <= k` so that no
    bound row joins it: record item 8's note on a read just outside an offset range); a loop invariant reads
    below the place (`permission`: "this loop invariant reads `…`, which this loop does not hold"); the loop
    runs one element past the range (`i <= n`: two rows at the access as for the zero form, out-of-bounds and
    permission: record 0060).
 3. ptr_spec_range_offset_markers.c (verified, native-ok): a `CERASTES_MUST_INIT` filler over
    `cerastes_owns_range(p + 1, n)` that gives every element a value WITHOUT a loop (two or three stores, a
    constant n in the requires: a loop filler needs a quantified invariant over an offset base, C4's) and a
    caller that passes an array declared without an initializer and then reads the filled elements; a
    `CERASTES_REF_TO_UNINIT` function over a range at an offset that writes one element, and its caller.
 4. Its twins: the filler leaves one element unwritten (`postcondition`: "returns without initializing …");
    the caller reads the element BELOW the offset range after the call, which the filler never promised
    (`uninitialized`); the `ref_to_uninit` function reads an element before writing it (`uninitialized`).
 5. `--check-headers` over the whole set in a scratch copy; native.sh over the new positives; the count of the
    set; the registered-rows table of the new files.
Report 6 (build/m4.5e2/test-mutator-report-6.md): the new files in full with their rows and what is unsure;
the count against the cap of 44 (the new files are on top for invariant 2: say so). State file ready for the
next instance. A short instance: hand back when done.
