# edg-backend-b report 1 (M4.6 s2 Part B, section 1 of the briefing)

**Outcome:** `build/m4.6/s2/part-b-encoder.md` is written (spellings, six name lists, new tag `string`, every refusal of
items 3, 4 and 6 with id, line, text and home, the identification of each item-6 shape, the evaluation-order guarantee,
and N1 to N7 for the il-analyst's `part-b-vir.md`). No file under `src/` or `include/` was touched; no process started.
Scratch: `build/m4.6/s2/edg-backend-b/p1.c` (one probe, below).

Key findings [R unless marked]:
1. **Soundness does not rest on the encoder's identification** (section 0): the callee's atom rows (and `str_fz`'s own
   precondition) are checked at the call with whatever ghost is supplied, so a wrong shape can only fail a correct
   program. The il-analyst's lowering must exhale every row at every call and assume nothing about the ghost; that is the
   first thing for Audit B. I hand over shapes and roots, never a ghost expression, never an index.
2. **Identification is on the VIR argument** (`Local` param copy; `ElemAddr(Local ...)`; `ElemAddr(AddrOf|GlobalAddr, ...)`
   of an array; `Local q` with a recorded root), as `strict_init_arguments` reads arguments, so C and C++ look alike. The one
   IL-level test is the string literal (a `ck_string` or a `ck_address` `abk_constant` to one), tested before `expr()`.
3. **Do not add `string`/`strlen` to `is_spec_name`** (`annotation_checks.cpp`): `dependent_spec_callee`/`body_on_expr` would
   make an unqualified `strlen(p)` in a C++ template body a "spec call in code". Only `owns_string` goes there.
4. Mismatched character types never reach a call: probe `build/cerastes verify build/m4.6/s2/edg-backend-b/p1.c` (an
   `unsigned char[4]` to a `const char *` parameter) gives EDG error #167.
5. A `const` array and a counted `char` heap block never reach a call in Part B (refused at their declarations, F3/F4);
   Part C and Part H must add their call cases and the shape test must then exclude read-only blocks by an explicit flag.

Needs an orchestrator answer (defaults in the file's section 5; none blocks reading the VIR file):
- D1 string atom under a guard: refused (not in the record). D2 `cerastes_strlen` as an element index / atom offset / pure
  application argument: refused; the last is Part V's (item 14), the first is the natural spelling of the hints. Q1: build in Part V?
- D3 string atom beside another atom or a marker: refused. D5 walking-copy (iv) refused, never-assigned (iv) built.
- Q3 a `requires` string atom with no `ensures` partner: accepted.

Waiting for: `part-b-vir.md` (N1 to N7) and the orchestrator's "Commit 1 is cut". Nothing is built.
