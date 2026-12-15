# edg-backend-x state (session 6, Part X: the C++ class reader)

## Done
- Step 1 (design, no edit outside build/m4.5f3/s6/edg-backend-x/): report 1 written to `build/m4.5f3/s6/edg-backend-x-report-1.md` and handed back.

## Waiting
- The orchestrator's go (and word that the question 1 commit of `encode.cpp` is in). Do not edit src/ or include/ before it.

## Next step (Step 2, after the go)
1. `include/cerastes.h`: P92b's `build/m4.5f3/s6/p92b/class-block-v1.txt` before the line `// Ghost code (decision 0074 items 13 to 18)`; `diff` against `build/m4.5f3/s6/p92b/final/cerastes.formatted.h`.
2. New `src/backend/seq_class.{h,cpp}` (+ `src/backend/CMakeLists.txt` line 37), then encode.cpp / annotation_checks.cpp / expr_tree.cpp / il_query.cpp as report 1 section 9 lists.

## Files changed so far
None under src/, include/, tests/. Scratch only: `build/m4.5f3/s6/edg-backend-x/` (probes `probes/t1.cpp`, `t8.cpp`; `run.sh` = wrapper header run, `runp.sh` = byte-patched frozen base binary with the scratchpad V1 header as the REAL header).

## Processes started
None running.

## Facts worth keeping
- With the real header (system file) today's reader already refuses a class local (`unsupported_type ... a struct declared in a system file`) and a class data member (`unsupported_declaration`): measured with `runp.sh` (frozen base + p92b patched binary). P92's "not refused" was an artifact of its wrapper header (a verified file).
- `usual_arithmetic_conversions(a_type_ptr, a_type_ptr)` (exprutil.h:1881) is exported by the cerastes binary (`nm`): usable for `last(n)` / `subseq` difference types.
- `stmk_return`: `return_dynamic_init != NULL` implies `expr == NULL` (il_def.h:16745): every class-valued `pure` body and getter body goes through it (encode.cpp 9623, 11213, 20626).
