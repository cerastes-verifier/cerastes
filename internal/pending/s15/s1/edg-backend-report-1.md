# edg-backend, report 1 (S15 session 1): Steps A and B

**Outcome.** Step 0 done, the baseline matches the expected counts, `unfreeze.py` is built and tested, table T-I is confirmed. No file of the tree changed by me; nothing committed.

## Step A [R]
- Submodules (`--reference` the main checkout's module stores) edg c8a18a5c, silicon 6b540aa4, vlibc 3e4d20f8, silver f02e7010. `build/tools`, `doc/node_modules` and `build/doc-npm.stamp` copied from the main checkout (read only); no download. `bootstrap.sh --build-only` done 15:20:03Z (`edg-backend/build.log`).
- `$S/tools/` (README there): S14's tools re-pointed (`grep s14`: none), memrun (slice `cerastes-s15.slice`, 16 GB / 10 GB), `spike-run.sh`, `spike-sil.sh`; shellcheck clean.
- Watchdog running: pid 1379958, 64800 s from 15:15:30Z (left running on purpose; stop at the close).
- Baseline `25b1b3e113` at -j 8 (`$S/base`, frozen `$S/frozen/base`, README written): self-test 5367 cases, 1684 rejection cases, 0 problems (22 s); regeneration 16516 files, 0 missing (553 s, done 15:31:06Z); rejections 6318 runs, 8783 lines (162 s); raw texts 6318 files (100 s, done 15:35:28Z). All rc=0.
- `$S/tools/unfreeze.py` + `unfreeze_test.py` (`python3 $S/tools/unfreeze_test.py`: 0 failures; `unfreeze.py --no-rows cl.vpr cl_frozen.vpr`: explained, 2 freezes, 18 rows back to `write`).
  It removes only: `exhale .. write / 2` of one local, directly behind its rows at `write` tagged `internal` (each cell once, value with flag), and behind that freeze it drops the amount on that local's exit and loop rows. A wrong amount, a second freeze, a freeze naming another local, a missing or untagged row: each stays a difference.
  Limit: a consistent freeze of a local that is not `const` cannot be told from the text; it is a PROBLEM only when the declaration line in the map has no `const`/`constexpr`. To check against il-analyst-L's first real Viper (the shape of its `internal` rows) and the edge freezes before a switch's break label.

## Step B: table T-I (`$S/table-t-i.md`), confirmed
- Code read at the cited sites (42466-42501, 42807, 4882, 42413, 44142-44194) and one IL probe (`edg-backend/probes/ti.c`: 0 `initk_static`, every auto is `initk_dynamic`): one definite last statement for every kind Part L accepts.
- Additions: C23 `constexpr` is refused by the front end in C (`error #20: identifier "constexpr" is undefined`), so it is C++ only; `const` through a typedef or on an array's element reaches the encoder's two predicates.
- T1 to T3 and the switch ruling are noted for Step C (state file). No existing test or doc source has a `case`/`default` behind an uninitialized `const` declaration in a switch body (textual search `edg-backend/find_switch.py`: 0 hits).

## For the orchestrator, before Step C
1. **S14's function.** The refusal of an address-taken `const` function-pointer PARAMETER is in `encode_body` (48165-48172 at cac04e8c37), S14's. S14's one hunk there is at base ~48270, textually disjoint. Options: (a) you and S14 agree that I change that one condition; (b) the parameter form stays refused with today's text. Everything else of the parameter freeze goes in the signature reader, not `encode_body`. I recommend (a).
2. **Three existing `expect:` lines outside the plan's flips would change** [I: from the refusal texts in `$S/base/rej-out`; not yet measured]:
   - `tests/memory/negative/fnptr_cell_reject_const_param_address.c` L23 (`limit_fn *const p = q; (void)&p;`, a local: the gate at 42432 that the approved flip `fnptr_const_address_taken.c` lifts) and L19 (the parameter, only with 1 (a));
   - `tests/memory/negative/fnptr_cell_reject_pointer_to_const_cell.c` L23 (`int (*const p)(int) = inc; .. = &p;`, the same form as the approved flip, then `&p` stored into a `K *const *` local: whether it then verifies or meets another refusal is unknown).
   They are not static storage, so no later part's survey covers them. Recommended: put them in T-F as one question to the owner, with the outcomes measured once the gate is in my tree, before the commit. A narrow alternative for L23 of the first only: keep refusing a cell of a CONTRACT function type.
3. `fnptr_cell_reject_const_struct_local.c` (listed as survey): L23 should lift with the structure gate, L29 (static) stays.
4. **Gate narrower than interface-notes §5.2:** a structure with a `bool`, enumeration or pointer ARRAY member is inside §5.2 but outside record item 2 ("arrays of integers, characters or function pointers"; item 7 gives the others to Part A). I will refuse it with its own text unless you say otherwise.

**counsel calls:** none. **Context:** about 300k (estimate): a fresh instance for Step C is advisable; `$S/edg-backend-state.md` is written for it.
