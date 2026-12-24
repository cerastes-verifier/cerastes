# C++26 contracts and cerastes's annotations: open notes

From the owner, 2026-12-24: a suggestion by Peter Dimov in a mail exchange (paraphrased here), which the owner found
convincing. **Placed by the owner the same day ("Yes"):** Part A is the flat row S17, at any time; Part B stands beside M6. Neither is
planned yet. Nothing here is read at session start.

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

## What it means [inferred]

**It does not replace the attributes.** C has no contracts, and C is M4. C++26 has nothing for loop invariants, `decreases`, `fold`,
ghost code or `owning`; 763 of the 3,087 positive tests under `tests/` use an invariant, and 267 use `cerastes_old`. The standard forms
come beside the attributes, with one meaning.

**Part A, contracts that also run: the header only.** Under another compiler the macros expand to nothing today. With an opt-in
macro and `__cpp_contracts` they expand to the standard forms, and the predicates get definitions. What `cerastes verify` reads
does not change, so no verdict can.
- It must be opt-in: the `const` rule, trailing return types and virtual functions break programs that compile today.
- `owns`, `reads`, `live`, `owns_block`, `forall` and the sequences return `true` at run time, which means "not checked", never
  "holds"; the page says so. vlibc's allocator could answer `owns_vlibc_block` for real.
- `old` needs the "unknown" value, or its clauses stay out.
- It gives up a guard of record 0008 item 4: the predicates are declared and never defined, so that a use at run time is a link
  error. With the opt-in, only `cerastes verify` still refuses a predicate in code.
- Records 0006 and 0008 amended; the page "Ordinary compilers"; tests that compile and run with g++ 16.

**Part B, reading standard contracts: EDG first.** `pre`, `post` and `contract_assert` read as `requires`, `ensures` and `check`, with the
same obligations. EDG must parse them and keep them in the IL: a fork series of its own, or upstream's if it comes. It also needs
C++26 as a mode of `cerastes verify`, which is M8's today (`m5b.md`, F-C). Until then they are a syntax error, which fails closed.
- **What comes for free is values, not ownership.** `pre(n > 0)` is useful as it stands. `pre(p != nullptr)` is not enough: without
  `owns` or `reads` every access through `p` is a `permission` error. So existing integer code gains, and pointer code needs annotations.
- **Trust.** A `post` on a function with no body in the unit would be assumed, as an `ensures` is. Its author did not write it for a
  verifier, and it may never have been checked: a separate opt-in, with M6's contract manifest.
- A predicate that calls an ordinary function is refused unless that function can be read as `pure` (invariant 3).

## Homes

- **Part A:** a flat row, S17, at any time: it needs no build of EDG, and no live branch edits `include/` (checked 2026-12-24).
- **Part B:** beside M6, whose step 1 decides contract syntax and which builds the manifest; else M8.
