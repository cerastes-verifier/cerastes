# M4.5f1 planning survey: VeriFast's cell.c, the ports' format, design material, the pages (2026-12-05)

A read-only survey by an Explore or Plan agent of the planning session of M4.5f1, saved verbatim (the agent's final report). Claims tagged [read] were read by the agent at the cited lines; [inferred] ones were not run.

I found everything except two files: `internal/differential.md` has never been created, and the old port inventory (`build/m4.5a/ports.md`) has been deleted. Details are under 1 and 2.

## 1. VeriFast `cell.c`

**Location:** `/home/mborland/Documents/verifast/examples/cell.c` (VeriFast checkout on branch `generic2` at `0fb63506`, 87 lines). There is no other copy on the machine and none in the repo.

```c
 1 #include "stdlib.h"
 3 struct cell {
 4   int x;
 5 };
 7 /*@
 8 predicate cell(struct cell* c, int v) =
 9   c->x |-> v &*& malloc_block_cell(c);
10 @*/
12 struct cell* create_cell()
13   //@ requires true;
14   //@ ensures cell(result, 0);
15 {
16   struct cell* c = malloc(sizeof(struct cell));
17   if(c == 0) abort();
18   c->x = 0;
19   //@ close cell(c, 0);
20   return c;
21 }
23 void cell_set(struct cell* c, int v)
24   //@ requires cell(c, _);
25   //@ ensures cell(c, v);
26 {
27   //@ open cell(c, _);
28   c->x = v;
29   //@ close cell(c, v);
30 }
32 void cell_inc(struct cell* c, int v)
33   //@ requires cell(c, ?x);
34   //@ ensures cell(c, x + v);
35 {
36   //@ open cell(c, x);
37   c->x += v;
38   //@ close cell(c, x + v);
39 }
41 int cell_get(struct cell* c)
42   //@ requires cell(c, ?v);
43   //@ ensures cell(c, v) &*& result == v;
44 {
45   //@ open cell(c, v);
46   return c->x;
47   //@ close cell(c, v);
48 }
50 void cell_swap(struct cell* c1, struct cell* c2)
51   //@ requires cell(c1, ?v1) &*& cell(c2, ?v2);
52   //@ ensures cell(c1, v2) &*& cell(c2, v1);
53 {
54   int tmp1 = cell_get(c1);
55   int tmp2 = cell_get(c2);
56   cell_set(c1, tmp2);
57   cell_set(c2, tmp1);
58 }
60 void cell_dispose(struct cell* c)
61   //@ requires cell(c, _);
62   //@ ensures true;
63 {
64   //@ open cell(c, _);
65   free(c);
66 }
68 int main()
69   //@ requires true;
70   //@ ensures true;
71 {
72   struct cell* c1 = create_cell();
73   struct cell* c2 = create_cell();
75   cell_set(c1, 5);
76   cell_set(c2, 10);
78   cell_swap(c1, c2);
80   int tmp = cell_get(c1);
81   assert(tmp == 10);
83   cell_dispose(c1);
84   cell_dispose(c2);
86   return 0;
87 }
```
(Blank lines are omitted; the numbers are the file's own.)

**Features it uses.** No surviving document lists these, so I built this list from the source:
- **Predicate:** one, non-recursive, with two parameters (`:8-9`). Its body is a points-to plus `malloc_block_cell`, which corresponds to cerastes's `owns_block`.
- **`close`:** `:19`, `:29`, `:38`, `:47`. The one at `:47` comes after `return` and is dead code.
- **`open`:** `:27`, `:36`, `:45`, `:64`.
- **Pattern binders:** `?x`, `?v`, `?v1`, `?v2` at `:33`, `:42`, `:51`. The bound value is used in the `ensures` (`:34`, `:43`, `:52`) and in `open` (`:36`, `:45`).
- **Wildcard `_`:** `:24`, `:27`, `:61`, `:64`.
- **`result`:** `:14`, `:43`.
- **Other:** `malloc`, `abort`, `free`, and `assert` (`:81`).
- **Not used:** lemmas, fixpoints, `inductive` types, fractions, `leak`.
- **Possible overflow:** `cell_inc` computes `c->x += v` (`:37`) with no bound in the `requires`. No VeriFast `.mysh` or testsuite file names `cell.c`, so I can't tell whether it ran with `-disable_overflow_check`. The port will probably need a bound.

**What the notes say:**
- `internal/notes/m4.5.md:14`: "**The VeriFast port inventory** was `build/m4.5a/ports.md` in M4.5a's worktree (gitignored, and gone with it)". I confirmed the file is gone. Lines `:15-19` say "14 of the 22 files run VeriFast with `-disable_overflow_check`, so their ports need `requires` bounds; `functions.c`'s predicate families and constructors, consumed fractions, backward `goto` and `open_module` are M8 entries."
- `internal/notes/m4.5f.md:38-40`: "**M4.5f1 Predicates and pure functions.** Predicate bodies encoded (0011 item 4 lifted), `fold`/`unfold`, non-recursive predicates, pure functions over predicates; … Port: `cell.c`."
- `m4.5f.md:47`: M4.5f2 ports `stack.c`, `sum.c`, `popn.c`.
- `m4.5f.md:51-52`: M4.5f3 ports `reverse.c`, `sum_full.c`, `push_all.c`.
- `m4.5f.md:65-68`: `popn.c:105`, `push_all.c:94,142` and `reverse.c:132` need "a precondition ghost inside a loop invariant".
- `internal/pending/m4-replan/d-port-sources.md:6`: "| M4.5f1 | `examples/cell.c` (86) |".
- `d-port-sources.md:7-10`: stack, sum, popn (M4.5f2); reverse, `sum_full.c` "(140; an inductive type and fixpoints)", push_all (M4.5f3); byref and functions (M4.7).
- `internal/notes/consumer-audit-2026-12-04.md:24-25` lists the same homes. `:31`: "Every `malloc` in the ports allocates one object: `cell.c:16`".
- `plan.md:202`: "**M4.5f1 Predicates** | predicate bodies encoded (0011 item 4 lifted), `fold`/`unfold`, non-recursive predicates, `pure` functions over predicates; port `cell.c`; whether pointer arithmetic may stand in a `pure` body (question 451)".
- `plan.md:206`: M4.7 ports `byref.c` and `functions.c` "(without its predicate families)".

## 2. Existing ports and `differential.md`

There are 14 C ports in `tests/memory/verifast/`, plus must-fail twins in `tests/memory/negative/`. Three examples:
- **`tests/memory/verifast/account.c`**
  - Header: `// expect: verified`, `// expect: native-ok`, `// mode: c23, c++20`, then `:4` "Pre-registered from record 0047 items 4, 6, 7".
  - `:5`: "// Port of VeriFast's tutorial_solutions/account.c (~/Documents/verifast at 0fb63506) to cerastes (decision 0047, M4.5d2a)."
  - `:6` Adaptation, `:7` Left out, `:8` "Line map (this file : VeriFast's):  12 : 3   13 : 4 …".
- **`tests/memory/verifast/swap.c`**: the same three `expect`/`mode` lines. `:4`: "Port of VeriFast's examples/swap.c `swap` (L4-11; …)". Its Adaptation line maps `?x` binders to `cerastes_old`.
- **`tests/memory/verifast/malloc_block.c`**: the same header lines, then `:4` "Port of VeriFast's tutorial_solutions/malloc_block.c …".

Ports write contracts as macros (`CERASTES_REQUIRES` / `CERASTES_ENSURES`). Twins name the port in a `// Pins:` line, for example `negative/account_dispose_leak.c:4`.

**`internal/differential.md` does not exist.**
- `plan.md:56` lists it as "agreement table vs VeriFast (M5+)".
- `internal/pending/m4-replan/a-session-ledger.md:40`: "(it does not exist; M4.8)".
- It has no columns or rows yet. The only criterion written down is `internal/notes/m5.md:148`: "Agreement: the same verdict and, when both fail, the same failing lines".
- What does exist is `tests/differential/verifast/README.md`, a two-column table (`File | testsuite.mysh line`). Sample rows: "| `generic_body.cpp` | `verifast_both -c generic_body.cpp` |" and "| `integral_wrong_spec.cpp` | `verifast_both -c -allow_should_fail integral_wrong_spec.cpp` |".

## 3. Design material on predicates

**Decision 0006** (`internal/decisions/0006-annotation-language-v0.md`) is the actual grammar. Decision 0011 only defers to it.
- `:64`: "`fold(e)`, `unfold(e)` | `e`: unevaluated expression, a call to a `predicate` function | on a null statement".
- `:65`: "`predicate`, `pure` | none | on a function declaration, before the declaration (prefix) or after the parameter list".
- `:205-210`: "ordinary C++ functions, marked as specification functions … A `predicate` returns `bool`, cannot be `pure` as well, and has no `requires` or `ensures` (Viper predicates have no contracts). … Their bodies are C++ and may use the spec functions."
- Rejections, `:355-363`: a fold/unfold argument that is not a predicate call; a non-`bool` predicate; both markers on one function; a contract on a predicate; use from ordinary code.
- `:401`: `old` in a predicate body is rejected.

**`include/cerastes.h`:**
- `:62-65`: `CERASTES_FOLD(...) [[cerastes::fold(__VA_ARGS__)]]`, `CERASTES_UNFOLD(...)`, `CERASTES_PREDICATE [[cerastes::predicate]] inline`.
- `:80-83`: the same macros for other compilers (empty, or just `inline`).

**Decision 0011** (`internal/decisions/0011-verify-driver.md`):
- `:62-63`: "The bodies of `predicate` and `pure` functions are specification, not code: they are never executed (0006 item 8) and are not encoded in M3; their meaning comes with M4.5f."
- `:81-83`: "Calls of `pure` and `predicate` functions come with M4.5f".

**`internal/upstream/attribute-registration.md`, Appendix A.2.** Everything here is marked open unless noted.
- `:878`, pattern binders: "existential choice (`?x` matched against the footprint) has no obvious C++ form | **open design point for cerastes, not EDG**". This is what `cell.c:24,33,42,51,61` use.
- `:879`, fractions: "`[f]p` … | an extra spec-function argument | open". `cell.c` uses none.
- `:884`, input/output parameters: "`[[cerastes::predicate]]` function; the input/output split has no obvious C++ form | plan.md M4.5f (predicate); split is open".
- `:895`, open/close: "`[[cerastes::unfold(P(...))]]`, `[[cerastes::fold(P(...))]]` on a null statement | plan.md M2". This form is decided.
- `:886`: instance predicates, M7.
- `:885`: predicate families, open.
- `:929`: ghost declarations "accumulate (a predicate or lemma may be declared, then defined)".

**How a predicate instance is written today:** only as a plain call inside `requires`, as in `doc/modules/ROOT/examples/annotations/predicates.cpp:21-25` (`CERASTES_REQUIRES(in_range(lo, hi, v))`, `CERASTES_UNFOLD(in_range(lo, hi, v));`, `CERASTES_FOLD(in_range(lo, hi, w));`). The same shape is in `tests/annotations/statements/fold_unfold.cpp:13-17` (expect `golden`, `native-ok`). Neither body uses `owns`.

**Decision 0062** (`internal/decisions/0062-pure-functions.md`):
- `:116`: "a `predicate` (body, call, `fold`, `unfold`); a pure function over a predicate | M4.5f1".
- Further rows `:117-125` hand M4.5f1 measures with calls, `forall` inside a pure body, and pointer or structure results.

**Questions** (`internal/questions.md`):
- **227** is not in `questions.md`; the file points to the 0062 header for 224–286 (`:63`). The ruling is at `0062:26-27`: "**227** the exact sum is in M4.5e1: e1d takes `pure` bodies, their calls and their recursion from M4.5f1/f2; M4.5f1 keeps predicates, `fold`/`unfold` and pure functions over predicates."
- **430** (`:163-164`): "no type witness on Viper `function` heads, and a `pure` function's definition check takes none either, until M4.5f1 lifts `pure` functions over structures." Its home is M4.5f1 (`:76`).
- **451** (`:255-259`): "Pointer arithmetic, differences and ordering inside a `pure` function's body stay rejected …". The owner answered "Decide in M4.5f1", and `:239` records that answer.
- **493** (`:502-504`): "it stays closed to pointer arithmetic, differences and orderings, with the pure body (M4.5f1, your answer 451): a pure function's contract is the pre- and postcondition of the one Viper function."
- No question in `questions.md` is about fold/unfold or predicate bodies. The only hits are "fold" used in the constant-folding sense (`:410`, `:655`), "predicates after it" (`:208`) and "a predicate whose completeness" (`:690`).

**Existing rejection pins naming M4.5f1** (24 test files mention M4.5f1). Examples:
- `tests/scalar/negative/reject_pure_predicate_call.c` (`call_in_annotation @ L15`)
- `tests/memory/negative/forall_reject_predicate.c` (`unsupported_annotation @ L15`)
- `tests/memory/negative/reject_not_invalidating_predicate.cpp` ("M4.5f1 decides markers in specification functions")

## 4. User documentation (`doc/modules/ROOT/pages/`)

**Reference pages:**
- `overview.adoc`: overview
- `installation.adoc`: installation
- `annotations.adoc` (1628 lines): reference for all attributes
- `ordinary-compilers.adoc`: the macros under other compilers; `== Predicates and pure functions` at `:92`
- `verifying.adoc`: the driver, with `[#not-supported]` at `:1262`
- `integer-semantics.adoc`: integer semantics
- `memory.adoc`: memory and ownership
- `error-messages.adoc`: the error categories

**Tutorial pages** (`tutorial/`): `index`, `first-proof`, `integers`, `loops`, `calls`, `pointers`, `structures`, `heap`, `arrays`. There are also eight `dev/` pages.

**What they say about predicates today:**
- `annotations.adoc:12-19`: "Predicates, `fold` and `unfold` are parsed, type-checked and placed … but nothing checks what they mean yet: in a program that `cerastes verify` verifies, a `fold` or `unfold` statement is rejected (`cerastes-unsupported_statement`), and so is a call in an annotation of anything but `cerastes::old`, a specification function or a pure function (`cerastes-call_in_annotation`), a predicate included."
- The predicates section is `annotations.adoc:788` "== Predicates, pure functions, fold and unfold". `:894-898` says: "Their effect is not checked yet, and `cerastes verify` rejects them".
- Front-end errors are at `:1344` "=== Predicates and pure functions" (`fold_callee_not_predicate`, `predicate_not_bool`, `contract_on_predicate`).
- `tutorial/index.adoc:91-94`: "Predicates over linked structures and pass:[C++] templates are not supported yet; each gets its chapter in the version that supports it."
- `verifying.adoc:1366-1369` lists "a call of a predicate … `fold` and `unfold`" as not supported. `:112-119` says a predicate's body "is not verified".
- `memory.adoc:2770` lists "predicates, `fold` and `unfold`" among the limits.

**Where new material would go:**
- A tutorial chapter would be a new `tutorial/*.adoc` entry in `nav.adoc` (probably after `heap`).
- The reference material would extend `annotations.adoc:788-903`.
- Categories go in `error-messages.adoc`, which says "There are twenty-one" (`:12`), each a `==` section: precondition (`:47`), postcondition, check, invariant-entry, invariant-preserved, overflow, division-by-zero, shift, conversion, missing-return, termination, noreturn, uninitialized, null-dereference, permission (`:529`), lifetime, out-of-bounds, pointer-comparison, unsequenced, invalid-free, leak (`:998`).
- The canonical table of categories is decision 0011 item 10 (`0011:129-153`).

## 5. Owner's memory note (quoted in full, front matter omitted)

> The owner's scope for cerastes is **all of VeriFast's functionality, and more** (2026-10-14). That covers contracts, separation-logic assertions, ghost declarations (predicates, fixpoints, lemmas, inductive types), ghost statements, loop specs, function-pointer specs, the C++ features, plus cerastes's own generic-template and concept-requirement verification. M2's v0 attribute list (requires/ensures/invariant/check/fold/unfold/predicate/pure) is only the first slice.
>
> **The difference from VeriFast: C++ grammar, not VeriFast syntax.** Specs are C++ expressions inside standard `[[cerastes::…]]` attributes, using spec functions from `<cerastes.h>` (owns, old, reads, forall…), so the average C++ programmer can read them. The owner's canonical example (2026-10-14):
>
> ```cpp
> void bump(counter* c)
>   [[cerastes::requires(cerastes::owns(c->val) && c->val < INT_MAX)]]
>   [[cerastes::ensures(cerastes::owns(c->val) && c->val == cerastes::old(c->val) + 1)]]
> { c->val += 1; }
> ```
>
> versus VeriFast's `//@ requires c->val |-> ?v &*& v < INT_MAX; //@ ensures c->val |-> v + 1;`. Map every VeriFast feature to a C++-grammar form; never propose new tokens/operators to EDG.
>
> **Why:** the M1.5 draft of the upstream EDG attribute-registration Discussion was scoped to the v0 list and leaned on trivial existing attributes (gnu post-declarator attributes, clang enable_if). The owner rejected that as far too narrow.
>
> **How to apply:** when designing or proposing any front-end or annotation mechanism (especially EDG upstream proposals, decision 0003 item 7), size it for the full VeriFast-parity-plus language: every placement, binders and scopes, ghost declarations that never generate code, template-aware IL, redeclaration merging. Treat current-milestone needs as the first use case. Ground the feature list in VeriFast's own grammar (`~/Documents/verifast`, branch generic2). plan.md M7 holds the full parity inventory. Related: [[edg-fork-permissions]].
