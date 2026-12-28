# Cold read 2 of S18's plan (Opus), on the repaired lists

Kept from the planning of S18 (2026-12-25); the agent's final report, unedited.

All of this is by reading; nothing was run. W is the s14 worktree.

## Verdict on the five faults

- **B1:** closed within one header, open across two (Blocking 1).
- **B2:** open (Blocking 2).
- **B3:** open (Blocking 3).
- **B4:** closed. For a protected macro invoked in h.h, `seq` is the invocation in h.h (basics.h 907), so nothing hides behind `cerastes_old`, `NULL` or `offsetof`.
- **B5:** repaired, but U5's list is not complete (Should fix 1).

## Blocking

**1. H4: "above the last `#include` … through which *that header* is reached" misses a name held in another header's macro body.** All files here include h1.h, then h2.h.
- h1.h: `#define HAS_QUIET defined(QUIET)`. h2.h: its only contract inside `#if !HAS_QUIET`. a.c writes `#define QUIET` between the two includes.
  - The token `QUIET` stands only in h1.h, whose include is above the directive.
  - `defined` leaves no record, and 0011 item 4 (h) accepts this form.
- The same without `#if`. h1.h: `enum { LIMIT = 4 };`, `#define LIMIT 3`, `#define API CERASTES_ENSURES(r, r == LIMIT)`. h2.h: `int cap(void) API;`. a.c writes `#undef LIMIT` between them and gets 4; b.c gets 3.
- Two more forms escape both nets:
  - `#undef` or `pop_macro` of a header's macro whose name h2.h pastes (`CAT(LIM, IT)`). Net (a) needs the `#define` in the primary file, and (b) needs the token.
  - `#pragma push_macro("N")` in a.c, popped by h2.h. A push is not "sets".

*Change H4:*
- "sets" also covers `push_macro`.
- An identifier in a `#define` line of a user header is judged against the last `#include` of **any** user header.
- An `#undef`, push or pop above that line, of a macro that a user header defines, is refused by itself.
- In (a), the own start and the root's start are each judged against their own header; either one refuses.

**2. H1 and H2: ownership atoms that nobody writes as an atom.**
- **The bare marker.** h.h: `struct box; void put(struct box *b CERASTES_OWNING);`. This means `p == NULL || owns(*p)` (annotations.adoc 436).
  - a.c defines `struct box { int a; int b; }` and `put` writes `b->b`. b.c defines `struct box { int a; }` and checks that `arr[1].a` is unchanged after `put(&arr[0])`.
  - Item 1 lists only the `owning(N)` count, and `reject_private_names_in_counts` says "a marker without an argument names nothing".
- **An owning member.** `struct handle { struct box *b CERASTES_OWNING; };` in the header, with `cerastes_owns_block(h)`. The atom adds the member's block and what it owns "to any depth" (memory.adoc 2745 to 2752). Item 3 judges the member's type by item 2, where a plain pointer "asks nothing".

*Change item 2:* "…to an ownership atom, a range atom, a predicate, **or an `owning` marker with or without a count; the pointee of an `owning` member reached from such an atom counts as passed to one**". Add both as must-fail tests.

**3. H2's C++ lookup bullet: three other ways the `.c` file chooses the entity.** In each, every entity is defined in a header.
- **A type alias as qualifier.** a.cpp: `using cfg = v1_traits;`. Header: `r == cfg::lim`. The walk sees `v1_traits::lim`. The IL drops the qualifier: `DEFAULT_RECORD_FORM_OF_NAME_REFERENCE` is FALSE here (host_envir.h 1302).
- **A wrapped include.** `namespace v1 { #include "h2.h" }` against `namespace v2 { … }`, with `extern "C" int cap() CERASTES_ENSURES(r, r == lim);`. A header included inside a function body is the same case, and "at namespace scope" also misses a using-directive there.
- **An inline namespace.** `inline namespace v1 {}` above a header that opens `v1` and `v2`. EDG records it in `using_directives` with `inline_namespace` set, but the bullet does not name it.

*Change:*
- Add "a type alias, an inline namespace, `using enum`".
- Require that a user header holding a contract is included at file scope (`extern "C"` apart).
- For type aliases, refuse one written above the include whose name is a token of a user header.
- Otherwise move the form to "Not built" and out of item 5's claim.

## Should fix

1. **U5's list reads as closed, and "No read" is too strong.** A later read through a form item 18 does not open also relied on the opening: `cur->value` with a global `cur == n->next`, `(*pp)->value`, `(c ? n->next : m)->value`. State the principle and say "among them". Pin one.
2. **U2 and U3 disagree for `if` and `switch`.** U3's extent counts whole VIR statements, so it covers the source `If` with its branches; U2 excludes them. The checker cannot tell a source `If` from one the reader's lowering made. `if (have && n->next->value > 0) { have = 0; }` would then be a checker error. Carry a flag: "the last statement counts by its expression only". Add this program as a must-verify.
3. **Header contract macros used in the `.c` file.**
   - Names in the macro body have `orig_seq` in the header, so a `using namespace std;` *below* the includes is refused when such a macro names a header constant. That contradicts the Context's way out. The lookup bullet should use `seq` only.
   - With `#define OWNED(p) CERASTES_REQUIRES(cerastes_owns_block(p))` over the `.c` file's own structure, item 2 does not say whose text decides. Say: "a type is judged where the argument's own text stands; the binder, atoms and operators do not count". Add a must-verify.
4. **H4 (b): `pp_identifiers` gives skipped groups, but not all the rest.**
   - It also returns the contents of character literals and raw strings (pp_scan.h), so "literals apart" is false: `'N'` in a header beside `#define N` is refused.
   - It returns no name for a well-formed `pop_macro`, and no line for an ordinary `#include`. T-H3 should expect new scan code.
5. **Namespace aliases are not in the two lists.** They are `a_namespace` entries with `is_namespace_alias`. Unnamed namespaces are in `using_directives` as `compiler_generated` and should be skipped.
6. **Parameters the contract does not name.** `int f(byte_t x) CERASTES_ENSURES(r, r <= 255)` passes with a per-file `byte_t`. Judge the whole signature.

## Notes

- **(b)** `#define HDR "h.h"` with `#include HDR` is covered; `__has_include` is refused already. `API_ENSURES` invoked in the `.c` file after a later `#define N 3` is that file's own contract, so accepting it is right.
- **Section 3:** beyond Should fix 2 and 3, I found no must-verify that the rule refuses. "Pasted" in the must-fail list tests only a macro defined in the `.c` file.
- **Explicit specializations** written in the `.c` file are not in item 2 or T-H2.
- **Audit order:** coherent with `orchestrator.md`. Session 1 makes two Fable calls (advisor, Audit H), and Commit 1 has its own audit before it lands.
