# il-analyst-l, report 1 (2026-12-28)

**Outcome.** 1540's case is edited and passes. T-M: **build item 10 as written** (atoms give the const share), not "atoms ask `write`".
- 1540 [R]: `src/viper/selftest_cases106.inc`, case `rosg1rej_k12_ptr_global_target` now a `static` local pointer in a function; name and
  message unchanged. `cerastes-vir-selftest` over the 11:28 build: 5971 lowering cases, 1915 rejection cases, **0 problems**. Line in `P-READY`.
- T-M [R]: `$S/t-m.md` (verdict on top, then "lower.cpp"): 13 places in `lower.cpp`, about 30 statements, one `is_const` flag on 5 carrier
  structs; 193 reader lines in 100 functions grouped. Under the plan's 40; no site without a fail-closed answer.
  Silent if left: `freeze_rows` (1), `program_start_method` (3), array start rows (5).
- Hand rows [R]: `$S/row-shapes.md`. Local, `bump` on local and heap with `free`, array of 2, `const int tag[4]`, nested, by-value copy,
  `*p` copy, struct global: correct texts verify, wrong twins fail at their row, `check(false)` fails. A silent one verifies as expected
  (freeze AND exit share dropped; `program_start` left at `write` with a store in `main`). (e) list: predicate unchanged, not run.

**Decisions needed (orchestrator), before code:**
1. Caller rows: `perm >= write / 2`, never `==` (a C heap caller holds `write`).
2. All-`const` type: `f(p, q)` with `owns(*p) && owns(*q)` fails its own `internal` row "two places ... owns are different" (c_allconst).
   Default: leave that row out where all shared cells are `const` leaves. (Answers il-analyst-v's OPEN 3: `p != q` no longer follows.)
3. Scope of the first commit: pin (M8) `const` leaves in an array of structures not wholly `const`, and loop `owns(*p)` over such a type.
4. Page limits: lending `owns(*p)` of an automatic or static object gives the whole half (the `const` value is forgotten unless `ensures`
   restates it); a C callee with `owns(*p)` cannot write the member through a cast or `memset` the object.

**Not run:** any loop over such a type; arrays of structures under atoms, ranges, globals; `static` local; C++; the list node in Silicon.
**Counsel calls:** none. **Files changed:** the one `.inc`; under `$S` only otherwise. **Processes:** none left.
