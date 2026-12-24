# Audit F: the nested fold on demand (record 0073 item 17), snapshot 65a6b349f9 against 6d1f43fef3

2026-12-24, 15:51Z to 16:42Z. soundness-auditor (Opus). [R] = run or read by me this session; [I] = inferred.

**Verdict: one blocking item, fail closed. No wrong program verified, no leak was hidden, no false termination proof.**
After B1 is fixed (one condition in `lower.cpp`, one or two must-fail tests, the record's sentence) Commit 1 can go, as far as this audit reached.

Programs: `audit-f/p`, `q`, `w` (`gen1.py` to `gen5.py` write most of them). Outputs: `audit-f/out/<program>.<mode>.<base|f1>`. The machine was loaded (load 60 to 90), so the times are no measurements.

## Blocking

**B1. The ROOT node's payload handed over by a block site too, with a second node open: `permission` before, exit 3 now.** `src/vir/lower.cpp:10769` (`if (left < h.depth)`) [R]
- The payload separation row stands in nested blocks only. Record 0073 item 17 says the root's case is "a listed limit, as it was before S13". That holds for d = 1 only. With d > 1 the base stopped at the held row of the second node (source terms). Now the nested fold succeeds, the root's fold takes the record, and nothing in source terms is left.

| program | base | f1 |
|---|---|---|
| `p/b01_root_payload_ret.c` (`return h->rec` under `ensures(owns_block(s) && owns_block(out))`, second entry `m` open) | exit 1, L15 `permission`, held row of `s->entries->next` | **exit 3**: "internal check: Silicon's own check of the postcondition of `f` (cerastes bug: ...)", and a false `leak` L16; C++20 the same |
| `p/b03_root_payload_ret_second_open.c` (the same, `m->rec` read and written too) | exit 1, L15 `permission` | **exit 3**; C++20 the same |
| `w/b05_root_int_payload_ret.c` (an `int *` payload, `ensures(... && *out == 4)`) | exit 1, L11 `permission` | **exit 3**: "Silicon reported assert.failed at line 267 ... for the reason "insufficient.permission"" |
| `p/b02_root_payload_call.c`, `w/b08_root_payload_call_value.c` (at a call) | exit 1, L14 `permission` | exit 1, L14 `lifetime`: "uses `r` after the object it points to may have ended" (false text) |
| `w/b00_root_payload_ret_depth1.c` (d = 1, for comparison) | exit 3 | exit 3 (older than S13) |

- **Fix, tried on the emitted Viper by hand** (`fixroot.py`, `vpr/*.fixed.vpr[.out]`): the same row at the root, right before the root's `fold`. b00, b01, b02, b03 and b05 then each give exactly one error, that row. The correct `b06_fresh_ok.c` and `b07_taken_out_ok.c` still verify.
- **What it changes** (`whichroot.py` over the 612 C23 files of `f1/vpr` with a fold on demand):
  - with `h.depth > 1` as the condition: only three programs, all new in S13 (`own_deep_payload_beside_site.c`, `own_deep_payload_record_also_site_call.c`, `..._return.c`). "d = 1 byte for byte" stays true.
  - at d = 1 as well (this closes b00 too): also `fnptr_node_payload.c`, `fnptr_node_payload_untested.c` and the new `own_deep_limit_root_payload_site.c`. The first two are older programs, so the plan's stop rule applies: not for this commit without a decision.
- **Goes with it:** the record's (C2, payloads) sentence; a must-fail test from b01 and one from b05; `tools/unnest.py:195`, which refuses such a row at level 0; the lint's rule, if it pins the row to nested blocks.

## Should fix

**S1. The false `lifetime` text is met in more forms than the record and the page name.** The listed limit names only a later `m->value` (`permission` at the read; confirmed, `p/e01`). After a hand-over that folds the open `m = n->next`, every use of the pointer value itself is `lifetime`, "uses `m` after the object it points to may have ended", in a correct program: [R]
- `peek(s, m)`, a plain pointer argument beside the list (`p/p01`, L14);
- `if (m == NULL)` after a call that took the list and gave it back (`p/p05`, L14). Copying or storing `m` goes through the same row [I].
- Not affected: the first node `h` in `peek(s, h)` (`p/p02`: no error at the call) and `peek`'s value arguments (`put(s, m->value)` verifies, `p/p03`).
- The base refused both programs at the call (`permission`). Fail closed. Add the two forms to the limit in the record and in `memory.adoc`, and pin one.

**S2. "folding it back needs" does reach a user;** il-analyst report 2, "For the record" 1, is wrong. `lower.cpp:9696` builds the vlibc allocator's row from `who_needs`. `q/v02_vlibc_node_below.c`, L14: "calls `take`, which needs the list `a` owns, and folding it back needs this function `a->next` to be a block of the platform's allocator (`owns_block`); ..." The verdict is right. The sentence is broken English, at the base too (L21, "folding one node back needs this function `b` to be"). No test pins it; the grep found none because no program of the corpus has the form.

**S3. The caps for three and for four or more links have no C test.** No `own_*` test has a node with three links to its own type; only the VIR self-test covers them, as text. My two correct programs (`p/j01_three_links.c`, three children open; `p/j02_four_links.c`, two) gave no result in 300 s. This is not new: j01 gave none at the base either, nor with three written folds (`r/j01_three_links_written.c`, exit 3, timeout). But `memory.adoc` now promises "three levels where a node has three links, two where it has more". Add a small C test that finishes, or say less.

**S4. `doc/modules/ROOT/pages/tutorial/lists.adoc:295` holds the placeholder `@@UNSET@@`** where the tool's output belongs.

## Notes

- **N1. `unnest.py`** caught every one of 184 dropped nested rows in four programs, and missed 28 of 59 in the two it marks `NOTE:` (`own_nodes_folder_wrap.c`, `own_nodes_folder_add.c`: a nested fold of the other predicate of the pair) (`mut_unnest.py`). I closed that gap for the snapshot: `cross.py` compares those nested bodies with a base root fold of the same predicate from another file, and all are equal (rows and categories, not message texts).
- **N2.** Wrong programs can take longer to refuse: `a03` 118 s to 237 s, `a18` 74 s to 114 s, under load. The default limit is 300 s, and past it the answer is exit 3 (timeout).
- **N3.** On a cycle the last held row still advises "write `CERASTES_FOLD` for the nodes beyond", which cannot help. The base has the same advice.
- **N4.** `termination` where `permission` stood (`q/e07`, a node written in an inner loop, then folded back): the listed D5 false alarm.

## Sound, with the run that shows it (f1, C23; exit 1 at the right line unless said)

1. **Sharing, cycles, foreign or unset nodes.** One node under two parents at two levels, both member orders (`a01`, `a02`), under two grandchildren (`a03`); cycles of one, two and three, and into the middle (`a04`, `a05`, `a06`, `a09`); freed below (`a12`); unset value or link three deep (`a13`, `a14`); two lists of one call that reach each other, both orders (`a07`, `a08`); a site three deep at a call and a return (`a10`, `a11`); a site's own node reached again (`s03`); two leaves of one holder that share (`j03` to `j05`, `s02`); record shared or freed two levels down (`a17`, `a18`); nested payload as a site (`b04`, `g03`); mutual pair, cycle and shared (`m01`); a vlibc node below (`v02`).
2. **Leaks.** Dropped below, in the middle, folded and then dropped, behind a stored NULL, on an error path, behind a conditional pointer, before a `return` in a loop: all `leak` (`c01` to `c06`, `k02`, `e03`, `e05w`).
3. **Other sites beside a list.** Refused by the reader, so (C2) has no further gap: a site through a load, a guarded site, `owns`/`reads` atoms, a record leaf beside a link leaf, an `owning` parameter or result, a written instance beside a site (`w01` to `w08`). The payload gap is the root's alone.
4. **Loops and landings.** `return`, `break`, `continue` with three nodes open verify (`e02`), wrong twins fail (`e03`, `e04`, `e05x`); `return` in an ordinary loop (`e05`); predicate loop beside a site (`e08`).
   **Measure:** rearranged lists of the same length get `termination`, in a loop (`r05`, `r04`) and in recursion (`t02`, `t03`, `r03`); real descent verifies (`r02`). A fold gave no false decrease.
5. **`open_nodes`** is read by `fold_depth` alone, which chooses the number of guarded blocks, the place of the links' rows and the texts [R, grep and code]. A caller before its callee's definition verifies (`h01`). Lemmas and ghost calls over lists are refused (`y01`, `y02`). A loop with a 26-deep nested conditional costs no front-end time (`x01`, 0.30 s against 0.31 s).
6. **Feasibility.** `CERASTES_CHECK(0)` fails after a nested fold at a call: list, tree, two lists, list with a site (`d01` to `d04`). Not probed after a loop entry.
7. **Number of errors.** One per cause, except an unset link at the last level (two, as at the base: `a14`). `i01` gives 3 where the base gave 4. The paths and depths named were right in every output I read.
8. **The changed programs.** Re-run: `unnest.py base/vpr il-analyst/w-vpr` gives rc 0, `NOT item 17: 0`. Over the snapshot's own tree (`f1/unnest.log`, read) the 6 files "not item 17" are the three doc programs whose source changed. `rejections.txt` is identical in `base` and `f1`. No `inhale`, `assume` or axiom in the diff.

## Not reached

- The 98 changed programs in Silicon, and the test suite: not run by me. The lint on the new forms: not looked at (Audit FL).
- C++20: only `b01`, `b03`, `b04`, `a02`, `a11`, `m01` (same results as C23).
- The caps at 8 and 4 (their tests exist, I did not run them); `goto` out of a loop; times on a quiet machine.
- Never got as far as the attack, refused by the reader: a node in an array block, an interior pointer, a local node, `new` in C++ (`n01`, `n02`, `n04`, `n06`, `a16`).

## Processes
None of mine is running. I stopped one run of my own early (`r/j02_four_links_written.c`, base, at 257 s: no result). Nothing in the repository was edited; all files are under `build/s13/s1/audit-f/`.
