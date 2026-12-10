# M4.5f3 planning: the syntax probes (2026-12-10)

Run by the planning session with the workstation's gcc 16 and clang 21 and with today's cerastes build (`cerastes-fe`
and `cerastes verify` at `14e5ad5c`, EDG pin `f0ed5525af`). The files are in `spikes/syntax/`. "The native check" is
the harness's command (`scripts/run_tests.py`, native-ok): `<cc> -x c|c++ -std=c23|c++20 -Wall -Wextra -Werror
-U__CERASTES__ -I include -c`; "pedantic" adds `-Wpedantic`. Every line below was run; nothing is inferred.

## 1. Ghost text inside an attribute is ignored by other compilers

| File | What | gcc, clang (C23 and C++20, `-Wall -Wextra -pedantic`) | Today's EDG |
|---|---|---|---|
| `g1.c`, `g1.cpp` | `[[cerastes::ghost(int g = 0)]];` and a whole function definition inside the attribute at file scope; a declaration and an assignment inside it on an empty statement in a body | accepted; one unknown-attribute warning each (clang in C also "extra ';' outside of a function") | "unknown attribute `cerastes::ghost`" (an error); at file scope in C23 also "expected a declaration" (a warning) |
| `g2.c`, `g2.cpp` | an attribute-only member in a structure (a ghost field's natural place) | clang in C: an ERROR ("an attribute list cannot appear here"); the others warn | not run |
| `g3.c`, `g3.cpp` | the attribute on a parameter and after the parameter list | accepted with a warning | "unknown attribute" |

So a ghost declaration or definition inside the attribute is ignorable at file scope and in a body; a ghost field
has no ignorable place (not built: M8).

## 2. The sequence type and its operations

- `g4.cpp`: a class template `cerastes::seq<T>` with members declared and never defined, used by `inline` functions
  that nothing calls: compiles, links and runs with g++ and clang++ at `-O0` and `-O2` (g++ warns about `friend`
  operators that are not templates: write them as members). `cerastes verify` refuses it today ("a template is
  not supported", decision 0012).
- `g5.c`: a C stand-in that is a pointer to `const T`: compiles and links, but `cerastes verify` could not tell it
  from a real pointer. Not the form chosen.
- **`cand_b.h` with `cand_b.c`: the form the plan builds** (record 0074 items 1 and 2). `cerastes_seq(T)` is
  `__typeof__(T (*)(struct cerastes_seq_tag_ *))`; the operations are macros over four functions that are declared
  and never defined and convert only between function-pointer types (`cand_a.h`, the first try, converted object
  pointers to function pointers, which ISO C does not define). The file holds a predicate, a sequence-valued
  getter, `seq_reverse`, `seq_sum`, a list reversal with a sequence contract and a two-instance invariant, and
  `cerastes_old_value` of the getter. Results: silent under the native check and under pedantic, gcc and clang, C23
  and C++20 (eight runs); today's EDG accepts everything in both languages except the two attributes it does not
  know (`ghost`, and `lemma` in that draft). To fix before use: `cerastes_seq_len_` returns `unsigned long` there;
  the header includes no other header, so write `__typeof__(sizeof 0)`.
- The operands go through `...`, so no compiler and not EDG checks their types: the reader must (record item 2).

## 3. Lemmas and ghost statements

| File | What | Result |
|---|---|---|
| `lem.c` | a lemma as an ordinary function marked by a macro that leaves `inline`; its body is annotations only | the native check FAILS with gcc and clang in both languages: "unused parameter" (`-Wextra`), because nothing is left of the body |
| `lem2.c` | the whole lemma as a macro's argument (nothing left natively), a local with an initializer and a recursive call in its body, a call from a function through `CERASTES_GHOST(f(n));` | silent in all four configurations; EDG parses it in both languages (only the unknown attributes fail) |
| `semi.c` | a `;` after the macro at file scope; a ghost statement as the unbraced body of an `if` | a `;` left at file scope is a pedantic error in C (gcc "ISO C does not allow extra ';' outside of a function", clang `-Wextra-semi`); the unbraced `if` fails the native check with gcc (`-Wempty-body`) |
| `ghost_final.c` | **the form the plan builds** (record item 13): `CERASTES_LEMMA( … )` at file scope, the macro carrying the `;`; `CERASTES_GHOST( … );` for a ghost local, a ghost assignment and a lemma call, each directly in a block | silent under the native check and under pedantic, gcc and clang, C23 and C++20 (eight runs) |

## 4. Today's reader on the ports' shapes (integer getters where a sequence will stand)

- `two_inst.c`: a predicate instance as a loop's measure is refused for a user's predicate ("a predicate in a
  `decreases`: M8, record 0070 item 12 applies a getter alone"): the ports use a getter (later
  `cerastes_seq_len(g(v))`, record item 9).
- `rev_reader.c`: `stack_reverse` whole (`stack(s)` unfolded, the loop over `nodes(n) && nodes(m)`, entry values of
  `stack_count(s)` in the invariant, the write, the folds): accepted by the reader; ONE error, `permission` at the
  invariant: "this loop's invariant needs `nodes(n)` and `nodes(m)`, but they may be for the same object when the
  loop begins" (both may be null). That is the false alarm record item 10 lifts; `two_inst2.c` shows the same row.
- `wf_probe.c`: a `pure` function with `requires(k >= 0)` applied to a getter application in an `ensures` (`r ==
  bound_of(nodes_count(n))`): `precondition` at the contract, "the contract of `nodes_bound` calls `bound_of`, whose
  `requires` may not hold". A getter's facts are not known where a contract's well-formedness is checked
  (`internal/notes/m8.md`, "fact (ii) … for a getter"). So `seq_sum` in the port is written total, with its length
  guard inside and no `requires` (spike S60 (b)).
- `wf_probe_old.c` (run after the plan's approval): `stack_pop` with `requires(stack(s) && 0 < stack_count(s))` and
  `ensures(… stack_count(s) == one_less(cerastes_old_value(stack_count(s))))`, `one_less` a `pure` function with
  `requires(k > 0)`: **verified**. A bound that the function's own `requires` states about an entry value is known
  in the well-formedness check; that is the shape of `r == cerastes_seq_at(cerastes_old_value(stack_values(s)), 0)`.
- What follows for record 0074 item 4: an integer-valued application is usable in a contract only because its
  type's range is known there (0062 item 8's fact (i); `sum.c`'s `(long long)INT_MIN * nodes_count(n)` rests on
  it). A sequence parameter's implied element-range `requires` needs the same for a sequence-valued application,
  or `seq_sum(node_values(n))` in an `ensures` fails as `wf_probe.c` does. Item 4 says so; spike S60 (a) checks it
  in a `__wf` method.

## 5. Not run

No new EDG syntax was prototyped (the fork's probe FP does that in session 1). MSVC was not run (the harness has
none). `cerastes::seq<T>`'s IL in C++ was looked at only as the walker's routine list for `g4.cpp` (probe P92).
