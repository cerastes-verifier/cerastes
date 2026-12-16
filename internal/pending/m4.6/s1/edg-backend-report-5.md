# edg-backend report 5: P93 (e) extension, `forall` in a `pure` function's ensures (probe for the owner question)

Outcome [R, all from `build/cerastes verify` on the live R build, sha256 200a014c...; files in `build/m4.6/s1/p93/q2/`]:
- (a) direction 1 alone, `!r || cerastes_forall(...)`: **accepted** in C23 and C++20, and **verifies** (one Silicon run each, 4.9 s C23, 4.7 s C++20 wall; control without the quantifier, `ensures true`: 4.4 s, 4.2 s). It is not vacuous: a mutant body `return i == n || a[i] == b[i];` fails with "postcondition: `bytes_equal` may return a value that its postcondition does not allow" (exit 1, at the return, line 14, note at the ensures, line 11).
- (b) direction 2 alone, `r || !cerastes_forall(...)`: **refused**, C23 and C++20.
- (c) `r == cerastes_forall(...)`: **refused**, C23 and C++20.
- The refusals name M4.8, as record 0061 item 1 says. The range [i, n) needs no refused form: the guard sits inside the quantified function, so no shifted base `a + i` is used (below).

## Files and form
Same text for `.c` (C23) and `.cpp` (C++20): the tests spell the quantifier `cerastes_forall` in both. Types: `char` and `size_t` as the shim draft (not `int`); nothing unrelated tripped. Each file:

    CERASTES_PURE bool byte_same(size_t k, const char *a, const char *b, size_t i, size_t n)
    { return !(i <= k && k < n) || a[k] == b[k]; }          // the range [i, n) is the guard of the quantified function

    CERASTES_PURE bool bytes_equal(const char *a, const char *b, size_t i, size_t n)
        CERASTES_REQUIRES(i <= n && cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
        CERASTES_ENSURES(r, <FORM>)
        CERASTES_DECREASES(n - i)
    { return i == n || (a[i] == b[i] && bytes_equal(a, b, i + 1, n)); }

`byte_same` here is the draft shim's `__vlibc_byte_same` with the lower bound `i` added as a parameter (the draft's version is [0, n)). The quantified function is applied to `a`, `b` themselves (bases not shifted); the two read ranges in the requires are `[0, n)` as the draft's.

## Results per form (no-Silicon runs through `--cerastes_verify_selftest=silicon_timeout`: accepted = reaches the Silicon stage, "exit 3, Silicon did not finish within 0 seconds"; refused = exit 2)

| File | FORM | C23 | C++20 | Silicon |
|---|---|---|---|---|
| `q0.c/.cpp` (control) | `true` | accepted | accepted | verified, 4.4 s / 4.2 s |
| `qa.c/.cpp` (a) | `!r || cerastes_forall(byte_same, a, b, i, n)` | accepted | accepted | **verified**, 4.9 s / 4.7 s (`verified (1 function; one translation unit ...)`) |
| `qb.c/.cpp` (b) | `r || !cerastes_forall(byte_same, a, b, i, n)` | exit 2, line 11 | exit 2, line 11 | n/a |
| `qb2.c/.cpp` (b, other spelling) | `!cerastes_forall(byte_same, a, b, i, n) || r` | exit 2, line 11 | exit 2, line 11 | n/a |
| `qc.c/.cpp` (c) | `r == cerastes_forall(byte_same, a, b, i, n)` | exit 2, line 11 | exit 2, line 11 | n/a |

Refusals (all `error #cerastes-unsupported_annotation`, at the ENSURES line 11, caret under `cerastes_forall`; C23 and C++20 identical; paths shortened):
- (b) and (c), exact message: "a quantifier in a position other than a conjunct, an operand of `||` or an arm of `?:` (under `!`, as an operand of `==` or of arithmetic, in a condition or in the guard of an atom: M4.8, question 249) (decision 0061 item 3) is not supported by "cerastes verify" (decision 0037)". It names M4.8 and question 249. Source: `src/backend/encode.cpp` around `:21099` (the `forall_ok_` test).
- (b2): "a quantifier on the left of `||` (write the plain condition first, `g || forall(...)`: M4.8, question 249: positive positions only) (decision 0061 item 3) ..." (names M4.8, question 249; the `forall_left_of_or_` rule near `:21094`).

## What this means for the owner question [I, from the rules in encode.cpp 21075-21100 and the runs]
- Today a quantifier is accepted in an ensures only as a top-level `&&` conjunct, an operand of `||` that is not its left operand, or an arm of `?:` (the message's list plus the left-of-`||` rule): positive positions only. Direction 1 (`!r || forall`) is exactly that shape, so accepted and verified.
- Direction 2 is `forall ==> r`, a quantifier in a negative position (`!forall || r`, `r || !forall`, the left of `||`, or an `==` operand): all three spellings are refused. I found no accepted spelling of direction 2 with `cerastes_forall`; a `?:` arm form (`r ? true : <something with forall>`) would put the quantifier in an arm of `?:`, which the message lists as accepted, but "every byte is the same ==> r" needs the quantifier's negation (an existential), so it would need an `exists`, which this row does not have; I did not probe a `?:` spelling. If direction 2 is wanted, it is M4.8's (question 249).
- No shifted base was needed: the guard-in-the-function form of the range [i, n) is accepted; I did not probe `cerastes_forall(f, a + i, ...)`.

## State
Only a single Silicon/verify run at a time (4 Silicon runs + 1 mutant run, sequential). No process of mine running. No `src/` change; scratch `build/m4.6/s1/p93/q2/` (q0, qa, qb, qb2, qc, qa_mut; `.c` and `.cpp`). Not committed. Part A is not started; waiting.
