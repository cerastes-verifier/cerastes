# edg-backend-j, report 1: questions 1609 and 1610

`W` = worktree m5b, `S = W/build/m5b/p1`, `J = S/edg-backend-j`. [R] run or read here, [I] inferred.

## Outcome: STOP (your condition): a program with no query of the mode still differs. The name gate of 1610 is not built
`J/u5/max.cpp` (contract `n == 1`, `r == 1`):

    (void)sizeof(((int (*)[({ int i = 0; for (int k = 0; k < 10; ++k) {} std::max(++i * 10, ++i) == 10 ? 3 : n++; })
                             + (int)std::string_view("").find('a') * 0])0)[0][0]);
    return n;

**verified** by the build with the closed list and by the pin's binary; g++ 16 and 15 return 2 (-O0, -O2, no warning with -Wall), clang 21 returns 1 [R].
Where the argument fails: "the same path, the same value" supposes that both evaluate alike. The arguments of a function call are evaluated in an unspecified order
(no UB here): the front end and clang go left to right, g++ right to left. A statement expression gives the bound a local to observe it with, and its loop makes g++
evaluate in the program. `std::clamp` and `std::midpoint` do the same (`u5/clamp.cpp`, `mid.cpp`) [R].

## What I would build instead (your word needed)
1610's names **and statement expressions** (`(` `{` in the annotated reading), the second in **C++ only**: glibc's C `assert` is a statement expression [I].
- Cost: cerastes supports no statement expression (`enk_statement` is refused wherever it is read), so only unread ones are newly refused; corpus not measured.
- Without a statement expression a bound has no object of its own to observe an order with [I]. The lambda form (`u7/lam.cpp`) is refused by 1608, whose closure
  class survives the drop [R]. Four attempts without either did not differ (`u6/`, literal addresses behind the loop limit) [R].
- Not proved: a library result that is unspecified or differs at run time (floating contraction). Only the fork closes the class.

## 1610's names, with sources (`F/src`)
Refuse an identifier that contains `constant_evaluated` (std's: `interpret.c:15183`; the builtin: `builtin_defs.h:118921`, `interpret.c:14966`, `folding.c:11182`,
`sys_predef.h:435`; libc++'s `__libcpp_is_constant_evaluated`); `__builtin_constant_p` (`builtin_defs.h:118349`, `folding.c:11107`, `interpret.c:14360`);
`__builtin_object_size` and `__builtin_dynamic_object_size` (`builtin_defs.h:119248`, `118526`); the keyword `consteval` (`fe_init.c:1567`; `if consteval`:
`interpret.c:11279`). **One more:** `__is_valid_range`, libc++'s function that returns `__builtin_constant_p` under its own name
(`c++/v1/__utility/is_valid_range.h:28`). Looked at, no value that depends on the mode: `__builtin_expect`, `__builtin_assume`, `uncaught_exceptions`,
`__builtin_constexpr_diag`, the size limits (`interpret.c:3714`, `14225`, `14935`, `15090`, `15104`); `__builtin_is_within_lifetime` is consteval-only.

## For the fork (1): what to keep
Not a flag at `interpret.c:36849-36867`: **keep every bound as written**, as `vla_dimensions` keeps run-time ones. A list on the function's scope (say
`constant_dimensions`: expression, position), filled by the array declarator for every constant bound, from the expression **before** it is interpreted
(`scan_nonconstant_dimension_expression`, `expr.c`, ahead of `expr_interpret_expression_operand`), copied whole into the function's region
(`CE_COPYING_FOR_LOCAL_EXPR_NODE_REF`, as `il.c:5600-5700` does). It must not depend on the array type living: a type template argument that repeats an instance drops
the type, an untaken arm of a non-type one leaves none. cerastes would then judge that list alone. The drop sites of today's IL, for reference:
`interpret.c:36856` and `37294` (a tree that spans the file's and the function's region; `find`'s default argument is such a node [I]), `exprutil.c:6620`, `6946`
(recording off), `10210-10215` (statement expression in a template argument), `23154`.

## Built (unstaged on the staged state; patch `J/commit3b-src.diff`; `W/build` holds it)
`reject_bounds` (encode.cpp), C++ only, behind the lambda's refusal; one report a line, none on a line that has one; `is_annotation_routine` (annotation_checks).
Judged: every array type that the IL names (walks with a remap function, then `walk_il_subtree` of each type), and every `lerk_array_bound` and integer
`lerk_constant_expr` entry of a function's scope (annotation lambdas exempt).
Text (`cerastes-unsupported_expression`): "an array bound that is more than a constant built of literals, enumerators and named constants: compilers may evaluate it in
the program" (+ ` is not supported by "cerastes verify" (decision 0012)`).

### The accepted list as built (for record 0020)
- A literal of integer, character or boolean type; an enumerator.
- A named constant: a `const` or `constexpr` integer object, not volatile, no parameter: a file-scope one that decision 0017 holds; a local one whose initializer is
  itself on this list.
- An element of an array of integers of a verified file that is `constexpr`, or `const` and initialized with constants, at an index on this list. (In C++ the front end
  takes an element of a merely `const` array for no constant, so only `constexpr` ones reach it [R].)
- `sizeof` and `alignof` of a type without a run-time bound, or of an operand (below).
- `+ - * / %`, unary `+ - ~ !`, `<< >> & | ^`, the six comparisons, `&& ||`, `?:`, parentheses; casts between integer, `bool` and enumeration types.
- In an operand of `sizeof`/`alignof`, additionally: any variable or member, a subscript, `*`, `&`, pointer plus integer, a cast to any type, a string or floating
  literal. My reader checks the same tree inside: a call, a statement expression, an assignment, an increment or decrement, a lambda, `new`, a temporary and every
  node kind not named are refused there too, and so is every node, and every type operand, of a variably modified type (also refused by 1607).
- Not on it: the comma, floating values outside `sizeof`, every call, `__builtin_*`, type trait.

### What it newly refuses that is harmless
`sizeof(new int)` in a bound [R]. Integer constant expressions that are no bound: none found: the corpus count (4267 C++ runs) flagged only `rejected` lambda and
concept tests, and 29 ordinary forms in code compare the same before and after (`J/o3/`) [R]. Possible by construction: a constant that a function's scope keeps
(a `static` local's initializer, a template argument) written with a form off the list. My probe set for those (`o4`) was not run.

## Checks
- Run [R]: `format.sh --check` 174 conform; `cerastes --selftest` 1314 pass; no warning. Audit I's 146 files and B's (65 with u05): every wrong one refused but Audit I's
  `b4.cpp` (the drop). **Not run:** regeneration and rejection record against `S/proof-c1/c3a-*`, `run_tests.py`, the lint (they wait for the gate).
- The verified programs of this report are at the pin too, so Commit 3 does not make them. Silicon: 6 runs, one at a time. counsel: 0.
- Filed text untrue: 0020's last section, item 2, "with this rule no code of the program runs at compile time, and nothing depends on where a compiler's own limits lie".

## Context
Large: past the 300k mark by my estimate (tool output heavy). For the gate and the sweeps I would hand to a fresh agent with this report and the state file.
