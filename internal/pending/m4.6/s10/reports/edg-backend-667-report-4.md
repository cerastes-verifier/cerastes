# edg-backend-667 report 4: c3 (a tainted name in a command-line macro's body is refused with no position)

**Change [R]:** `scan_config_macro_text` (annotation_checks.cpp): the command-line loop now runs after the closure and refuses, with no position, a command-line macro whose replacement list holds a listed name (as before) or a tainted name other than its own (new). Text of the new form: `the macro "X", defined on the command line, holds the macro "S" in its replacement list, which reaches the macro "N" (<clause of N>)`. One error per macro (the first listed or tainted token). Everything else as c2.
`scripts/format.sh --check`: conform. Build under the lock clean. Driver self-test: 478 checks passed. **No self-test case added**: the route needs the IL's macro list (a front end run); the driver's self-test has no front end, so it can check only the list and the reader. The probes below are the evidence. Frozen: `$S/frozen/c3/` (SHA256SUMS verified, README last); c1 and c2 untouched.

**Probes on c3 (hook, no Silicon), `$S/edg-backend-667/pr/`:**
* `#include <float.h>`, `-DX=FLT_EVAL_METHOD`, no use: one error, no position: the macro "X", defined on the command line, holds the macro "FLT_EVAL_METHOD" in its replacement list, which reaches the macro "__FLT_EVAL_METHOD__" (...).
* The same with `#if X` after the include: two errors, the no-position one and `useif_f.c` line 2 ("the macro "X" is read here, and its replacement list reaches ...").
* `#include <stdlib.h>`, `-DX=__GNUC_PREREQ(4,0)`, no use: one error, no position (holds `__GNUC_PREREQ`, which reaches `__GNUC__`).
* `-DX=__EDG__` (listed): unchanged, one error with no position. `-DX=1`: passes the gate.
* **Observation:** without `<float.h>` in the program, `-DX=FLT_EVAL_METHOD` is not refused: `FLT_EVAL_METHOD` is then defined by no header the unit reads, so it is no tainted name (the closure runs over the unit's own macro list). Likewise `-DX=__GNUC_PREREQ(4,0)` without a glibc include is a front-end error (#59), not ours. The refusal depends on the headers the unit includes, as taint always does.
* Own differential base vs c3, the same 89 tests as before: 87 identical, the two pre-registered `lit_has_paste_not_a_file_query*` differ; nothing else.
