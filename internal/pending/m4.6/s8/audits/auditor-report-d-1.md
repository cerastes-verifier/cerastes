# auditor-d report 1 (M4.6 session 8, Audit D: the row's pages and the chapter "Strings"), saved by the orchestrator

(From the auditor's hand-back; it could not write files.)

**Verdict: BLOCKING by the briefing's definition ("accepted ... when the record says otherwise"); all three fail
closed (a user gets a rejection, never a wrong proof); no statement calls a wrong program verified. If blocking means
soundness only: PASS WITH SHOULD-FIX.**

Blocking (acceptance overclaims, fail closed):
- B1 memory.adoc:1777: a `const` global/`static` array "passed ... for a range that is read" with memcpy's source as the
  page's example; record 0075 item 11 (g): a `const` array as memcpy's source is refused (byte_range); pin
  tests/memory/negative/const_array_reject_memcpy_source.c.
- B2 annotations.adoc:1551: the count example `cerastes_reads_range(s, cerastes_strlen(s) + 1)` on the same `s`; item 3:
  one atom per parameter; pin tests/memory/negative/str_reject_atom_and_range.c.
- B3 memory.adoc:2119-2122: "result converted at once to T * (or assigned to one) ... may pass it ... as a string";
  item 16 (e): a pointer assigned the allocation after its declaration is not a string root; the callee's character
  type must be the block's; pin tests/memory/negative/heap_char_reject_string_assigned.c.
Not determined (settled by the orchestrator's probe build/m4.6/s8/orch-d/gbuf.c: a global and a static char array to
memset are refused, byte_range): N1 verifying.adoc:305-307 listed only other pointee types as refused.
Should fix: S1 anchors lost ([#sequences] in annotations.adoc and [#results] in memory.adoc now sit on the new
sections: 3 in-page and 11 cross-page links broken; no check catches it); S2 two older sentences now false
(memory.adoc:1373 "const arrays" not supported; :1725 "A static const local is not supported yet"); S3 record limits on
no page (literals in predicates/lemmas/quantifiers, lend-and-hold of one literal; const array element kinds and
positions; atom forms as built; malloc(w*h), malloc(strlen(s)+1), calloc forms; main's ensures/measure; __func__,
raw literals, ("abc"), more macros; S15's owns/free of const); S4 strcmp's performance limit (question 617) on no page;
S5 tutorial/strings_library.c slow (155.7 s c23 under 4-way load); S6 new message texts (owned atom's postcondition
texts, string-call precondition/out-of-bounds/permission texts) on no page; S7 "the caller holds what it held before"
only when the ensures gives the atom back; S8 <<heap-char-buffers>> renders as "[heap-char-buffers]".
Notes: tag written `string` and `cerastes-string`; memset given as needing a check while heap_char_memset_string.c
verifies with none ("an interior cell" exact); "(line N)" without "of the whole file" at three places; "list each"
points at the wrong pages for <string.h>/argv; the caller after() is outside the upcase tag; unqualified strlen after
`using namespace cerastes` with <string.h> may name the library's function [I]; "each rejected" of items that are
verification errors (a changed length; a literal read back).
Reproduced: both doc checks OK; frozen/a sha OK; console blocks equal the raw outputs; quoted texts match lower.cpp and
the run; tutorial line numbers and claims match; the contract table against item 14 and the shim (requires and helper
bodies read; ensures tails relied on the record); the macOS paragraph consistent; no future feature described.
Not reproduced: the auditor's two verify probes (setsid detached them; no output captured).
