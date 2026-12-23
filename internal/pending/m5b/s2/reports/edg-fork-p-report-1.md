# edg-fork-p report 1: table T-P (no code yet)

**Outcome.** T-P is written: `build/m5b/s2/p/table-TP.md` (interface section first, for edg-fork-a). Two of the plan's
assumptions do not hold, and both would have left a wrong program verified:

1. **EDG's macro invocation records leave the annotation out of the `W` shape** [R, `p/probes/w.c`, today's
   `cerastes-fe.sh --il_display`]: `#define W(x) ANN(__COUNTER__ >= 0)`, `W(1)` records `__COUNTER__` with parent W,
   not ANN. So the chain cannot come from the records; the front end keeps its own (table (c)). Same chain in every
   configuration, so no tree-on configuration is needed for it.
2. **A nested `_Pragma` runs after the macros it was written in have returned** [R code, `probes/d1.c`]:
   `ID(ANN(_Pragma(...)))` runs it in ID's rescan, where only ID encloses the text. The chain therefore also lists
   what was expanded inside the arguments of an enclosing invocation (table (d)).

Interface recommended: a list in IL memory read at `back_end()` (no IL structure change), requested by
`request_preprocessing_events()`; the getter asserts if nobody asked. Every counter increment is one site and each
operator scanner has one caller: no other state-changing operation is reachable by expansion (table (a)).

**Decisions for you** (I proceed with the recommendation unless you say otherwise):
- A. Own chain tracking, over-approximating (more entries than "stands in", never fewer). Alternative: none sound
  that I found.
- B. Opt-in by a function call, which the pin move must make (getter asserts). Alternative: always record (cost on
  every macro invocation of every user of the fork).
- C. PCH: save the events with the PCH. Fallback if it fails: command-line error for events with PCH.
- D. Test switch `--list_preprocessing_events` (test builds only), not remarks.

**Side observation, not audited** [R `$W/src/backend/macro_channel.cpp` 563 to 615]: cerastes's decision 0011 item 4
reader walks the same records' parents. It uses them for the root (an `#if` exemption) and to place a record with no
position, and the root in the probe is still right, so I saw no hole there; only the middle of the chain is wrong. The
pin move's event reader must not use those records.

Not done: no code, no test, no commit. Built: the stock parent build (`p/stock`, `p/base-bin`).
