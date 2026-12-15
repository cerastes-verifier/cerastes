# The second il-analyst, M4.5f3 session 6: probe P92 (the IL of `cerastes::seq<int>`), before Part X

Read first: `build/m4.5f3/s6/briefings/common.md` (rules for every agent; they bind you). Then: the plan
`.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md` §1, §2 (the P92 paragraph) and §6 (Part X); record 0074
(`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) **items 1, 2, 3, 6, 8, 12, 15, 16 and 17** (item 12 is
the C++ spelling; items 1 and 2 are the C spelling it must read into the same VIR); `include/cerastes.h` lines 155 to
246 (the `cerastes::` specification templates, the C sequence type and macros, the ghost macros);
`internal/pending/m4.5f3/planning/syntax.md` §2 and its spike `internal/pending/m4.5f3/planning/spikes/syntax/g4.cpp`
(a first sketch of the class: it compiled with g++ and clang++; `cerastes verify` refused it as a template); the
reader's identification of the header's own entities: `src/backend/encode.cpp` `seq_shape` (about lines 4590 to 4700:
positive identification by the declaring file `verify_config().cerastes_header`), `src/backend/annotation_checks.cpp`
`is_spec_name`, `is_cerastes_namespace` (about lines 228 to 340). `internal/il-inventory.md` for the IL facts already
relied on; `third_party/edg/src/il_def.h` for fields.

**Your files:** nothing in `src/`, `tests/`, `scripts/`, `doc/` or `include/`. Everything under
`build/m4.5f3/s6/p92/`. Role name for report and state files: `il-analyst-p92`. **Machine share: 1 verifier run at a
time** (you need no Silicon: the IL, the walker and the regeneration hook `--cerastes_verify_selftest=silicon_timeout`
for "what does today's reader say"). Tools: `. build/env.sh`; `scripts/cerastes-fe.sh --c++20 --il_display <file>`
and `--cerastes_walk`; `build/cerastes verify <file> --cerastes_verify_selftest=silicon_timeout` (no Silicon) for
today's verdict. The edg-backend is rebuilding `build/` for the session's baseline in the first minutes: if a binary
is missing or relinking, wait a minute and retry. Native compilers: the workstation's g++ and clang++ (say their
versions); the harness's native flags are in `scripts/run_tests.py` (search `native`): use exactly those for C++20
(`-Wall -Wextra -Wpedantic -Werror` and the rest it passes), compile and link with a `main`.

## Goal

Part X (session 6) gives C++20 programs the class template `cerastes::seq<T>` as a second spelling of
`cerastes_seq(T)`: the edg-backend reads it in `src/backend` into **exactly the VIR the C spelling makes**, with no
change to `src/vir` or `src/viper`. Your probe decides **which IL shapes the reader reads** and the header's exact
text. The plan's outcome rows:

| Table | Outcome → what is built |
|---|---|
| every use is a constructor call, a member call, an operator call or a trivial copy that names its routine, and no null constant converts | record 0074 item 12 as written, the table listing the shapes |
| a temporary or reference the reader cannot tie to a sequence | that member becomes a free function (in namespace `cerastes`), and the page says so |
| no positive identification | STOP: report, the orchestrator asks the owner |

## Task 1: the draft header (first 45 minutes)

Write `build/m4.5f3/s6/p92/cerastes.h`: a copy of `include/cerastes.h` with, under `#if defined(__cplusplus) &&
__cplusplus >= 202002L`, the class template of item 12, members declared and never defined, **every parameter and
result by value** (no reference anywhere in the class's interface): `seq()`; an `explicit` constructor from one or
more elements, constrained (a C++20 `requires` clause or equivalent; no `<type_traits>` or other standard header may be
included: use compiler built-ins both g++ and clang++ and EDG accept, or a helper template of the header's own, in a
reserved name such as `cerastes::detail_`) to take no sequence (neither spelling) and no pointer; `size()`, `empty()`,
`operator[](i)`, `front()`, `back()`, `first(n)`, `last(n)`, `subseq(i, j)`, `operator+`, `operator==` (members, not
friends: g++ warns on non-template friends), the implicit conversion **from** `cerastes_seq(T)` and the member
`c_seq()` **to** it. Decide the parameter types of `i`, `n`, `j` (`size_t`'s spelling the header already uses,
`decltype(sizeof 0)`, or another: say why, given item 6: the length is the mathematical length, an index of `_at` is
an integer) and how the element constructor converts its elements to `T` (item 2: each element an integer converted to
`T` with a `conversion` row). **No null constant may convert to a sequence:** `f(NULL)`, `f(nullptr)`, `f(0)`, `s ==
nullptr`, `s == 0`, `s = nullptr` must each be a compile error natively (g++, clang++) and in EDG, or failing that a
shape the reader can refuse positively (say which). `f({})` is the empty sequence or an error (say which, and which
the reader would see); `f({1, 2})` is an error (the element constructor is explicit). Say what you chose for copy and
assignment (implicit and trivial, presumably), and that the class has no data member a native compiler warns about.
**Native check:** a file using every member in an `inline` (`CERASTES_PURE`) function body, plus contracts that
native compilers erase, compiles and links cleanly with g++ and clang++ under the harness's C++20 flags, and the same
header still compiles every C file natively (`-std=c23`, the harness's C flags) unchanged.

## Task 2: the IL table (the rest; about 2 hours in all; report 1 at the 1-hour mark)

Probe files under `build/m4.5f3/s6/p92/probes/`, each small, compiled by `scripts/cerastes-fe.sh --c++20
--il_display` against your header (use `-I build/m4.5f3/s6/p92` ahead of the real include path, or whatever the
wrapper needs: say how you made EDG read your header **as `<cerastes.h>`**, since the reader identifies the header by
its physical path; if it cannot, say what the edg-backend must do instead). For each use below give the IL shape:
the expression kinds (`eok_...`, `enk_...`), the routine entry it names (`a_routine`: its name, `is_template_function`
or the instantiation fields, the template it instantiates and that template's declaring position, member-of class),
any temporary (`a_variable` with `is_temporary`?, `dynamic_init` of which kind, constructor routine), any reference
binding, implicit conversion or copy, with the `il_display` lines (abridged, quoted) as evidence [R]. And for each:
**how a reader identifies it positively** (which fields, compared with what) and **which C-spelling VIR it is** (by the
C macro it equals: `cerastes_seq_len`, `_at`, `_take`, …; record 0074 item 12's meanings, including `last(n)` =
`_drop(s, size() - n)` with the row `n <= size()` and `subseq(i, j)` = `_take(_drop(s, i), j - i)` with the rows `0 <=
i`, `i <= j`, `j <= size()`).

Uses (in C++20, in the places a sequence may stand by item 3: a `pure` body and contract, a function's `requires`
and `ensures` with the result name, a loop invariant, a `check`, a `decreases` as `s.size()`, ghost code):
1. Construction: `cerastes::seq<int>()`, `cerastes::seq<int>{}`, `cerastes::seq<int>(1)`, `cerastes::seq<int>{1, 2,
   3}`, `cerastes::seq<int>(x, y)` with `x`, `y` of other integer types (`char`, `long long`, `unsigned`), a
   `cerastes::seq<char>(65)`.
2. Copies: a parameter by value initialized from an lvalue, from a prvalue (a member call's result, a construction),
   from a getter application; `return s;` (a parameter), `return s + t;`, `return b ? s : t;`; a ghost local
   initialized from each of those, and a ghost assignment `g = g + s;` (`CERASTES_GHOST(...)`, item 15: the implicit
   copy assignment: what does the IL show, a call of `operator=`, an `eok_assign`?).
3. Each member and operator: `size()`, `empty()`, `s[i]`, `front()`, `back()`, `first(n)`, `last(n)`, `subseq(i, j)`,
   `s + t`, `s == t`, `s != t` (C++20 rewrites `!=` from `==`: what does EDG record?), `t == s` with mixed spellings
   (reversed candidates), chains (`(s + t).first(2).size()`, `s.first(2)[0]`).
4. Both conversions: a `cerastes_seq(int)` value where a `cerastes::seq<int>` is expected (argument, initializer,
   return, an operand of `==` or `+`), and `s.c_seq()` where a `cerastes_seq(int)` is expected (an argument of
   `cerastes_seq_len`, a C-spelling `pure` function's argument); a mixed-spelling file in which one `pure` function
   takes each spelling.
5. A getter (a `CERASTES_PURE` function over a predicate, `cerastes_unfolding`) whose value is the class; its
   application in an `ensures`; `cerastes_old_value(g(p))` of it (in C++ `cerastes_old_value` goes through
   `cerastes::old`, which returns a `const T&`: say what the IL holds and whether it can be tied to a sequence).
6. A ghost local of the class type (`CERASTES_GHOST(cerastes::seq<int> g = ...);`), a lemma parameter of the class
   type (`CERASTES_LEMMA(void lem(cerastes::seq<int> s) ...)`) and its call `CERASTES_GHOST(lem(s.first(1)));` (the
   argument's copy or temporary); cold read 2's item 6 asked for exactly these two.
7. `f(NULL)`, `f(nullptr)`, `f(0)`, `f({})`, `f({1, 2})`, `s == nullptr`: the outcome natively and in EDG.
8. The refusals the reader must make positively (say what tells each apart from the header's own): a user's own
   `seq` class template in another namespace and in a namespace `cerastes` the user opens (`namespace cerastes { template
   <class T> class seq2 ...; }`), an explicit specialization `template <> class cerastes::seq<long>`, a partial
   specialization, a member given a body by the user (`template <class T> std::size_t cerastes::seq<T>::size() const
   { ... }`), `cerastes::seq<bool>`, `cerastes::seq<int*>`, a `cerastes::seq<int>` in code (an ordinary local, a member,
   a global), a pointer or reference to it, `sizeof(cerastes::seq<int>)`, `decltype` of one, a class derived from it.
9. What **today's** reader does with each of 1 to 6 (which refusal fires, its tag and text; through the regeneration
   hook, no Silicon): the edg-backend needs the hook points.

## Report

Report 1 at about the 1-hour mark (the header draft with its native results, and the table so far); report 2 at the
end: the full table (one row per use: IL shape, positive identification, C-spelling meaning or the refusal), the
outcome row of the plan's P92 table that applies **and why**, any member that must become a free function, the IL
fields the edg-backend will read (for `internal/il-inventory.md`), the header text as you propose it (the final
candidate the edg-backend will put in `include/cerastes.h`), and anything surprising. Mark every claim [R] or [I]. If
something needs a decision from the orchestrator, say so in the report and go on with the rest.
