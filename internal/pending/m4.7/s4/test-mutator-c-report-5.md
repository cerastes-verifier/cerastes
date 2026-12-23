# test-mutator-c report 5 (M4.7 s4)
1. `fnptr_grant_list_walker.c` is in `grants/` with `negative/fnptr_grant_list_walker_null.c`; grants/ is now 8 + 20, 92 passed, 0 failed (`g-run2.log`, frozen/g1).
2. `fnptr_node_reject_recursion_bodiless.c` is out of pred/ and its generator: pred/ is 16 + 44, headers ok (no new run: a file was only removed).
3. The nested test is left to test-mutator-d; `fnptr_grant_not_followed.c` kept.
4. `FLIPS.txt` written in `part-d-tests/{pred,grants,str}/`; no added file exists in `$W`.
5. str/ is unchanged (12 + 40 + the example). No process of mine is left.
