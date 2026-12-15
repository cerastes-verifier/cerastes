# il-analyst-p92 state (probe P92: the IL of cerastes::seq<int>)

Updated: see `date -u` at bottom.  Everything is under `build/m4.5f3/s6/p92/` (no file of src/, tests/, scripts/, doc/, include/ touched).

## Done
- Task 1: draft header `p92/cerastes.h` (full copy of include/cerastes.h + the class, inserted before "// Ghost code (decision 0074 items 13").
  Native checks (g++ 15.2.0, clang++ 23.0.0 ubuntu build): `probes/native_all.cpp` compiles+links+runs, -std=c++20 -Wall -Wextra -Wpedantic -Werror -U__CERASTES__; C files of tests/ compile with the header (c23); C++17 sees no class.
  Null constants: `out/null.txt` (all 3 compilers agree).
- Task 2: probes p1..p10 and ref/r*; `all.sh` regenerates every .il and `out/*.txt` (condensed views by `ilx.py`).
- Item 9 (today's reader): `today.sh probes/pN.cpp` -> `today/pN.out`.

## Tools (all under p92/)
- `fe.sh` = cerastes-fe with `<cerastes.h>` = `inc/cerastes.h` (a wrapper that includes the REAL include/cerastes.h by absolute path, then the draft class; `mkwrap.py` makes it from `cerastes.h`).  A full copy at another path cannot be read as <cerastes.h>: the front end's macro guard (`annotation_macro_changed`, path of CERASTES_SOURCE_INCLUDE_DIR) rejects its `#define CERASTES_H`.
- `ilx.py FILE.il [FUNC..] | --attrs [NAME..] | --routine NAME | --chain NAME | --block ADDR` condensed IL views; lines `L<n>` are raw lines of the .il.
- `today.sh`: `build/cerastes verify` with the wrapper (probe copied with the include replaced; -I cannot beat the tool's own include dir).

## In progress / next
- report 1 (written to build/m4.5f3/s6/il-analyst-p92-report-1.md), then: today's reader per use (isolated probes), row-position fields, final header text, report 2.

## Processes
None left running.
last: Tue Dec 15 12:59:57 PM UTC 2026
last: Tue Dec 15 01:07:25 PM UTC 2026
