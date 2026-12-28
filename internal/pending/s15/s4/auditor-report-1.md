# Audit S (Opus), S15 session 4: Part S, a string atom on a result (record 0078 item 12)
Snapshot c6a = 2f366baf0a (base 1e0bce93cc), frozen binaries c6a and base; 05:30Z to 05:55Z, 2026-12-28. Marks: [R] run or read by me, [I] inferred.

## Verdict
**No wrong program verifies. No blocking issue.** 1 should-fix (a wrong diagnostic), 4 notes. The record's claim holds in every attack that reached a verdict: a wrong root or a stale length only made programs fail.

## Issues
1. **Should fix: a clause refused for another reason also tells the user to write the form he wrote.** `src/backend/encode.cpp:31838` (c6a) reports an atom that is in no chain even when `earlier_rejection` is true; the clause was dropped, so the atom is never placed. The partner test at 31869 already asks `!earlier_rejection`. The lengths at 31882 have the same gap [I].
   Seen [R] on `... && cerastes_string(r) && r[cerastes_strlen(r)] == 0`, on `r + cerastes_strlen(r) == s + cerastes_strlen(s)`, on `r <= s + cerastes_strlen(s) + 1` and on `cerastes_owns_range(d, cerastes_strlen(r))` (`audit-s/r/r13, r25, r26`, `audit-s/y/y04`): the true refusal and beside it "`cerastes_string` of a result: write `r == NULL || (...)`". Fail closed.
2. Note: `encode.cpp:31949` still says "a result ... a string atom stands on a parameter only" (for `cerastes_string(r + 1)`), and 31940 says "stands on a pointer parameter as written" (for `cerastes_string((const char *)r)`). Both are out of date after item 12. [R]
3. Note: the commonest mistake with `strchr`, no null test, is reported over a literal root as `permission`, "searches `p` for the terminator ... a callee may have kept them" (`q/q01`). The text never says that `p` may be null. Item 12 accepts the failing rows; only the words mislead. [R] (An array root takes the same row [I].)
4. Note: a wrong `CERASTES_CHECK(n == cerastes_strlen(x))` in a caller with two string parameters ends in a timeout (130 s, exit 3). The same program without any result atom does so too (`w/z1.c`, `w/z2.c`), so it is not Part S's. [R]
5. Note: Part S's own self-test cases and tests are not in c6a, so invariant 2 is met only when Commit 6 carries them. The must-fail drafts exist (`test-mutator-b/s/negative`). In `s-run2.log` (156 results, the last complete run) two fail: `str_result_heap_wrong.c` in both modes, on an extra `leak` at L55 behind the expected `permission` at L51. I ran that file once on c6a, in C23 (`w/k1`): only the `permission` error came, no `leak`, so the extra error is not stable from run to run or came with the s1 build.
   The program is refused either way; the test's expectation is what is open. `s-run3.log` is empty. [R]

## Attacked and held (programs under audit-s/, all through memrun)
**37 wrong programs in C23 and 36 of them again in C++20: each fails with exit 1** [R]:
- *Callee* (`p/c1..c8`, `q/q04, q10, q12..q15`, `u/u10`, `w/w8`): wrong rest length; a result in another parameter's block, in a literal, one past the terminator, null without the guard; an owned string cut short; recursion; the contract on a first declaration whose definition swaps the names. `cerastes_strlen(r)` in `-`, `(int)`, `/`, `<<`, unary `-` gets its overflow, conversion, division and shift rows.
- *Caller* (`q/q01, q02, q06..q09, q16..q19`, `u/u07, u08, u11`, `w/w1..w3, w5, w6`, `w/v1, v4`): no null test; the other string's length; the terminator overwritten; the buffer freed, or lent for writing in between; a zero stored after the call; an embedded zero; a holder of `K`; a shadowed local; `q = p; q++` in a loop; a store through `char *p` into a `const` local, `K` and a literal; a tail of a `cerastes_string` lent for writing; a call through a function pointer.
- *Function-pointer conversion*: `id` with the atom converts to a type without it, its ghost is the right one, and a false `ensures` of the type is reported (`q11`).
**Positive identification** [R]: about 90 forms through the hook in both modes. Refused (`string`): the atom under another disjunct, `!`, `?:`, a nested guard, `== 1`; the ordering in the outer chain, in another `ensures`, under `||`, swapped, over two parameters, `s + (strlen(s) + 1)`; the length outside the chain, as a truth value, an argument, a count; the local assigned, stepped, address taken, written under a condition or in a comma; `tail(..) + 1`, `tail(tail(..))`, `?:`, comma, a call through a pointer, a member, an array element.
Accepted and right: parentheses, a macro, `auto`, `const` pointer, braces, `static_cast`, `const_cast`, a compound literal's value. **No form gave an internal error**, so I found no place where the encoder is wider than `result_string_rules`; by reading, the encoder is the narrower one.
**The orchestrator's points** [R, read]:
- `clause_bool`: the new test is true only for a clause that holds a `StrResult`; no other clause changes.
- Placeholders: one that survived would keep the first parameter of the type; `check.cpp:13424` compares every node's parameter with its chain's and refuses a node it did not judge. Fail closed; none seen.
- `note_local_write`'s value: read only for `step` (needs `statement`) and for the refusal's text.
- `b = buf; p = find(b, c); b = other; strlen(p)`: refused, and `b++` too (`p/d5`).
- The atom on the definition only, and a call written before the contract: right (`y10, y11` verify). Two different contracts: a front-end error (`y12`).
**The caller's rows** (`lower.cpp` `str_block`): the ghost is a temporary; the callee's rows are exhaled with it over the block of the bound pointer; the root supplies only the end. This is why a wrong root cannot verify.

## What did not change [R, my own comparison, not the reports']
- Viper: c6a/vpr against base/vpr, 37,428 files each, same names, none differ but `.regen.lock` and the MANIFEST (its run id). Self-test output: 11,876 files, none differ.
- Refusals: `rejections.txt` (test, mode, tag, line), 10,270 lines, identical. Texts: I compared 788 rejected `str_`, `const_`, `ro_`, `char_`, `lit`, `fnptr`, `static_` tests, one mode each: 747 the same, 41 with only the reworded texts, no tag or line changed. The way out that the "without an initializer" text gives works (`z/z1, z3`).
- The diff holds no `inhale`, `assume`, axiom, trusted row or changed condition of an existing row; `case StrLen` moved into `ghost_length` unchanged.
- Lint (c6a's) on 5 of my programs: clean.

## Run-time contracts [R, g++ 16]
The 10 positive drafts with a body, level 1: exit 0. At level 2 all 10 are refused as written ("must be const", a known limit); with `const` parameters the 7 I converted run and exit 0. A violating program stops at its `ensures` (`rc/neg.c`).

## Not reached, no verdict
- Timeouts at 130 s (exit 3): `u/u09` (two ties to equal literals; its parts `w/v1`, `w/v2` give the right verdicts alone), `x/x13` (three ties in one function; a correct program). `p/d1`, `p/d2`: stopped by me after about 2.5 minutes, split into `q02..q05` and `w/z1`.
- C++ templates, member functions, lambdas, reference locals, a declaration in an `if`: refused by the front of the verifier, so the tie is not reachable there.
- A keeping callee: `u/u08` fails at the `lifetime` row of the array; the tie itself drew no error there, and the caller still holds a share. Record 0081's least share was not attacked further.
- Not run: `run_tests.py`, the self-tests of Part S, the texts of the other rejected tests, `viper_mutate.py`, any page.
Processes: none of mine left. Nothing written outside audit-s/ (compiler and shell temporaries aside).
