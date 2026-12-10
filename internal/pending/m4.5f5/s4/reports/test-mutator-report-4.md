# test-mutator report 4 (M4.5f5 session 4): the `cerastes_live` invariant pair (Audit D should-fix 1)

Outcome: both files written and PASS in both modes (`run_tests.py -j 2 -v`, 12 passed 0 failed, native-ok clang 2 / GCC 2, 24 s wall) [R]. `--check-headers`: 8583 ok [R]. Native compiles (clang/gcc, C23/C++20) clean [R]. No process running.
- `tests/memory/own_payload_loop_invariant_live.c`: bodies of the auditor's V7 probe (own_payload_loop_invariant_block_site.c with `cerastes_live(c->rec)`), header expect verified, native-ok, both modes; Pins / Pre-registered as you specified.
- `tests/memory/negative/own_payload_loop_invariant_live_freed.c`: V8 (the record freed before the loop; `g1` kept as in the probe), `twin:` the positive, `expect: error permission @ L48` (the line held: the invariant is at L48; header is 5 lines as the probe's).
No `expect:` correction was needed.

Exact output (`build/m4.5f5/s4/frozen/cerastes verify <file>` from the file's directory):
```
own_payload_loop_invariant_live.c: verified (2 functions; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)
own_payload_loop_invariant_live_freed.c:48: error: permission: enters this loop without `c->rec` pointing to a live object, which its invariant needs
```
(exit 0 and 1.) Idle until "MUTATE".
