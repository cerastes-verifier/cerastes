# edg-backend report 2 (S13 session 1): the lane on the old computer, and unnest.py (15:14 to 15:24 UTC)

Outcome: both stand and are tried. **One finding for il-analyst (fails closed, a diagnostic):** the nested blocks' separation rows, node and payload, lack the note
"this is the postcondition" that the root's separation rows carry at a `return`. [R] = read/run this session.

## Finding (for il-analyst)
[R] il-analyst/rows/f/list2.c.vpr.map: the root row "promises the list `s->head` owns on return, but it may share a block ..." has note `list2.c:7:this is the postcondition`;
the nested row "promises the list `s->head->next` owns on return, ..." has none (same in tree2.c and in a payload program of mine, `edg-backend/unnest-t/src/pay3.c`).
Cause [R]: `src/vir/lower.cpp` (working tree) adds the note to the root's separation rows with `note_of` (near line 11333), while `fold_node` emits the nested ones with
`fold_meta(h, ...)`, whose `h.note_loc` is empty at a return. Record 0073 item 17: "A nested row reads as the root's does". unnest.py refuses it (I did not weaken it);
a copy that drops that one note (`edg-backend/unnest-t/relaxed.py`) accepts all of il-analyst's rows byte for byte.

## 1. The lane, `S/tools/oldpc.sh`
- `oldpc.sh <commit> <list file> <jobs> <out log>` (run_tests.py -v on the list) and `oldpc.sh --direct <commit> <dir of .c/.cpp> <jobs> <out log>` (`cerastes verify`, c23 and c++20
  or OLDPC_MODES; one line a run with exit status, seconds, first diagnostics; full outputs in `<out log>.d/`; OLDPC_KEEP=1 keeps the Viper).
- Lane `~/cerastes-lanes/s13` (a `--no-hardlinks` clone of `base`, submodules `--dissociate`d, `build/tools` copied; `base` only read). `~/cerastes-lanes/s13-in` holds a run's files and is emptied after each run.
- One run at a time (a lock on the lane there, so several agents may call it); jobs 1 to 10; slice `cerastes-s13.slice` MemoryMax=24G no swap (12 GB a direct run); backs off (exit 75) if a java, z3 or container is there, or under 14 GB available; prints boot ID before and after and the load a minute in.
- A commit object is enough (`snap.sh` gives one for uncommitted work); it must descend from 76b9c7b7ae or the bundle carries what it needs.
- Tried [R]: five tests of 76b9c7b7ae at -j 5: 22 passed, 0 failed, 34 s, boot ID b6e70ab3-... unchanged; direct mode on two probes: 4 lines, 10 s. shellcheck clean.

## 2. `S/tools/unnest.py <base vpr dir> <new vpr dir>`
- Removes item 17's nested blocks (exact head and place), puts the held and liveness rows back behind their empty fold, undoes the two rewordings and the root held row's advice, renumbers the map; vpr and map must then equal the base (worktree paths normalized). Exit 1 on anything else.
- A removed block is read against the root's fold of the same predicate: vpr rows after substituting the pointer, map rows after substituting the path; separation and payload separation rows against the root's separation rows; heads, sites, payload leaves, advice texts and equal depths are checked.
- **Limit:** for a nested block of another predicate (a mutual pair) the vpr text is read against a root fold of that predicate in the same file, the map rows are not; with no such root fold only the nested copies are compared with each other, and a `NOTE:` line says so.
- Tried [R]: il-analyst's list2 and tree2 (d = 2 and 3, call, return, loop) and pay3 (payloads, loop): accepted by the relaxed copy, refused by unnest.py for the note alone. 13 hand-made faults on list2 (dropped, doubled and changed nested row, dropped separation row, held row before a block, an extra `if`, a head without its flag, category, position, advice, dropped nested fold, dropped root held row, dropped whole block): all refused (`edg-backend/unnest-t/mutate.py`).
- Not yet run over a whole regeneration (Part F's lowering is still being edited). Item 18's mode comes with Part V.

## Next
Table T-V, then Part V in a side tree (report 3).
