# Audit 747 (M4.7 session 4), auditor report 7: calls of functions without a contract

Object: `git diff b0b4fb58 refs/tmp/m4.7-s4-s747` (`src/backend/encode.cpp`, `internal/decisions/0011-verify-driver.md`); binaries `$S/frozen/s747/cerastes` (new) and `$S/frozen/base1/cerastes` (old).
Probes `$S/audit-7/p/` (87 programs), outputs `$S/audit-7/out/`, the session's tests run one by one `$S/audit-7/tests/`; scripts `$S/audit-7/enc.sh` (encode only, old and new, through the regeneration hook), `sil.sh` and `t.sh` (one full run through `memrun`, at most 2 at a time). 05:31Z to 05:43Z. [R] = read in code or output I produced; [I] = inferred.

## Verdict
**No blocking finding. Three should-fix (two missing pins and one stale question text), five notes.** The hole is closed on every road I tried; nothing that was refused before is accepted now except the stated widening (`owning` on the function), which gives the caller exactly the marker's clause. The diff emits no Viper of its own: no inhale, assume or axiom [R: the diff].

## Blocking
None.

## Should fix

**S1. Two roads that reported a wrong `check` as verified before the fix have no pinned test.** [R]
- The conversion road: `void touch(struct pt *p);` (no contract), `void (*fp)(struct pt *) = touch; fp(&a); CERASTES_CHECK(a.x == 1);` (`p/c05_fnptr_local.c`). base1, full run: `verified (1 function; ...)`, exit 0. s747: `call_without_contract` at line 5. The same shape as an argument, an assignment, `&touch` and an arm of `?:` (`p/p21`, `p22`, `p24`, `p26`: old ENCODED, new refused). None of the 19 tests named in the briefing converts a contract-less function; `negative/fnptr_call_no_contract_callback_member.c` pins a call, not a conversion.
- `decreases` alone: `void touch(struct pt *p) CERASTES_DECREASES(0);` then the same caller (`p/c10_decreases_only.c`). base1, full run: `verified`, exit 0. s747: `call_without_contract`. The amended 0011 item 5 names this case ("a `decreases` alone [is] none"); no test in `tests/` has both `call_without_contract` and a `decreases` [R: `grep -rl call_without_contract tests | xargs grep -l -i decreases` is empty].
- Suggested: one must-reject test each (the twin of `call_contract_struct_ptr.c`). The rewritten operator (`a != b` through a contract-less `operator==`, `p/x01`) is a third road that was ENCODED before and is refused now; `call_no_contract_operator.cpp` covers the operator road in general.

**S2. Question 747 in `internal/questions.md` (line 3681) lists "an initialization marker (0042)" among what counts as a contract; the code and the amended 0011 item 5 say it is none.** [R]
- Built: `routine_has_contract` (`encode.cpp:34677-34720` in `s747-wt`) has no marker branch; `void fill(int *p CERASTES_REF_TO_UNINIT);` and `void fill(struct pt *p CERASTES_MUST_INIT);` are refused twice (the marker's own rule and `call_without_contract`: `m_marker_only.c`, `p/c39`). The built rule is the stricter one, so this is fail-closed; but the text the owner was asked on says the opposite of what was built. Correct the question's text (or say there that the marker needs its `owns(*p)` atom, which is the contract).

**S3. The widening is user-visible and I found no page that states it (invariant 8): not determined.** [R for the greps, I for the conclusion]
- `CERASTES_OWNING int *make(void);` was `call_without_contract` and is callable now. `grep -i` over `doc/modules/ROOT/pages/*.adoc` for a line that has both `owning` and "no body / without a body / declared only" finds nothing; `verifying.adoc:1795` only says a call of a function "with no body in the file and no contract" is refused. The rejection's text names `requires` and `ensures` only. What would settle it: the doc-writer's answer on where the page says which marks count as a contract. My greps were narrow, so another wording may cover it.

## Notes

N1. **A contract written after the call counts.** `void touch(struct pt *p);`, the call, then `void touch(struct pt *p) CERASTES_ENSURES(true);` verifies on old and new (`p/c04`, full run on s747: verified). The rejection's text says "on a visible declaration". A contract is a contract wherever it stands, so this is trust, not a hole; unchanged by the diff. [R]

N2. **The refusal's text at a conversion or a comparison says "the call to".** `return fp == touch;` with a contract-less `touch` and no call anywhere is `call_without_contract: the call to "touch" cannot be verified` (`p/p11_compare.c`). Fail-closed; the implementer's report says so for conversions, and it holds for `==` too. [R]

N3. **Two reports for one cause** where a declaration is refused by its own rule and then called: a block-scope declaration (`p/c01`, `x21`), a marker without its atom (`p/c39`, `c40`), an unrecognized attribute (`p/c35i`, `c36b`, `c36c`). Each run still fails. [R]

N4. **Diagnostics changed, verdict unchanged** in three C++ shapes: a literal operator (`p/x02`: "folded constant" before, `call_without_contract` now), a default argument (`p/x07`), `(int *)mk(&a)` with `CERASTES_OWNING void *mk` (`p/p16`: the 0050 item 6 pre-check no longer fires because the marker counts; refused by `unsupported_type` and the conversion rule instead). [R]

N5. **Two of the implementer's probes prove less than the report's table says.** `g_ghost2.c` stops at an EDG syntax error (`#125: expected a "("`) and shows nothing about ghost code; `g_ghost.c` shows only that a lemma without a body cannot be declared (EDG #3617). The ghost road is refused all the same: `CERASTES_GHOST(touch(&a))` and a lemma body that calls a plain function are both `cerastes-ghost` ("not a call of a lemma"), on old and new (`p/q01`, `q02`, `q03`). [R]

## What I reproduced

- **Provenance.** `s747-wt` HEAD = `refs/tmp/m4.7-s4-s747` = `6fbd47bc`; the frozen `cerastes` matches its `SHA256SUMS`; `b747.diff` and `git diff b0b4fb58 <ref> -- src/backend/encode.cpp` have the same changed lines (md5); the three functions are byte-identical in `$W` and `s747-wt` (md5 of the extracted text). [R]
- **The 19 tests, 37 runs** (`call_contract_*`, `call_no_contract_*`, each mode of its `mode:` line), run one by one with the frozen s747 binary: every one gives its `expect:` line (12 verified, 14 errors at the expected line and category, 11 rejections at the expected line). `native-ok` not run. [R: `$S/audit-7/tests/*.txt`]
- **Invariant 1** on the 11 existing tests: the diff of each is the helper's declaration gaining `CERASTES_ENSURES(true)` and nothing else; no `expect:`, `mode:` or `twin:` line changes. [R: `git diff -U0`]
- **The implementer's probes** on the frozen binary: `c_conv`, `c_conv_auto`, `ni`, `sv`, `t02`, `t03`, `o_operator` ENCODED before and refused now; `g_checkcall`, `g_pred`, `g_pure`, `o_ctor`, `o_dyn_global`, `o_template`, `m_marker_only` refused on both; `n_noreturn`, `s_spec_noreturn_param`, `r_owning_result` ENCODED on both. [R]

## Attack 1: other roads to a contract-less function (all [R], encode only unless a full run is named)

| road | probe | old | new |
|---|---|---|---|
| declared through a typedef (`touch_t touch;`) | c02 | ENCODED | `call_without_contract` |
| block-scope declaration | c01, x21 | refused | refused (+ `call_without_contract`) |
| K&R `void touch();` (C23: no parameters) | c03 | EDG #140 | EDG #140 |
| `(touch)(&a)` / `(*touch)(&a)` / `(&touch)(&a)` | c06, x22 | 1 of 3 accepted | all refused |
| `(c ? touch : touch2)(&a)`, `(0, touch)(&a)` | c07, c08 | refused | refused |
| conversion: initializer, assignment, argument, `&touch`, arm of `?:`, `==` | c05, p21, p22, p24, p26, p11 | ENCODED (c05 **verified** on a full run) | `call_without_contract` |
| conversion by a cast, a returned pointer | p25, p23 | refused | refused |
| call in an initializer of a local | c15 | ENCODED | `call_without_contract` |
| `cleanup` attribute (implicit call) | c09 | refused | refused |
| `static` declared, never defined | c22 | ENCODED | `call_without_contract` |
| `inline` declared, never defined; variadic | c23, c30 | refused | refused |
| `main` | c21 | refused | refused |
| system header (`mktime`, `thrd_exit`, also declared by the program first) | c19, n01, n02 | refused | refused |
| a `check` or a contract that calls it; a `pure` function without a body, with an `ensures` | c17, c18, g_checkcall | refused | refused |
| ghost statement, lemma body | q01, q02, q03 | refused | refused |
| C++: `a != b` through `operator==`, `a < b`, `operator+(a, b)`, `operator,` | x01, x26, x18, x19 | ENCODED | `call_without_contract` |
| C++: literal operator, default argument | x02, x07 | refused (another rule) | `call_without_contract` |
| C++: `extern "C"`, a namespace, an overload beside one with a contract | x08, x20 | ENCODED | `call_without_contract` |
| C++: reference parameter, placement `new`, `auto fp = touch`, a reference to a function, `constexpr` pointer, a global pointer, dynamic initialization of a `static` local | x06, x06b, x04, x13, x13b, x13c, x13d, x15 | refused | refused |
| C++: call in a comma expression in a local's initializer | x23 | ENCODED | `call_without_contract` |
| declared through a contract type | p20 | refused | refused |

A call through a pointer whose type has no contract (`p/c32`) is encoded on both and is not this hole: the type's contract is the empty one, every converted function is checked against it, and a contract-less function without a body can no longer be converted. Full run on s747: `null-dereference` at the call (the pointer may be null). [R]

## Attack 2: what counts as a contract (all [R])

| form | result on s747 |
|---|---|
| `decreases` alone; `decreases` + `not_invalidating` | refused (c10, p09) |
| `not_invalidating` alone | refused (c38, the test) |
| `ref_to_uninit` / `must_init` on a parameter alone | refused (c39, m_marker_only) |
| `ref_to_uninit` on the function alone | refused (c40) |
| `[[noreturn]]`, `_Noreturn` by the program | a contract (c11, c11b, x16); full run of c11: verified, the code after the call is dead. That is 0015 item 4's `ensures(false)`, the program's own claim. `[[noreturn]]` on a later declaration only is EDG #1846 (n03). |
| `noreturn` of a system header | not a contract: `thrd_exit` refused, also when the program declares it first without the keyword (n01, n02) |
| `owning` on the function | a contract only where `apply_function_markers` gives the clause: on `void`, `int`, a `const` pointee, with an argument (`OWNING_N`) the marker is refused with its own report (c35a, c35b, c35g, c35d, x24); after the declarator or after the name the Viper has the `ensures` (c35c, c35f: `ensures (!(res == null)) ==> ... acc(...tok) ...`); `__attribute__((owning))` and `[[other::owning]]` are unrecognized and refused (c35i, c36b, c36c). |
| `owning` result alone beside a structure pointer and a global | full run: verified with `CERASTES_CHECK(a.x == 1)` and `CERASTES_CHECK(g == 1)` after the call (c13). The caller assumes the marker's clause and that a contract without an atom on `*p` or `g` does not write them, which is what every written contract is trusted for (a definition verified against that contract could not write them: `p/p14`, a body that writes `p->x` without `owns`, fails with `permission`). |
| `owning` parameter | on a structure pointer the value is forgotten: full run, `check` fails (c36e); beside an unmarked structure pointer the caller keeps `a.x` (c14, verified: the same trust); on an `int` refused (c36a); declarations that disagree are `annotation_mismatch` (c36d). |
| `static` locals of the caller (record 0076 item 8) | an `owning`-only callee is treated as any function used through its contract: `static int n = 0; n = 1; make(); CERASTES_CHECK(n == 1);` fails with `check`, as its `ENSURES(true)` twin does (s01, s02, full runs). |

## Attack 3: a function with a body and no contract
Unchanged. `p/c37` (two such callees, one taking a structure pointer): the Viper of old and new is byte-identical (`cmp`), full run verified; `p/p14` (the body writes `p->x`): the body fails, as it must. In the code: `has_body_here` goes straight to `function_of(callee, true, at)`, as before; the only change of order is that a reserved name already rejected returns null before the map is read, which refuses no less. [R]

## Attack 4: a correct program that a decided rule accepted
None found. Records 0040, 0042, 0043, 0044, 0047, 0058 and 0076 item 8 (`grep` for functions without a body) never make a contract-less one callable: 0042 item 4 and 0047 item 5 need a written atom beside the marker, 0058 item 2 gives `not_invalidating` no clause, 0076 item 8 speaks of "a function used only through its contract". The 11 tests that lose their helper are the only programs of the suite that change (the implementer's regeneration: 22 runs missing, the rest byte-identical; I did not rerun it). [R for the greps, I for "none"]

## Not reached
- The whole-suite regeneration and the rejection record (the implementer's; not rerun). `run_tests.py`, the lints, the VIR self-test: not run (not in my briefing).
- The fix applied to `main` alone: not built, not probed.
- `$W`'s own binary (with Part C): I ran only the frozen s747 one; the three functions are byte-identical in the two trees.
- vlibc's trust path (`lib_trust`): read, not probed; the diff keeps its order.
- A contract or marker written in a file that is neither the program's nor vlibc's (a third-party system header with cerastes attributes): not probed.
- Templates, member functions and constructors beyond the implementer's three probes (all refused earlier, M7).

No process of mine is left; every Silicon run was through `memrun`, at most 2 at a time, none timed out or was killed.
