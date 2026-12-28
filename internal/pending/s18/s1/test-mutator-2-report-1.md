# test-mutator-2 report 1 (S18 session 1, briefing 2, steps 1 to 3), 2026-12-27

All paths below are under `W/build/s18/s1/` (W = `.claude/worktrees/s18`). Binary: `frozen/base/cerastes`. Nothing in
`W/tests/` or `W/doc/`. Counsel calls: none.

## Outcome
- Step 1 done: `test-mutator/gen.py` changed, drafts regenerated.
- Step 2 done: page examples drafted and run. **`check_doc_examples.py` does not take a header under `examples/`.**
- Step 3 done: 17 rejected and 8 verified drafts of Commit 2, with pairs. All verify on the base today.
- Not run: step 4 (no H1 build), `run_tests.py` on any draft (none is in `tests/`), `run_contracts.py`, `check_doc_examples.py --html`.

## Decisions needed
1. **Page headers.** [R] A header under `doc/.../examples/` gives 6 problems: "not a test or a golden file: examples/
   holds tests only" (one for each of 4 headers) and, for the tagged include of `cap.h`, "is not a test file ... so it
   would never run" plus "a c block may include only example$<file ending in .c, .cpp, .vpr>". `run_tests.py
   --check-headers` does take them (76 of 76 ok). Layout `page/b` passes the checker (0 problems): the examples include
   headers that H1's and H2's tests already include, by the relative path `system_route_fixed.c` uses. Cost: the page
   cannot show a header's text (say the contract in inline code, and drop the `cap.h` block of `orch/page-h1.adoc`), and
   the include lines show `own_text_*` names. The other way is a checker change (scripts, not mine).
   Recommended: layout b now.
2. **An `owning` member that no atom covers** (header: `struct handle { struct widget *in CERASTES_OWNING; };`, the .c
   file defines `widget`, no contract owns a `handle`). Item 27's first sentence refuses it ("a member that is one and
   is not `owning`"); its bullet ("a member that such an atom covers") and "Where it looks ... that a contract of the
   unit reaches" accept it. [R] both texts in record 0076. I wrote no test (the draft I had is
   `test-mutator-2/probes/own_text_structure_uncovered_member.{c,h}`; it verifies on the base). Recommended: follow the
   two narrower sentences (accept), fix the first one's wording, then add that draft as must-verify.

## Step 1
- One report for each line: `include_in_{namespace,extern_c,function}` and `data_include` now expect only the first live
  text line; `x_macro` expects the `#define`'s line and `enum color {` (L6, L7); `self_include.c` unchanged.
- `macro_over_two_headers`: now one line, the first include (L4). [I] By the record's text the invocation that starts in
  the first header ends in the second (N2 ii refuses the first include), and the `3` is an argument of it, so no token
  of the .c file should stand in the output. The first build decides.
- [R] `headers_check.py` after the change: 71 tests, 0 problems, 0 orphan headers.

## Step 2: page examples (`test-mutator-2/page/{a,b}/`, generator `gen3.py`)
| example | base [R] | H rule expects |
|---|---|---|
| `includes_first_rejected.c` (`#define N 3`, a typedef, then the include) | verified, both modes | two errors, one per line |
| `includes_first_fixed.c` (a small header holds the `#define`) | verified, both modes | verified |
| `structure_in_c_file_rejected.c` (c23) | verified | one error at `struct ... {` (H2) |
| `structure_in_private_header.c` (c23) | verified | verified |

## Step 3: Commit 2 drafts (`test-mutator-2/drafts/tests/memory/`, generator `gen2.py`, names `own_text_structure_*`)
Every rejected draft verifies on the base in each of its modes [R] (`out/r5/`; `member_own_contract` run separately).
`b` is in `pairs/negative/`; it verifies on the base, and `a`+`b` were linked with gcc/g++ (`link.sh`, `link.out`).

| form (rejected, one line: the definition) | line | modes | `b` | linked: plain / ASan |
|---|---|---|---|---|
| `block` (`cerastes_owns_block`) | L7 | both | verified | exit 0 / exit 1 heap-buffer-overflow |
| `range` (`cerastes_owns_range`) | L6 | both | verified | **exit 1** (a proved `check` is false) / 1 |
| `reads` (`cerastes_reads(*w)`) | L8 | c23 | verified | 0 / exit 1 stack-buffer-overflow |
| `typedef` (`typedef struct widget widget_t;`, `owns`) | L8 | c23 | verified | exit 1 / 1 |
| `owning_param` (bare marker) | L7 | both | verified | exit 1 / 1 |
| `owning_count_param` (`CERASTES_OWNING_N(n)`) | L7 | both | verified | exit 1 / 1 |
| `owning_result` (bare marker) | L7 | both | verified | 0 / exit 1 heap-buffer-overflow |
| `member` (pointee of an `owning` member, `owns(*h)`) | L7 | both | verified | 0 / exit 1 heap-buffer-overflow |
| `member_deep` (two levels) | L6 | both | verified | 0 / exit 1 heap-buffer-overflow |
| `contract_type` | L7 | both | verified | 0 / exit 1 heap-buffer-overflow |
| `class.cpp` (`cerastes_owns_block`) | L6 | c++20 | verified | 0 / exit 1 heap-buffer-overflow |
| `array` (`extern int t[];`, `cerastes_owns(t)`) | L7 | both | verified, **not linkable** | "first defined here" |
| `live` (`cerastes_live`) | L7 | both | none | |
| `predicate` (header contract) | L6 | both | none | |
| `predicate_body` (the .c file's contract reaches the header's body) | L7 | both | none | |
| `predicate_member` (body owns it through `w->in`) | L6 | both | none | |
| `member_own_contract` (header's `owning` member, the .c file's `owns(*h)`) | L6 | both | none | |

The old 1730 form is the predecessor's `contract_incomplete_in_header_defined_here.c` (L7); [R] `orch/p1730` relinked:
exit 1.

**Why some have no linked pair** [R: `probes/`, the outputs of `out/`]: an array, because a unit verifies only a global
that it defines ("a global variable defined in another translation unit (M8)") and two definitions do not link; the
predicates, because an instance in the contract of a function without a body is refused (M8), so no caller file exists;
`live`, because no memory is touched through it (record item 30 calls it wider than the hole needs);
`member_own_contract`, because the contract is the .c file's own.

**Must-verify** (verified on the base; native `-Wall -Wextra -Werror` clean under gcc and clang, 26 compiles):
`opaque` (header contracts compare; the .c file passes on), `private`, `extern_scalar`, `owned_macro`, `own_contract`
(`cerastes_old`, `cerastes_whole`, `cerastes_seq` over its own typedef and structures, and a user header included, so
that the rule runs), `plain_member` (not `owning`), `callback_header`, `callback_own`.
[R] `headers_check.py`: 25 tests, 0 problems, 0 orphan headers (`twin:` lines name each positive once).

**Forms not written, because the base refuses them already** [R]:
| form | base's refusal |
|---|---|
| union | `unsupported_declaration` (a union: effective types, M8) |
| `owning(N)` on a result | "`cerastes::owning` with an argument on a function" (M8); `owning(n)` there also fails as "`n` is undefined" |
| explicit specialization; a header's template | `unsupported_declaration` (templates, M5) |
| a structure held by value through a header's template argument | EDG "incomplete type is not allowed" at the header's atom; no other way found |
| a predicate body with `cerastes_owns(*w)` over the incomplete structure | EDG "incomplete type is not allowed" (hence `owns_block` in my bodies) |
| `orch/probes/m4.h` as written | `cerastes-predicate` (the body's shape) |

**The survey** [R] (`survey.py`: the 39 verified and `error` files of `il-analyst/userinc_ve.list`, preprocessed with
gcc so that macros are expanded): only `contract_incomplete_in_header.c` and its `_requires` twin have a user header's
tag that the .c file completes; no unsized `extern` array; no `template` in any of those headers. Same as T-H1.

## To copy into `tests/` with Commit 2
`drafts/tests/memory/{own_text_structure_*, negative/own_text_structure_*, headers/own_text_structure_*}` from
`test-mutator-2/`, and the predecessor's memory drafts (his report 1, "To copy into tests/").
