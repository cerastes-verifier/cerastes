# C++26 contracts and cerastes's annotations: open notes

From the owner, 2026-12-24: a suggestion by Peter Dimov in a mail exchange (paraphrased here), which the owner found
convincing. **Placed by the owner the same day ("Yes"):** Part A is the flat row S17, **done** (2026-12-24, `.claude/plans/s17-contracts-that-also-run.md`; record 0008, "Amended by S17");
Part B stands beside M6 and is not planned. Nothing here is read at session start.

**The suggestion.**
1. Contracts (`pre`, `post`, `contract_assert`) are a standard way to put predicates into source code; run-time checks only
   test whether the predicates are right. A checker that reads them gets the predicates of code whose authors never heard
   of it.
2. If the custom predicates (`cerastes_owns_block(p)`) are ordinary functions callable at run time, one annotated program compiles
   with ordinary compilers and some predicates can be checked when it runs.

## What was measured (2026-12-24; g++ 16.0.1 of 2026-03-22, `-std=c++26 -fcontracts`; small programs, not kept)

| Question | Result |
|---|---|
| The suggested `drop_cell` with `cerastes_owns_block` returning `true` | compiles and runs; a wrong call of a value contract stops the program at its line |
| `CERASTES_REQUIRES`, `_ENSURES`, `_CHECK` expanding to `pre`, `post`, `contract_assert` | works on one small program, both forms of `ENSURES` included |
| Who accepts the syntax | g++ 16 does; g++ 15 and clang 21 refuse it. **EDG refuses it** (`expected a "{"`, `--c++20` and `--c++26`): neither the fork (`9a224d16f2`) nor upstream `main` (`034385ba0a`) has any code for it |
| A parameter named in a `post` | must be `const` in every declaration. The meaning agrees with ours: in `ensures` a by-value parameter is its entry value (record 0006) |
| `old` as a function that returns its argument | **wrong:** `post(*p == cerastes_old(*p) + 1)` stops a correct program. C++26 has no entry values |
| `old` that gives an "unknown" value, on which every operation is unknown and which counts as true | the correct program passes and the other half of the clause is still checked. **Limit:** a negated `&&` over it stops a correct program |
| `forall` over every `int` | 2.5 s for one evaluation of a trivial body: it cannot simply run |
| Where the annotation stands | ours before a trailing return type, `pre` after it: the macro does not compile there |
| Virtual functions | g++ 16 refuses contracts on them |

**Added by S17's planning** (the same compiler; programs compiled from standard input, not run). What Part B needs of it:

| Question | Result |
|---|---|
| The `const` rule on real programs | of 600 positive tests, 573 build with `pre` and `contract_assert`, 241 with `post` too; 332 of the 359 failures are this rule. **For Part B:** in code written with standard contracts, a parameter named in a `post` is always `const` |
| Repeated declarations | the same contract may be repeated, with other names for the parameters and the result; a contract on a later declaration only is an error. Record 0006 item 6 is wider: it allows that |
| A lambda in `pre` or `post` | one without a capture parses in `pre` (g++ 16.0.1 and 16.1.0); one that captures a parameter does not, nor any after `post(r :` |
| Inside a contract | a local or a parameter is `const`: `g(n)` with `g(int&)` is refused |
| `__cpp_contracts` | 202502 with `-std=c++26` alone, which then does not link; `-fcontracts` is needed |
| `post` in constant evaluation | not judged, even a wrong one; `pre` and `contract_assert` are |

**Added by S17's session** (g++ 16.1.0, the release, and the pre-release 16.0.1: no difference between them in any program; `internal/pending/s17/`):

| Question | Result |
|---|---|
| Every `verified` test and doc example in C++20 mode (3,145) | 98.8% build with `pre` and `contract_assert`, 41.7% with `post` too (1,814 of the rest stop first at the `const` rule) |
| A contract on a function type or a function pointer type | accepted and **not checked**. **For Part B:** ours are read (record 0076); C++26 has none there |
| A contract in front of the declaration (`pre(...) int f(int);`), and one that names its own function in a namespace | refused |
| A `constexpr` function called with constant arguments | folded at `-O1` and above, its contract not checked, with a plain `pre` too |
| A predicate that throws | a violation of its own; the text says `predicate_false` |

## What it means [inferred]

**It does not replace the attributes.** C has no contracts, and C is M4. C++26 has nothing for loop invariants, `decreases`, `fold`,
ghost code or `owning`; 763 of the 3,087 positive tests under `tests/` use an invariant, and 267 use `cerastes_old`. The standard forms
come beside the attributes, with one meaning.

**Part A, contracts that also run:** S17's plan and, once it has run, record 0008, "Amended by S17". For Part B it matters that a program may then carry
both readings of one clause: the attribute for `cerastes verify`, the standard form for the compiler that builds it.

**Part B, reading standard contracts: EDG first.** `pre`, `post` and `contract_assert` read as `requires`, `ensures` and `check`, with the
same obligations. EDG must parse them and keep them in the IL: a fork series of its own, or upstream's if it comes. It also needs
C++26 as a mode of `cerastes verify`, which is M8's today (`m5b.md`, F-C). Until then they are a syntax error, which fails closed.
- **What comes for free is values, not ownership.** `pre(n > 0)` is useful as it stands. `pre(p != nullptr)` is not enough: without
  `owns` or `reads` every access through `p` is a `permission` error. So existing integer code gains, and pointer code needs annotations.
- **Trust.** A `post` on a function with no body in the unit would be assumed, as an `ensures` is. Its author did not write it for a
  verifier, and it may never have been checked: a separate opt-in, with M6's contract manifest.
- A predicate that calls an ordinary function is refused unless that function can be read as `pure` (invariant 3).

## Homes

- **Part A:** S17, planned.
- **Part B:** beside M6, whose step 1 decides contract syntax and which builds the manifest; else M8.
