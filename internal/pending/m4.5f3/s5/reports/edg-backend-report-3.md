# edg-backend report 3 (M4.5f3 session 5: R10, a lemma is written `CERASTES_LEMMA(...)`)

Written 2026-12-15 about 03:00 UTC. Nothing of mine is running. Not committed.

**Outcome: built, all five proofs hold.** Files I changed: `src/backend/annotation_checks.cpp` (+92 lines, formatted with the pinned clang-format; `scripts/format.sh --check`: "124 files conform") and `internal/encoding.md` (the bullet "The lemma macro's anchor" gained the R10 paragraph). No `tests/` touched by me (the test-mutator edited tests/ while my proofs ran: noted below).

## Diff summary [R]
`annotation_checks.cpp`, before `compute_lemma_refusals`: `struct HeaderMacroRange`, `header_macro_range(name)` (the macro record of `il_header.macros` named `name`, not undef/predefined/command-line, directive in `real_cerastes_header()`; exactly one, else `found` false), `origin_in(pos, range)` (the position's ORIGINAL (`orig_seq`, `orig_column`) lies in the range; false for orig 0 or orig = position, i.e. a token outside any macro), `kLemmaSpellingText`, `lemma_written_with_macro(r)` (the routine's ghost attribute's origin is in the `CERASTES_LEMMA` range, and a static assertion of the primary scope's source sequence has the attribute's (seq, column) with its origin in the `CERASTES_LEMMA_ANCHOR_` range; a missing record refuses). In `compute_lemma_refusals`, after R1 and before the linkage-block rule: `if (!lemma_written_with_macro(r)) out.push_back({at, kLemmaSpellingText});`. Tag `ghost`, at the lemma's position (the routine's, as R1 to R9). No encoder, VIR, Viper or map change.

## The message, verbatim
> a lemma that is not written `CERASTES_LEMMA(...)` (its expansion puts a static assertion, the anchor, before the lemma, so that a token written before it binds to the same declaration for every compiler: the raw `[[cerastes::ghost(...)]];`, a file-scope `CERASTES_GHOST(...);` and a hand-written anchor have no such assertion: record 0074 item 13)

(printed as `error #cerastes-ghost: ...` at the lemma's line; no " (record 0074 item 16)" tail: I pushed the refusal directly.)

## Measured twins (`cerastes verify X --cerastes_verify_selftest=silicon_timeout` on frozen/a; probe files in `edg-backend/p/`) [R]
Refused with the new text: raw (`t1.c`, `t1.cpp`), `CERASTES_GHOST(G);` at file scope (`t2.c`, `t2.cpp`), hand `static_assert` plus attribute plain / `__extension__` / `extern "C"` / `[[deprecated]]` (`t3.c`, `t3.cpp`, `t3b.cpp`, `t3c.cpp`, `t3d.c`), hand `CERASTES_LEMMA_ANCHOR_ [[...]];` (`t4.c`, `t4.cpp`), `#define static_assert(c, m) int zz; static_assert(c, m)` in C (`s3.c`) AND C++20 (`s3.cpp`), and `#define static_assert(c, m) [[deprecated]] static_assert(c, m)` in C++20 (`s6.cpp`).
Accepted (reach Silicon): `CERASTES_LEMMA` direct in C and C++ (`t0.c`, `t0.cpp`), with `[[deprecated]]` (`c8.c`) and `extern "C"` (`c9.cpp`), the wrappers `L` (`t5.c`), `W` (`t6.c`), `ID(...)` (`s4.c`), `L` with an `__attribute__((constructor))` inside it (`s2.c`), and **`#define true 1` before `CERASTES_LEMMA(G)` in C++20 (`s5.cpp`)**.
**Argument for `#define true` (and why the `static_assert` redefinitions were refused though they would be as safe):** the user's macro text is the same for every compiler; the header's anchor is `static_assert(true, ...)`, so natively it expands to `static_assert(1, "cerastes lemma");` and under cerastes to the same tokens followed by the attribute. The tokens before the attribute are identical in both readings, and any prefix written before `CERASTES_LEMMA(` binds to the first declaration of that expansion in both. The condition is not the bare literal `true` any more, so decision 0024's re-check applies to it (a `1` is an extra `assert (1 != 0) == true`, harmless). A `true` that expands to something that is not a constant (`0`, a name) is a front-end error natively and under cerastes alike. The assertion's origin stays in the anchor's range (the `static_assert` token), so condition (ii) holds. A `static_assert` redefinition moves the assertion's origin to the user's define and is refused: conservative, never accepted wrongly.

## Frozen binaries `build/m4.5f3/s5/frozen/a/` (sha256) [R]
- cerastes `09b13dfa993f7f144e89190814c070dabba6ef1bbaf68bf65037118f3492c37e`
- cerastes-fe `bd814b6076e8aa47f5d4088c1bcfe285386c1e9a895fd4f8d2c02e9e0affebe6`
- cerastes-vir-selftest `c69ccce5c9e2956710f5a307d1b71707d79f5b4dcf1da94fc17e2e98fda0766b` (same hash as base)
- cerastes-fe.sh `27c23220c2b017ddc9b481dd17423dd78a8ffcd55184d854f2252c7b442dc91d`
Build: `flock build/m4.5f3/build.lock cmake --build build/cmake` (ninja again "premature end of file; recovering": the damaged log, a rebuild each time), no compiler warning.

## Proofs against `build/m4.5f3/s5/base` (outputs in `build/m4.5f3/s5/a/`; `-j 6`)
1. **regen_vpr + vprdiff:** 10541 expected, 10533 written, 8 missing (92 s). `vprdiff.py base/vpr a/vpr --allow edg-backend/allow4.txt`: 10533 identical, 8 differences all allowed (the four files, both modes, "only in base"), 0 unexpected, exit 0. The four: `tests/annotations/lemma_raw_spelling.c`, `lemma_file_scope_ghost.c`, `negative/lemma_raw_spelling_wrong_ensures.c`, `negative/lemma_file_scope_ghost_wrong_ensures.c`.
2. **VIR self-test:** 4441 lowering, 1162 rejection, 0 problems; `diff -r base/selftest a/selftest` empty (identical).
3. **rejections.py --base:** 3908 runs (base 3889), 5986 lines (base 5967). DIFFERS only by 19 added runs (11 test files: the four re-expected `negative/` twins and the test-mutator's new `negative/lemma_reject_unanchored_*` files, which appeared in `tests/` while I ran): no base row changed or removed. **rejtexts.py:** 3908 files, every run exit 2; against `base/rej-out` with the first line (the bin dir) ignored: 0 files differ, 0 only in base, 19 only in a (the same added runs).
4. **cmpwalk.py compare:** 7539 files, 6 differ, 17 added. The 4 lemma tests differ only by +1 line in their reported positions (the test-mutator edited their headers: exit code 2 as before, the walk always refuses ghost code); the other 2 (`tests/edg-smoke/libcxx_headers.cpp`, `libcxx_headers_cerastes_fe.cpp`) were TIMEOUT under the load of other agents' runs; re-run singly the output of frozen/base and frozen/a is byte-identical (md5 equal, rc 0, 21 to 46 s).
5. **`scripts/format.sh --check`:** 124 files conform, exit 0.
Not run: `scripts/check.sh`, `run_tests.py`, Silicon (the regeneration hook only).
