# edg-backend-C, report 1: part 1, record 0084 C7 (question 2026)

Built: `S/drafts/c7.diff` (HEAD 9fd3af1a70 + diff, `src/backend/encode.cpp` only), binaries `S/frozen/dev4` against the fork snapshot
`ac0827d3f8` (kw2-snap-1). The diff does not compile against the old pin (it reads `sizeof_info.is_written_type`).

What it does: `agreed_type` (positive, by node kind) and its helpers; hooked into the last gate at `enk_sizeof`/`alignof`/`datasizeof`, typerefs
(by a list of kinds, judged at every use), deduced variables, `decltype(auto)` returns, each declaration at its own position. The record's
and the coordinator's later points are in: `__extension__`, `?:` arms before conversions and GNU `a ?: b`, qualifiers in C (`cerastes_old`'s casts
exempt), enumerations in C, the three over-refusals, wide strings, `__underlying_type` over a verified enumeration only, C++ callees only from
program files (a vlibc shim counts as verified: `std::abs` went through).

Evidence (no prover): the 1230 verified tests naming sizeof/typeof/auto/... give no C7 refusal on dev4 (one needs its runner's include path);
2668 other such tests on dev2: one line, `reject_sizeof_qualified_member_wrong.cpp`, same category as expected; all files of `S/drafts/c7/tests/`
give their lines on dev4; auditE q4-q7, q9, `p4.c`, `cbound/c.c`, `orch/ext`, `orch/underlying` refused (c verified). Lost-operand contexts: every
block-scope enumeration or structure is refused by older rules (decisions 0018, 0043) first.

Choices to know:
- In C a string that is not the whole operand of `sizeof` and has `char` elements must be program text (literal_is_program_text): a `u8` one leaves
  no other sign. So `__typeof__(*__FILE__)` and a `#x` string there are refused too (over-refusal).
- `typeof_unqual` over a qualified operand is refused (record).

Now `S/frozen/dev7` (dev4 plus: `__alignof__`/`sizeof` of a function type or `void` written as a type refused); verified scan clean.
Now `S/frozen/dev9`: Audit T's B1 (one typeref passed, the cast's own `__typeof__` of the call's very argument, by the written token
position; `&*p` is written `p`), B2 (a statement expression's block declares only int/float variables written as such, no other declaration or
block), B3 (dev7), B4 (`_Atomic` type operands). Probes of Audit T refused.
Not run: run_tests.py, the proof (waits for your baseline), lint, docs, Silicon.
