# test-mutator-v2, report 1b (2026-12-17; answers the coordinator's decisions on report 1). No Silicon

**Outcome.** Decisions 2 and 3 done; decision 1 is recorded for phase 2 (the three pins keep `byte_range` until the first frozen/v2c run; each correction there is listed with the reason in its header; a form v2c accepts is a STOP). `run_tests.py --check-headers`: 9964 of 9964 ok; `VlibcSourceFixtureTests` 9/9; no process of mine is running. Every new file encodes on frozen/s3end (regeneration hook, rc 3 = Silicon reached; no warning left); the Silicon outcomes are NOT run. [R]

## Decision 2: stale header text (comment lines only; no `expect:` line touched)
- `string_src_memset_{sizeof_parameter,sizeof_dereference,sizeof_conversion,alignof_typeof}.c`: the "Pre-registered ... fails today by design" line now says the encoder read the forms until the S1 fix and that on frozen/s3end the hook refuses each with one `byte_range` at L14 (checked 2026-12-17).
- `string_src_macro_{glue_inject_right_strlen,glue_inject_wrong_memcmp_helpers_true,return_twin}.c`: the "PRE-REGISTERED (macro-channel fix ...)" line now says it was pre-registered before Commit M's fix, that the tag exists, and that the hook refuses at exactly the lines above. (`string_macro_while_src.c` and `string_src_macro_over_contract.c`/`..._user_expands_definition.c` carried no such text.)

## Decision 3: the four gap twins (`tests/vlibc/negative/`, option header, `// twin: tests/vlibc/string_src.c`; generator `build/m4.6/s4/test-mutator-v2/gen2.py`)
Each is the accepted form plus one seeded fault, so a refused form would add a `byte_range` error and fail it. Expect lines are pre-registered from the record, the sibling twins and the audit's Silicon observations; each header says the Silicon outcome is not run.

| file | form (a to d) | fault | pre-registered expect | confidence |
|---|---|---|---|---|
| string_src_forms_const_conversion.c | (a) `const char* dest = (const char*)__dest;` of a non-const `void *` (memcpy shape) | the loop only counts: nothing is copied (the body cannot store through a const pointer) | `error invariant-preserved @ L20` (the invariant), `error postcondition @ L29` (return: the `must_init` promise of `__dest` is then unkept) | the second line is an inference (flags unknown after the loop); the first run may show one error |
| string_src_forms_loop_conversion.c | (b) `char* s = (char*)__s;` inside the loop body (memset shape) | no invariant can name the local (the record forbids naming `__s`): the invariant is `i <= __n` only | `error postcondition @ L26` twice (the quantified claim and the `must_init` promise) | the same pair the audit saw for a missing store; may merge into one |
| string_src_forms_call_argument.c | (c) `vlibc_memset((char*)__dest, 0, __n);` in a memcpy body: the conversion is a call argument, the caller-side byte rule converts back | zeroing in place of copying | `error postcondition @ L15` (one) | vlibc_memset's contract leaves `__dest` initialized, so only the copy claim fails: moderate |
| string_src_must_init_return_before_last_store.c | (d) a copy loop `while (i + 1U < __n)` that stops one byte early, `return dest;` | the last store is missing | `error postcondition @ L28` twice | as the audit's "two errors at one line"; may merge |

Why (b) and (c) are not a pure "one cause, one error" must-verify twin: the record forbids naming the parameter in an invariant (`string_src_memset_invariant_names_parameter.c`), so a conversion inside the loop cannot have a byte invariant; the one cause is stated in each header. A first-run correction of an expect under question 160 is likely for the doubled lines of (b) and (d) and the second line of (a): I will list each with its reason.

## Left as notes
- N4 (a program macro over the header's declarator ends `internal_inconsistency`, exit 3): no test (an internal error has no category), as decided.
- `volatile` in the conversion, the success line's option note: unchanged (not pinnable).

## Files
New: the four twins above. Changed (comment lines only): seven tests listed under decision 2. Scratch: `build/m4.6/s4/test-mutator-v2/`.
