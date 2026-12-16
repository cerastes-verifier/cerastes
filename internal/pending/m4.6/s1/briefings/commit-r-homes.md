# Commit R (the plan's Flip F1): every text that names M4.6 for a form this row does not build names its real home

String-only. A message, a comment, a page sentence or a test comment that says a form is "M4.6's" (or "comes with
M4.6", "home M4.6") **for a form M4.6 does not build** is reworded to name where it now lives. A text that names M4.6
for a form this row **does** build keeps "M4.6" (a later part of this row lifts it, and until then the message names
the row). Nothing else in the line changes; **no line is added or removed** (line numbers of every test and every C
position stay as they are); no `expect:` line is touched. The list: `grep -rn 'M4\.6' src/ scripts/ doc/ include/
tests/` at `b646f329` (42 lines outside `tests/`, 46 files under `tests/`). The homes were settled at the planning
(the plan's §1, "Not built"; `internal/notes/s15.md`; `internal/notes/m8.md`, "Added by the planning of M4.6").

**What M4.6 builds (these keep "M4.6"):** character arrays, ranges, pointer arithmetic, quantifiers (item 1); an
array initialized from a string literal, local, global, `static` local (item 2); a string literal as an argument, a
pointer local's value, subscripted, compared with null (items 8, 10), including the decay of a literal to a pointer
and a literal in a contract read; `const` arrays of integers and characters that are a local, a global or a
`static` local (item 11); a counted heap block of characters (`malloc(n * sizeof(char))`, `malloc(n)`, `calloc(n,
1)`; item 16) and a character element of a counted block (`selftest_cases46.inc:125`, `check.cpp:3703`'s character
case, `test_lint_viper.py:21037`); `main(int argc, char **argv)` (`check.cpp:1270`); vlibc's verified
implementations (`vlibc_contracts.py:23`, `:663`).

| What the text is about | Real home | How to say it |
|---|---|---|
| a `const` structure object: local, global, by value as a parameter or result, `static const` structure | **S15** | "… (`const` objects: S15)" |
| a `const` member; a `const` array member | **S15** | as above |
| a `const` array of structures, of pointers or of rows; a qualified row parameter (`const int (*a)[3]`, ruling 352) | **S15** | as above |
| a `const`-qualified compound literal (array or structure) and its address | **S15** | as above |
| the address of a `const` object (`&K` of a `const` global, in code or as an initializer) | **S15** | as above |
| a `static const` or `static constexpr` **scalar** local | **S15**; a `static const` **array** local is M4.6 (item 11) | where one message covers both: "(a `const` array: M4.6; other `const` objects: S15)" |
| an allocation converted to a pointer to `const`; `free` of a pointer to `const` | **S15** | as above |
| `sizeof("abc")` | **S15** | "(`sizeof` of a string literal: S15)" |
| an array compound literal initialized from a string literal (`(char[]){"abc"}`) | **M8** (not in the plan's §1: a deviation, listed) | "(M8)" |
| an array compound literal used as anything but its decay (`sizeof`, a copy, a pointer to the array) | **M8** (the `const` part of that text: S15) | "M8" (or "M8; `const`: S15" if the text names `const`) |
| the address of a string literal (`&"abc"`, a pointer to an array) | **M8**, unless the site also refuses a form item 10 builds (a literal as a pointer value): then the text keeps M4.6 for that form | the edg-backend reads the site and proposes |
| a string payload of an owning node (`CERASTES_OWNING char *name`; a counted block of characters as a payload; `memory.adoc:2672`) | **M8** (the owner, 2026-12-14: a string inside a structure stays refused) | "(a string: M8)" |
| a character, `bool`, an enumeration, a floating or pointer element of a counted block (`check.cpp:3703`) | character: **M4.6**; `bool`, enumeration, pointer: as the text says today (M4.8); floating: M8 | keep M4.6 for the character only |

Owners: `src/backend/encode.cpp` the edg-backend; `tests/` and `doc/modules/ROOT/examples/` the test-mutator;
`doc/modules/ROOT/pages/` the orchestrator. **No change** in `src/vir/check.cpp` (`:1270` the entry, `:3703` "a
character … : M4.6, M4.8": the character is Part H's), `src/viper/selftest_cases46.inc:125` (a character element:
Part H), `scripts/vlibc_contracts.py` (Part V) and `scripts/test_lint_viper.py:21037` (Part H): each names M4.6 for
a form this row builds. **If a line's subject is not in this table or the list of what M4.6 builds,
stop and report it** (a home the table misses is the orchestrator's to decide).

**Proof** (the edg-backend runs it once all owners are done, on one build, with every build held):
`scripts/rejections.py build/m4.6/s1/commit-r/rejections.txt --base build/m4.6/s1/base/rejections.txt --bin-dir
<frozen R bin>` (tag and line: no difference allowed), then `python3 internal/pending/m4.5f5/s4/tools/rejtexts.py
build/m4.6/s1/commit-r/rej-out <frozen R bin> -j 4` and a diff against `build/m4.6/s1/base/rej-out`: every differing
line is one of the reworded message texts, listed; the byte-identical regeneration (`scripts/regen_vpr.py --out
build/m4.6/s1/commit-r/vpr` then `scripts/vprdiff.py` against the base: no difference; a message text is not in the
Viper); the VIR self-test unchanged; `scripts/format.sh --check`; `grep -rn 'M4\.6' src/ scripts/ doc/ tests/`
returns only lines whose form this row builds.
