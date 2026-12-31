# Viper of record 0086 item 10 (b): the local a call passes

The lowering's own text (`--cerastes_verify_selftest=silicon_timeout --keep-vpr`, S19 session 2's Commit 3 build), read by
`BoundArgumentTests` of `scripts/test_lint_viper.py` and by the `ba-*` classes of `scripts/test_lint_mutate.py`.
The map beside each file names its C++ source by base name.

| File | What it holds |
|---|---|
| `param` | `tests/memory/call_cond_index_param.c` (C23): a matrix member's local `b__0`, an integer array's root `t__0`, a value that reads memory |
| `two` | `call_cond_index_two.c`: two locals, `b__0` and `b__1`, in one call |
| `loop` | `call_cond_index_loop.c`: the binding inside a loop |
| `count` | `call_cond_index_count.c`: a range's count, an `Int` local |
| `leaf` | `call_cond_index_leaf.c`: an array leaf of a by-value structure |
| `fallback` | the call written out, because a method call stands between the binding and a value that reads memory: `int r = one() + gw(&a[h->v != 0 ? 1 : 0], 1);` |
