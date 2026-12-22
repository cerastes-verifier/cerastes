# edg-backend-667 report 3: 20 names added, frozen as c2

**Outcome [R]:** `src/backend/config_macros.cpp` holds 106 names (A 22, B 44, C 4, D 25, E 11; one per line, sorted): B `__FLT_EVAL_METHOD__ __FLT_EVAL_METHOD_TS_18661_3__ __DEC_EVAL_METHOD__ __GCC_IEC_559 __GCC_IEC_559_COMPLEX __STDC_IEC_559__ __STDC_IEC_559_COMPLEX__ __STDC_IEC_60559_BFP__ __STDC_IEC_60559_COMPLEX__ __STDC_ISO_10646__ __STDC_HOSTED__`; A `__STDC_UTF_16__ __STDC_UTF_32__`; D `__LITTLE_ENDIAN__ __clang_literal_encoding__ __clang_wide_literal_encoding__ __FLOAT128__ __SIZEOF_FLOAT80__ __CHAR8_TYPE__ __BITINT_MAXWIDTH__`.
Driver self-test: 478 checks passed (it asserts 106 and the per-group counts 22/44/4/25/11; `__STDC_HOSTED__` moved from the "not on the list" assertions to the "on the list" ones). `scripts/format.sh --check`: conform. Build under the lock: clean. Frozen: `$S/frozen/c2/` (SHA256SUMS verified, README last); c1 untouched.

**Clauses widened (two, minimally; the new text):**
* A: was "cerastes defines it and no ordinary compiler does" (false for `__STDC_UTF_16__`, which clang defines): now **"cerastes defines it, and an ordinary build may not"**.
* B: was "an ordinary build defines it from its optimization, hardening, sanitizer or floating-point flags, which cerastes does not model" (`__STDC_HOSTED__` is `-ffreestanding`; the `<stdc-predef.h>` names are gcc's own defaults): now **"an ordinary build defines it from its optimization, hardening, sanitizer, floating-point or hosted-environment flags, or from its compiler's own defaults, which cerastes does not model"**.
C, D, E unchanged (D's "cerastes defines it as Clang 21 does, and your build may be gcc, another Clang or Apple clang" fits the added names).

**Probes on c2 (hook, no Silicon)** `$S/edg-backend-667/pr/`:
* direct read of an added name, `#ifdef __LITTLE_ENDIAN__` (line 3): one error, "the macro "__LITTLE_ENDIAN__" is read here, and cerastes defines it as Clang 21 does, and your build may be gcc, another Clang or Apple clang: ...". `#if __STDC_HOSTED__` (line 1): one error with the new B clause.
* `#include <float.h>` + `#if FLT_EVAL_METHOD == 0` (line 4): one error, "the macro "FLT_EVAL_METHOD" is read here, and its replacement list reaches the macro "__FLT_EVAL_METHOD__" (an ordinary build defines it from ... which cerastes does not model)": the expected new taint works.
* `<float.h>` + `<limits.h>` with no read: passes the gate (the hook's "Silicon did not finish within 0 seconds").
* The 89-test own differential (same set as report 2) base vs c2: 87 identical (text and `.vpr`), the same two pre-registered tests differ. No new firing on any of them.
