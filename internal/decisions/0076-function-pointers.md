# 0076 — Function pointers (M4.7)

- **Status:** **accepted** (2026-12-23, M4.7 session 5; amended by sessions 6 to 8, 2026-12-24, items 19 to 24 and item 8: "As built", twice, at the end; the full checks: `internal/status.md`). Filed 2026-12-21 (M4.7 session 1, after P94 and S62 (a) and (c) and after the orchestrator's advisor
  checkpoint, before code: invariant 6), written from the plan's §2 (`.claude/plans/m4-7-function-pointers.md`,
  approved by the owner on 2026-12-21); to be revised only by the decision tables of P94 and S62 (below, "Facts and the
  branches taken") and by the audits (A, X, B, C, R, N, P, N2, D; F for the fork series). From its filing on, this
  record wins over the plan. Owner decisions (`internal/questions.md`, "The planning of M4.7", 2026-12-21):
  - **700:** a function pointer may stand in every position (parameters, locals, results, structure members, globals,
    arrays: items 9 to 11).
  - **701:** `byref.c` is ported whole; a predicate instance over the place `*n` is built here (items 13 to 16).
  - **702:** satisfaction is by type: the user writes nothing but `p != NULL` (items 3 and 6).
  - **714** (corrects 702's text): the functions this unit converts are proved; one trusted method per function type
    stands for a function this unit did not convert; the unit's exported functions of the type's signature are possible
    targets (item 8 widens it to every exported function: the advisor's finding); a recursion only another unit could
    close through a pointer is a stated limit (items 5 and 8).
  - **715:** a function that is only declared may take and return function pointers (item 8).
  - **716:** `&x` of a pointer local is a by-reference argument too (item 17).
  - **749** (2026-12-23): a `const` table can be passed to a function: `K *const *` for parameters and locals (item 10, its last point).
  - **800, 801** (2026-12-23; asked, unanswered after 15 minutes: the fail-closed defaults, for the owner's review): a table as a function type's parameter, and a second instance beside one over a place, stayed refused in session 5; the owner then had both built (items 21 and 22).
  - Settled by the planner, for the owner's review (704 to 713; each fail closed): the contract on a typedef, by a fork
    series on today's pin (item 12); a function type without a contract is identified by its signature and has the
    empty contract (item 1); a value is a number, and a dispatcher Silicon verifies holds the proofs (items 2 and 5); a
    recursion through a pointer that this unit can see is refused (item 7); `null-dereference` for a null call and one
    new category, `function-type` (items 5, 6, 18); a contract type follows the rules of a contract without a body
    (item 1).
  - Settled at the filing, for the owner's review (the advisor's call 1,
    `internal/pending/m4.7/s1/advisor-report-1.md`; questions 719 to 721): item 8's rule of the escaped functions,
    which replaces the plan's "possible targets of the type's signature" (two programs verified wrongly under it); the
    message grammar of item 5; a designator as an operand of `==` in contracts (item 4).
  - **717 and 722** (answered by the owner on 2026-12-21, after session 1; the record amended before Part A's code):
    717 (a), a function that is only declared carries the `static` locals of every escaped function, exported ones
    included (item 8; Part X); 722, a `const` local or parameter is accepted (item 2; Part A), and a user predicate
    over a structure with a function-pointer member is built (item 9; Part C).
  - **740** (answered by the owner on 2026-12-23, session 4: "Follow recommendation", (a)): a C++ `auto` function-pointer local is
    accepted (item 3; Part C); a string in a contract type's contract is built after Part C (item 5's last paragraph); more than `p->cb !=
    NULL` over a function-pointer member of a user predicate is sized and asked again.
- **Amends** 0006 items 2 and 3 (`requires` and `ensures` on a typedef of a function type; still not on a function
  pointer, an alias or a lambda); 0007 item 4 (the typedef's declarator, by a flag: item 12); 0011 items 5, 6 and 10 (a
  call through a pointer; the trusted method of a function type; the category `function-type`); 0013 item 5 (there are
  function pointers now: the limit is widened by item 8); 0015's note on `atexit` (the same sentence); 0018's list of
  integer-backed types (a third kind, `is_fn`: item 2); 0021 items 1 and 4 (the callee expression is an argument: item
  6); 0032 item 2, 0043 item 2, 0060 items 1 and 2, 0061 item 1 (a table under a quantifier), 0063 (its item 12 too) and 0064 (the positions of items 9 and 10); 0041 item 3 (assumption (b))
  and item 12 (the implicit atoms see through a pointer: items 7 and 8); 0069 item 4 and 0070 items 2, 3 and 12 (an
  instance over a place: items 13 to 17); 0075 item 11 (`const` arrays of function pointers: item 10). The forms of
  "Not built" whose home the records 0028, 0032, 0040, 0042, 0045, 0047, 0052, 0055, 0058 and 0063 give as M4.7 (`void
  *` objects, markers and `owning` on a pointer to a function, a typedef of a function type with an array parameter) go
  to M8 (Commit R). New tag `function_pointer_recursion`; new category `function-type`.

## Context

cerastes refused every function pointer: the type at its declaration, a call that does not name a function, and a
function's name as a value. Two parts of the encoding rested on that: record 0013 item 5's termination argument ("there
are no function pointers") and record 0041 item 12's implicit atoms, which follow the calls the encoder sees. VeriFast
gives a function type a contract (`typedef bool int_predicate(int x); //@ requires …; //@ ensures …;`) and has the user
state, by a fact `is_int_predicate(p) == true`, that a pointer refers to a function that meets it; the fact is produced
where a function is converted to the pointer. The owner chose satisfaction by type instead (702): the C type system
already carries the pointer from the conversion to the call, so the proof is made once per function and type and
nothing is written about a value.

## Decision

**Function types and values (Parts A, X and B)**

1. **A function type and its contract.** A function type is either **a contract type**: a typedef of a function type
   whose declarator carries at least one `requires` or `ensures` after its parameter list (`typedef bool
   int_predicate(int x) CERASTES_REQUIRES(…) CERASTES_ENSURES(r, …);`), one type per typedef, found by following the
   typedefs of the unstripped type to the routine type that holds the attributes; or **a plain type**: any other
   function type, identified by its parameter and result types (so `bool (*)(int)` and a typedef without a contract are
   one type), with the empty contract. **The type is read as each declaration spells it** (the IL's `declared_type`):
   the composite type the front end forms from several declarations can lose the typedef, and with it a written
   `requires` (P94 (a)). A parameter written `K p` is `K *p`, as C has it. A contract type's contract is read as a
   function's is (record 0006 item 2, amended: a typedef of a function type may carry one; the parameters by position,
   the result by its name), **under the rules of a contract on a function without a body** (no predicate instance: 0069
   item 4; rule P: 0037 item 12; 0052 item 2a; no marker), and a function with a body's where those are narrower: item
   5's trusted method assumes it. Its parameter and result types are what a function's signature takes, without a
   function pointer. Every declaration of a function gives one parameter, and the result, the same function type, and
   every declaration of a variable (Part C) gives the variable the same one, else `annotation_mismatch`. `seq_shape` is
   tested before any of this, and a contract on a typedef that has the shape of `cerastes_seq`'s own is refused, never
   dropped. A declaration whose type reaches a function type through a node the reader does not positively identify is
   refused.
2. **The value.** A pointer to a function type K is, in VIR, `Type::Int` with an `IntType` of K (`is_fn`: no bounds,
   and reading one is an internal error), and in Viper `Int`. 0 is the null pointer; **each function the unit converts
   to a pointer gets a positive number** when its first conversion is read; any other value is a function this unit did
   not convert. It is refused wherever an enumeration is (arithmetic, unary and bitwise operators, compound assignment,
   `++`, a subscript, a count, a bound variable, a `switch`), and also in an ordering and in every conversion to or
   from another type. Accepted: `==` and `!=` between two values of one K and against a null constant, `!p`, `p` as a
   condition, `?:` with arms of one K, assignment, passing, returning, and the call (item 6). No fact is stated about a
   value (no `requires`, `ensures`, invariant or atom conjunct) and none is needed. Two functions have two numbers: C
   gives distinct functions distinct addresses (a linker's folding of identical code, which breaks that, is outside the
   platforms cerastes describes). **A `const` local or parameter** (`int (*const p)(int) = inc;`) whose address is not
   taken is read as a `const int` one is: the qualifier is the front end's to enforce, and no storage model is needed
   (question 722; 711's reason is read-only storage). No Viper domain, function, axiom or `inhale` is added; the lint
   learns the field prefix `fn_` and the two method stems of item 5, and refuses any range or other fact about an `fn_`
   cell or a pointer's formal.
3. **By type** (answer 702). The typing rule the encoder enforces, with `check.cpp` behind it: a value of type pointer
   to K comes only from a null constant, a conversion to K (item 4), another value of that same type, or from outside
   the unit (a parameter of a function another unit may call, an unknown global, what a declared-only function returns
   or writes). K of an expression is its VIR value's `IntType`, never the IL expression's type. **The front end does
   not help here:** two contract types and the plain type of one signature are one type to it, so it assigns one to
   another without a word or a node, types `?:` by its first arm, and lets a redeclared variable take either; the
   encoder compares K of source and destination at every site, the arms of `?:` one by one. **A C++ `auto` local** takes K from the type the front end deduces, through its typedefs,
   and its initializer is compared with that K as any is: `auto p = inc;` has the plain type of `inc`'s signature, and `auto p = q;` the K of `q` (where the deduced
   type does not show it, the declaration is refused: a contract is never lost). So at run time a value is
   null, a function this unit converted to K (proved: item 5), or a function some other unit converted to K (trusted:
   items 5 and 8). The user writes `p != NULL` where a call needs it and nothing else.
4. **A conversion site** is a function designator `f` or `&f` (parenthesized or not; the IL holds it as the routine, as
   the address of the routine, or, in C and in C++, as a folded address constant) where a value of type pointer to K is
   expected: an argument, an initializer (static ones included), the right side of an assignment, a `return`, an arm of
   `?:`, an operand of `==` or `!=` whose other operand has that type. K is always the destination's (the callee's
   `vir::Param`, the variable, member, element or result). It makes `f` **an implementer of K** and yields `f`'s
   number. `f` is a function a direct call could name there (record 0011 item 5) whose parameter and result types are
   K's exactly, and none of the refused designators of "Not built". A designator anywhere else is refused. **The folded
   constant is read by its source tree** (`a_constant::expr`): casts, `_Generic`, a comma, `1 ? f : g` and others fold
   to the same constant (P94 (c)), so the reader takes it only where the tree is `f` or `&f`, refuses a constant
   without a tree, and compares the routine's own signature with K's. (A static initializer holds its constant
   directly; what the front end folds before any tree is kept, C's `&*f` in a `return` or an argument and a static `(K
   *){f}`, has the value of `f` and is read as `f`. Two more forms, found while building: a use of a `const` local that
   was initialized with a designator is folded to the function's constant, its source tree the variable, and is read as
   the variable; a cast the compiler generates between compatible function types, `int (const int)` to `int (int)`, is
   read through, the signatures compared as below.) So `inc != NULL`, `inc == dec`, `if (inc)`, `bool b = inc;`,
   `(*inc)(x)` and `(&inc)(x)` are refused: no value of a type K stands there. A function that is only declared, with a
   contract, is an implementer as one with a body is. Signatures are compared after C's adjustment of parameter types
   (`int a[3]` is `int *`), and by the VIR's types: C's compatible enumeration types, which the front end accepts
   without a word, are refused. The operand of `==` and `!=` is a site in a contract, a `check` and a loop invariant
   too (`ensures(r, r == inc || r == dec)`): a function has one address and no object around it, so the comparison of
   numbers is exact and rule P (0037 item 12) does not concern it; the function named there becomes an implementer as
   anywhere else.
5. **The dispatcher** ("the pointer satisfies the type"). For each K with an implementer or a call, the encoder writes
   two `vir::Function`s under stems no C name can have. **`fnptr_ext_<k>`** has no body: K's parameters, then the
   pointer; K's contract; trusted, with the reason "a function this unit did not convert to `<name>`: another unit's
   proof" (answer 714; the trust a declared function without a body has, record 0011 item 6, with 0041's assumption (b)
   and the limit of item 8). **`fnptr_call_<k>`** has the same signature, K's contract and one more `requires`, `fp !=
   NULL`; its body is `if (fp == f1) return f1(args); … if (fp == fN) return fN(args); return fnptr_ext_<k>(args, fp);`
   over K's implementers. It is checked, lowered and verified as any function is, so for every implementer K's
   `requires` gives its `requires`, and what it returns gives K's `ensures`, under every row of a direct call, the leak
   rows included; K's contract is checked for well-formedness once, at the typedef's lines. **The trusted method's
   contract is the dispatcher's without `fp != NULL`, clause for clause:** its `ensures` are assumed, so the lint
   compares the two. While a branch is lowered, every map entry but an `internal` one gets the category
   **`function-type`**, the position of that implementer's first conversion to K, and a message of one fixed grammar
   that names the function and the type and keeps the row's own category and text: "`f` does not satisfy `K`:
   [<category>] <the row's own message>". So the lint reads the row's own category back from the brackets, inside a
   branch of a dispatcher only, and refuses `function-type` anywhere else and any other non-`internal` category inside
   one (it anchors on the backquotes, not on the first bracket). "First conversion" is by source order. A row of the
   dispatcher outside a branch (its entry, the call of `fnptr_ext_<k>` at its end) is `internal`: it holds by
   construction and has no C line. The dispatcher draws no pointer-use row (`lifetime`) on an argument it passes on or a
   pointer it returns: the caller draws its own on its arguments and on the result, each implementer its own on what it
   uses and returns. The harness reads the bracket too: `expect: error function-type:<row category> @
   L<n>`, so that the must-fail twins of one conversion are told apart. The note (a map entry has one) is the row's
   own, the clause that fails (the implementer's `requires` or the type's `ensures`), or the function's declaration
   where the row has none. Nothing else is trusted. The success line is unchanged (record 0011 item 9: its sentence
   about functions defined elsewhere covers the method), and the Verifying page says what it stands for.
   **A string in a contract type's contract** (question 740, (a); a commit of its own after Part C): a pointer parameter of K may carry a string atom (record 0075 item 3) under that
   record's placement rules, those of a function without a body. Each such parameter adds its ghost length to **both** methods, after the ordinary formals and the pointer; a caller through K supplies it as at a direct call (0075 item 6), a branch and
   the call of the trusted method pass the method's own (0075 item 6, case (ii) without an offset), and nothing else is possible there. `cerastes_strlen(a)` stands in K's contract where 0075 item 4 lets it stand in a declared-only function's, and each method reads its own ghost. Strings pair by position, as parameters do (K and the implementer may name them differently). An implementer may have a string atom only on parameters on which K has the same atom (`cerastes_string` for `cerastes_string`,
   `cerastes_owns_string` for `cerastes_owns_string`); one whose contract needs a string that K does not give is refused at its conversion, at every conversion site of item 4 (a static initializer and a designator compared in a contract included).
6. **A call through a pointer** `e(args)` or `(*e)(args)` (one indirection of the designator; `(**e)(args)` with `e` a
   pointer to K is refused; on a `K **` it is the call of the loaded pointer), with `e` any expression of type pointer
   to K the value readers take (a parameter, a local, `s->cb`, `tab[i]`, a global, a call's result), is a call of
   `fnptr_call_<k>` with `e` as its last argument. So `e` is sequenced as an argument is (records 0020 item 4 and
   0021), K's `requires` are `precondition` rows at the call with notes at the typedef, K's `ensures` are what the
   caller learns, and `fp != NULL` is a row of category **`null-dereference`**. It stands where a call of a function
   with K's contract may: not in a contract, a `pure` function, a predicate or a lemma.
7. **The call graph and termination.** `edges_` is keyed by routine and the dispatcher has none, so **at the completion
   point** (after the last body is read, before any reader of the graph and before `check_program`: between the
   `encode_body` loop and `add_static_local_atoms`, P94 (e)) each function that calls through a pointer to K gets a
   marked `edges_` entry to every implementer of K with a verified body, and the dispatcher's body is written. From
   then on the implicit atoms of `static` locals, the held and read-only groups and the loop analyses see through a
   pointer as through a direct call, and the dispatcher carries the union of its implementers' implicit atoms. **The
   implicit atoms of `fnptr_call_<k>` and `fnptr_ext_<k>` are a set** (they come from the implementers, from item 8's
   escaped functions and from what each reaches): one `owns(s)` twice would make the dispatcher's `requires` infeasible
   and every implementer's proof vacuous (record 0041 item 12, audit S4). **A cycle that holds a marked edge is
   refused** (a new tag, at a conversion site on it: "recursion through a function pointer"; the first such site in
   source order, and no `missing_decreases` beside it), before the implied instance measures are settled, which would
   else give it one: the dispatcher has no measure and a function type takes none.
8. **What this unit did not convert** (answers 714 and 715). The danger is a `static` local: no contract can name one,
   so a call that may reach its function must take the implicit atom itself (record 0041 item 12), and a foreign
   function reaches this unit by a name it can link to or by any pointer it was ever given, whatever its type.
   - **The escaped functions** are (a) every function the unit converts (every function that has a number: item 2) and
     (b) every function with a verified body whose name has no internal linkage, `main` apart (record 0041 item 3 (d)).
     A second name for a function with internal linkage would make it escape unseen: `#pragma weak pub = count` was accepted, and a wrong `check` of a `static` local verified
     (question 832; `internal/pending/m4.7/s7/orch/weak`). **Every `#pragma weak` in a verified file is refused,** in every form and position (a macro in it, which clang expands and the front end does not, one before the definition, a C++ mangled name: each gave or replaced a name unseen), and so is every `#pragma redefine_extname` (without a macro it was refused; `#define F one` and `#pragma redefine_extname F two` renamed the call unseen, and a wrong `check` verified), as an alias attribute and an `asm` are. **Three more ways past the front end** (question 836, Audit P; each
     verified a wrong `check`, each is refused): a local `register` variable with an asm label (two variables in one register: gcc); `#ident` and `#pragma ident` in a verified file, since gcc copies the string into the assembler's text and a quote in it lets any directive follow; and a declaration in a verified file, with C linkage, of a name that the languages reserve
     for the compiler (`__` or `_` and a capital letter first): in C++ it can be the mangled name of a `static` function (`extern "C" int _ZL5counti(int)`), and a definition of a compiler's helper (`__divti3`) replaces an operator, a `static` one of a C file too (gcc binds its own calls to it), and a variable of that name in C++, which no compiler mangles. So the rule is about the symbol: every C function and file-scope variable, `static` ones included; in C++ a function with C linkage, every function with internal linkage that is no member (g++ leaves the name of a `static` function of an `extern "C"` block as it is, also where a typedef gives its type: Re-read F) and a variable of the global namespace. **A library function that a compiler calls by itself** (question 838, found at the close): gcc and clang write a call of `memmove` for a loop that shifts an array, and of others of `<string.h>` for loops and comparisons, whether or not the program names them; the names are reserved for the library (C 7.1.3), and a program that defined its own `memmove` had such a loop run it: a wrong `check` verified in a program of one file (`internal/pending/m4.7/s7/orch/memmove`; clang at -O2). A definition of such a name in a verified file is refused, vlibc's own were before. **And one that the compilers know** (question 839, Audit H): for some fifty names (`abs`, `isalpha`, `toupper`, `ffs`, ...) gcc and clang use the library's meaning in the place of the program's definition, or drop the call as one without an effect, at -O0 too: `int abs(int x)` that returns 0 for a negative `x` verified, and both binaries return 3 for -3. Their definitions are refused, right ones among them, since the names are the library's (C 7.1.3); so are those that the C library's start-up or the C++ runtime looks up by name (`btowc`, `stdout`, `getenv`, `_dl_audit_preinit`) and those that the linker defines (`_end`, `_edata`); and in C++ every definition that a program writes in `namespace std` (g++ folds a call of `std::move` to its argument: Re-read H2). Definitions only: a declaration means the library's function. Floating-point names are not on the list: cerastes has no floating type, and a compiler does not take a function of other types for its own. What reaches the linker is compared with nothing: a comparison of the object file's symbols with the names that cerastes knows is M8's.
     **Two more ways that the unit's own bodies did not show** (Audit S2; older than session 7; wrong `check`s verified in both). *The body of a specification function that is not read* (question 834): cerastes encodes a `pure` function or a predicate only where an annotation applies it, but for the compilers it is an ordinary function that another file can call, and its body may call or convert an internal function. So the body of every specification function in a
     verified file, read or not, is refused where it mentions a function that is none. A mention is a call, a name, or the address in a constant, the initializer of a declared variable, an aggregate, a constructor or a destructor included; the scan for global variables looks at the same places (`int *p = &g; ++*p;` in such a body changed a global unseen: a wrong `check` verified; a reference, a binding, a range `for` and the dimension of a variable array hid one too). Of variables, such a body names only its parameters, its automatic locals and this file's named constants: a variable of a system file is refused too, since a static member of a library template can hold the address of a private function (Re-read S2R: `&std::integral_constant<int *(*)(), slot>::value`, a wrong `check` verified). A name that is never evaluated counts too, in a `sizeof`, a `decltype`, a `static_assert` or an `if constexpr` (`static_assert(std::is_same_v<T, int>)` in a `pure` function that was accepted before: fail closed, no test has one, M8). A lambda and an `asm` statement in such a body are refused whole. What a read body refuses of the library's macros and builtins (`assert`, `errno`, `__builtin_trap`) an unread one refuses too. The scan runs last, when nothing else was refused, so that every other refusal keeps its text. *A C `inline` function with external linkage* (question 835): C leaves open whether a call runs the definition here or the external one of another file, which may call this file back; its contract is proved for the first only. Nothing here proves what the other definition does, and the encoder asks more of a function without a body than its contract: the `static` locals it may reach, the callbacks it may call (`inline void run(cb_fn *f)` whose other definition calls `f` closed a recursion unseen: `internal/pending/m4.7/s7/orch/p5`), a predicate that the other file may define differently. So such a function with a body is refused in every C file (write `static inline`), specification functions apart: code cannot call one. In C++ an `inline` function has one definition: a file that breaks that rule is trusted.
     **A contract that other files can read names no object that each file has for itself** (question 841; found by Audit Q1/Q2 of session 8 for a function's name, widened to variables; older than this row). A header with `static int counter;` and a function whose contract speaks of `counter` gives each file that includes it a `counter` of its own: the file that defines the function and the file that calls it both verified, and gcc and
     clang contradict the caller's `check` (`internal/pending/m4.7/s8/orch/static`; the same with `r == inc` for a `static inline` function, with `r == &slot`, and through a function type's contract). *The contracts:* of a function without a body, of a function with external linkage that has one (`main` apart), and of a function type; those of a function with internal linkage are this file's alone. *The rule* (as Audit 841 completed it, `auditor-report-5.md`): a variable or function whose linkage is not external, **or that the compilers keep in each file though the front end calls it external** (C++: a variable whose type has no linkage, an unnamed class or enumeration, or stands in an unnamed namespace, at any depth of the type; a name counts only where an ordinary `typedef struct { ... } T;` gives it, not one from `typeof` or an alias, which the front end takes and the compilers do not: Re-read 841R), may be named in such a contract
     only where the name in the contract and every declaration of what it names are written in the primary source file itself: by the position in the text and by the origin of a macro's token, compared by the file's record; a position that is not known counts as outside. Else the contract is refused at the name (`unsupported_annotation`). The place of one declaration would not do (the advisor, `advisor-report-2.md`): a header's `static int slot;` declared again in each `.c` file has the `.c` file's position; a `static` written above the `#include` is named by the header's contract; a macro of the header writes its text into both files.
     *What a contract names* is what stands in its clauses, the count of an `owning(N)` among them, and what the bodies and the default arguments of the specification functions that it reaches name, in turn, each name judged at its own place. A predicate or a getter over an instance is entered only for a C++ `inline` function: no other file can read an instance without the function's body (0069 item 4), and a header's predicate that names a header's `static inline` function stays usable in C. *Not counted:* a named constant, and an element of a `const` array of integers or characters, which stand for their values (an array of functions is counted), and a specification function, which means the same in every file; **unless the contract that names it stands outside the primary file and the declaration of the constant (one without external linkage), or the function's body, stands in it** (each file then writes a value or a body of its own above the `#include`), which is refused (the constant: found while building; `edg-backend-c-report-1.md`, "Decision needed"). The check runs where nothing else was refused, as question 834's scan does, so every other refusal keeps its text; it reads the operand of `sizeof`, `typeof` and `decltype` too. *Still trusted,* and on the page (**question 842 is answered: items 25 to 30, "Amended by S18", refuse what a `.c` file writes above a header's include or completes behind it, and item 29's list takes the place of this one**): a contract written in the `.c` file about that file's own `static` (two files that each write one, or one file compiled twice, are compared by nothing); and **a header whose text means something else in each file because of what stands above the `#include`, the language or the options the file is compiled with, or how the header is reached**: a macro (also one that writes the name into a header's macro), a type, a contract type, a `using` or a namespace alias, a constant that the header's own constant or structure is built from, an `inline constexpr` one with another value in each file (which breaks C++'s one definition rule), an include that differs per file, `sizeof('a')` in a C and a C++ file, `__INCLUDE_LEVEL__`. The verification of one file cannot see that another file writes something else there; this is one principle and no closed list (M8's comparison of contracts between files; M6 must let this walk enter predicates and getters when it lifts the refusal of an instance in a contract without a body).
   - **`fnptr_ext_<k>`, for every K,** counts, for atoms, as calling every escaped function: it, the dispatcher and
     every caller through K carry their implicit atoms (each function's whole set: its own `static` locals and those of
     all it reaches). So a call through a pointer never leaves such a local's value known.
   - **A function used only through its contract** (without a body here, and neither `pure`, a predicate nor a lemma;
     vlibc's apart) counts, for atoms, as calling every escaped function: (a), because it may call a pointer it was
     given earlier (`set_hook(cb); … fire();`), and (b), because it may call this unit back by name (**question 717,
     the owner's (a)**, 2026-12-21). The second holds in every unit, function pointers or not: until Part X builds it,
     an exported function with a `static` local that calls a declared-only function, which calls it back, verifies a
     wrong `check` of that local (`internal/pending/m4.7/s1/orch/`; record 0041 item 12's sentence that a caller
     without a body "only loses the two-call report" is wrong when the owner of the local is what called it). The
     programs it changes are listed by rule before the code; an `expect:` line among them is the owner's.
   - **A function without a body whose signature mentions a pointer to K** (as a parameter, a result, or through a
     pointee or a member of one) is called as any declared function is, by its trusted contract, which may compare the
     pointer. It counts as calling through K: its callers get item 7's marked edges, so a cycle through it and an
     implementer is refused, and it carries the `static` locals' atoms that `fnptr_call_<k>` carries. **So does a function type whose signature reaches a pointer
     to K** (through a pointer to a structure with such a member: item 9 opened it): `fnptr_ext_<k1>` is such a function, so a caller through K1 gets the marked edges to the implementers of every
     type that K1's signature reaches; for both, a function type met in a parameter is followed through its own signature in turn (what it is given can store a function where the caller's object is read again), a result is followed one level (Audit C, F1: `run(&o)` with `run` a pointer another file made, `o.cb = f`, verified a recursion that the same call of a declared-only `run_it(&o)` had refused).
     **What such a function or type can call goes by what its contract grants** (the re-read's S1; a commit of its own after the predicate's): it can call a function pointer only if it can read it, so a K counts when a cell of it lies, at any depth by value, in an object that an atom of the `requires` gives (`owns`, `reads`, their ranges, `owns_block`; a parameter's
     pointee, a place through a load, a global the contract names; an `owning` member is followed, any other pointer is not), or in a parameter passed by value; `cerastes_live` gives nothing, and neither does a plain type, whose every implementer Silicon proves against the empty contract (a declaration without a contract cannot be called: record 0011 item 5, question 747). For every K2 found, what K2's own `requires`, `ensures` and result give counts in turn. The result is read by its type, one
     level. Where an atom cannot be read positively, the walk by signature stands. Without this an operation of a table that calls a sibling (`my_read(o, d) { return o->status(d); }`) was refused though `status_fn`'s contract does not let it read the table; with it a global that the contract names is seen, which the signature does not show.
   - A method without a body carries `static` locals' atoms only, in its `requires` and its `ensures` alike (a
     `noreturn` one in its `requires` only), never a string literal's or a read-only object's group: those never
     change, so the caller's own hold is right.
   - **The blocks they bring** (settled with the advisor, session 2). The atom of an `owning` `static` local, or of one
     with an owning member, brings its block. On a method without a body, `f__wf` draws none of record 0054 item 2's
     rows for contracts without a body (the tie, the partner's guard, the pairwise assert) for a block site **rooted at
     a `static` local** (`Global::owner` set; never keyed on the atom's implicit mark, which a written contract can
     carry too, nor on "rests on a global"), and states nothing in their place. 0054's reason is that nothing checks
     such a contract; here every store to the local and every hand-over of its block happens in a verified body of this
     unit, which holds the atom and proves the clause at its return, and no contract can name the local, so the clause
     ties its value to nothing. The same holds of record 0045 item 5's pairwise assert between permission atoms, where
     one of the two sites is rooted at a `static` local: a local nobody hands out (below) is not what a foreign
     function returns, and a handed-out one that a loaded output could be is refused.
   - **The amount lent for an object the callee keeps.** The prover cannot tell the block of an object from that of a
     `static` local the caller holds, so at a call that takes an object for good (`obj_delete(p)`), of a function that
     carries `static` locals' atoms, with a body or without, the ghost amount lent for the object leaves out the
     caller's own share of each such local. Without it every such call beside an escaped `static` counter was a false
     `permission` error (Audit X, round 2). The amount is a ghost argument and each of its rows is asserted: it changes
     what can be proved, never what is assumed.
   - **Handed-out `static` locals** (Audit X, settled with the advisor, session 2). A foreign function can hold a
     permission on a `static` local of this unit only if a function of this unit gave it: the local is **handed out**
     when a function with a verified body can cover one of its own output atoms with the local's implicit atom, decided
     by the lowering's own test (`cov_of`, record 0052 item 2, "Covered": an `owns`, `reads` or `live` output on the
     result or on a formal, the whole object or a scalar leaf: `return &s;` under `ensures(r, owns(*r))`). (No body
     that verifies hands one out through a formal was found; the test counts such a function by type all the same.)
     There is no other way out: an argument `&s` (or the address of a part of it) under `owns` or `reads` of a function
     without a body, or through a pointer, is an error at the call, because the callee carries the local's atom too (for a local that only `main` reaches it does not, and item 19's rule on an address that leaves applies);
     vlibc's routines, `pure` functions, predicates and lemmas keep nothing; a global, an out-parameter and a member of
     a returned structure are no covered outputs. So **on a method without a body only handed-out locals cover an
     output atom** (amends 0052 item 2a): beside one, the caller has `owns(*r)` only where `r` is not that local;
     beside a `static` local nobody hands out (a counter, a buffer) it has the atom as before, and may conclude that
     `r` is not that local. The dispatcher hands nothing out (an implementer's own body does), and **its output atoms, which
     only a contract type gives it, are covered like those of a method without a body: by handed-out locals only** (question
     737, Part B; Part A let every local of the type cover them). Its body proves the wider promise: an implementer that could return
     the local under its own output atom is what makes the local handed out.
   - **A handed-out local is refused at its declaration** (`unsupported_declaration`; home M8; the message names the
     way out, a file-scope variable) where a method without a body carries its atom and one of these holds. (A) The
     local brings a block: its address is in other hands, which may write it while they hold the atom, and in another
     unit nothing proves the clause (question 725, the owner's (a)). (B) Whether or not it brings one, its atom can
     cover an output atom of the method without a body itself, whose contract hands over a block under that output
     (`owns(*r) && owns_block(*r)`, or an owning field of `*r`): the lowering drops the block of an output that an atom
     carrying the block covers, and a method without a body has no return at which it would be reported. (Since S16 it drops no
     other: record 0055 item 3, "Amended by S16". Where the local's atom carries no block the clause now stands, so there the
     refusal is wider than it must be; it is kept, fail closed, M8.) (C; **widened by item 19:** an output of any other type refuses the local too) **An output atom of the method could be
     the local or a part of it, and the cover cannot say so**, stated as an allow-list: for each output atom of the
     method whose pointee type is the type of the local or of any sub-object of it (at any depth, elements of arrays
     included), the atom is reached through no load, and `cov_of` lists every sub-object of that type (the whole
     object, or scalar leaves with no array element of the type); else the local is refused. Without (C) a function of
     another unit returns `&where()->in`, an element of an array member, or `&s` itself through a pointer it stored
     (`owns(**r)`), and a wrong comparison verifies here (Audit X, W1: older than this row). **The type test of (C)
     reads any two integer types of the same width as one type, enumerations included, at any pointer depth** (Audit X,
     rounds 3 and 4): C converts `enum color *` to `int *` without a cast, and gcc's default flags let a function
     return an `int *` as an `unsigned *` (a `char *` as an `unsigned char *`) without a diagnostic, so a function
     defined elsewhere can return the address of the local under the other type. Such a match is never listed by the
     cover, which goes by exact types, so the local is refused. **It reads two structures as one type too when neither has a
     tag, or both have the same tag, and their members correspond** (the same number, in order, the same names and
     bit-field widths, member types that the test itself reads as one, and two arrays of such elements whatever their counts,
     since a flexible array member in the other file matches each; question 736, session 3's Audit F, point 5): C calls
     both compatible with one type of another file (C 6.2.7), which then returns the `static A` as a `B *` without a cast
     or a diagnostic, and a wrong comparison verified, before this row too. The rule holds in C++ as in C, whatever the
     linkage: a C file behind an `extern "C"` declaration sees one type there too. Two structures of different tags stay two types: C does
     not call them compatible, and compilers treat the two as not aliasing (through a `void *` one can still be returned as
     the other with no diagnostic: question 738). **From Part C on, when a cell can
     hold a function pointer, the test reads two function types as one when their result types are one by the test, whatever
     their parameter lists**, in C++ too (question 743): two prototyped types are each compatible with a C17 file's `int (*)()`,
     and gcc returns one as the other without a word (probed: `internal/pending/m4.7/s3/il-analyst-c-report-2.md`, part 3). A
     range atom and a predicate instance in such an `ensures` are refused today; the row that accepts them extends (C).
   - **A `static` local that is itself an array** is never handed out by this test: its implicit atom is a range atom, which covers no output. A function that returns the address of one of its elements under an
     output atom cannot verify (it would have to give the permission and keep it), so nothing false is proved; today the error comes with an internal check beside it, for an array of integers too (M8). A `static` structure that holds an array is handed out as any structure is, and refused by (C).
   - One helper, used by the lowering's `cov_of` itself, decides "handed out" and the allow-list for the encoder, which
     reports, and for `check.cpp`, which recomputes both behind it. A function with a body that calls a declared-only
     function carries every escaped local, so by type its own outputs hand them out: one wrapper with an `int *` output
     makes every escaped `static int` count as handed out (conservative).
   - **Not detected: a recursion that closes only through a foreign function** that calls back a function of this unit,
     by name or through a pointer. Record 0013 item 5's limit is widened to it ("or when another unit hands this unit a
     pointer to one of its own functions, or calls one it was given"), and the Verifying page says so. The refusal of item 7 rests on the contract too: a function of another file that reads what its contract does
     not name breaks the trust every contract without a body has.
   - Library routines carry nothing: no routine of vlibc that returns calls program code (`abort`, `exit`, `_Exit`, the
     allocators and `<string.h>`). A routine that could call program code gets no contract before this rule covers it.

**Cells, arrays and results (Parts C and R)**

9. **Cells.** A function pointer may be a structure member, a global, a `static` local, a local whose address is taken
   and a member of a heap structure, and the pointee of `owns`, `reads` and of a pointer to pointer. Its cell is
   `v_fn_<n>_<name>: Int` with its flag `d_fn_…`, numbered as an enumeration's; an atom over it has no range conjunct;
   zero is null in every zero fill (`calloc`'s view: record 0047 item 2's platform assumption, stated for function
   pointers too). A static initializer `= f` is a conversion site at the declaration and a known value leaf;
   `program_start` states it as it states an integer's. An unknown global (record 0041 item 3) holds an unknown value,
   which item 3 covers. **The enumeration is the model:** where a cell of an enumeration is accepted and the path is the same code, so is a cell of a
   function pointer, with these exceptions, each refused at its C line (settled at Part C's start, session 4; fail closed):
   - an array on the way to the cell (of function pointers, of `K **`, of structures that hold one by value), and every subscript, step and range over a
     `K **` or over a pointer to a structure that holds one: Part R; a counted heap block of either: M8. An array of pointers to such structures holds no such cell and is accepted.
   - a `const` cell: a `const` global, `static` local or member, a member of a `const` structure, a `const` local or parameter whose address is taken, the pointee of `K *const *`: S15.
     (Two of these open in session 5: a `const` array, item 10; and **a parameter or a local of type `K *const *`**, question 749, item 10's last point. Every other `const` cell stays refused.)
     Reading `p->cb` through a `const struct s *` is accepted: the object is not `const`.
   - **a pointer to a cell never changes its K**: the front end says nothing when a `K1 **` is given for a `K2 **` (P94 (a)), so the encoder compares the two at every argument, assignment, initializer, `return`, arm of `?:`, `==` and
     redeclaration, at every depth, and `check.cpp` does behind it. A conversion of a `K **`, or of the address of such a cell, to `void *`, `char *` or another pointer type is refused, and so is a byte copy (record 0075: `memcpy`, `memset`, `memmove`, `memcmp`)
     over a cell or over a structure that holds one: the bytes would carry a value to a cell of another K.
   - a function type that takes or returns by value a structure that holds a pointer to a function: M8 (a pointer to such a structure is accepted, the structure the type is a member of included).
   - a list or tree node, and a node's `owning` payload, that holds one (cerastes writes a predicate over them): until the predicate's commit (below). An `owning` pointer to a structure that is no node is accepted.
   A function that returns a `K **` is accepted, with a body or not: that is an object pointer. A single heap cell is accepted (`malloc(sizeof *p)`), and so are `owning` and the initialization markers on a `K **`, as on a pointer to an enumeration.
   A C typedef of a function *pointer* that is declared twice, once over a contract type and once over the plain type of its signature or over another contract type, is an error at the second since M5b's pin move (question 744; behind item 12); so is a function typedef declared twice whose parameters differ only in the function type of a table's elements (Audit T). Until then the front end kept the first declaration
   in silence, and the contract in the other one was asked of nobody. **Two files that each declare such a typedef once, in their own way, still read two contracts.** **A user predicate over a structure with such a member** is accepted
   (question 722, the owner's (b), 2026-12-21; a commit of its own after Part C): the block atom states no range for it, as for a `bool`, and **a value clause may be `p->cb != NULL`**, without
   which a callback the predicate holds could not be called after an `unfold`. One per member at most, several members allowed; it stands after the block atom and after every nested instance, beside the clauses over a getter of the nested instance in either order (a nested instance after it is
   refused), and under the predicate's guard. The reader takes the field of the parameter and a null pointer constant of a function pointer's type, either side first, whatever spells the constant (`NULL`, `0`, `nullptr`, `(fn_t *)0`: one IL node); the bare member, `!`, `== NULL`, a function's name, two members compared, `(*p).cb` are refused
   (question 743; 740's third line; **item 24 opens `== NULL`, a function's name and the getter below**). `fold` owes the clause by a row of its own, category `fold`, under the guard; `unfold` gives it; while the instance is folded nothing sees the callback: a getter that reads it is refused, and `plain()` (record 0062: which predicates the direct form and a getter's pointer uses take) does not count such a clause,
   so both read a predicate that has only these as one over a structure without the member.
   **A list or tree node, and a node's `owning` payload, may hold one** (decided in session 4, with the predicate's commit; 700): the predicate cerastes writes for the node holds the cell and its flag and states nothing about the value, so a call through a node's callback needs its test, and a `calloc`ed node's is null. No contract can say more of it (a
   user predicate can). Refused on a node as an enumeration's are: `K **`, an array, a structure by value, a `const` or marked member.
10. **Arrays.** An array of function pointers is accepted where an array of object pointers is (automatic, global,
    `static`, member), with initializer lists (each element a conversion site), range atoms over `K **`, and
    quantifiers whose `pure` function takes the array as a pointer to its elements and reads an element only to compare
    it (`t[k] != NULL`; in a contract, as record 0061 has pointer elements). **A `const` array of function pointers**
    is read-only storage as record 0075 item 11's integers are: its holders know each element's value by per-index
    rows, so `table[i](x)` needs only the index in range and non-null elements. A mutable table gives its reader
    nothing but the type: non-null is stated by a quantifier.
    **Settled at Part R's start** (session 5, before code; from the two models' behaviour, `internal/pending/m4.7/s5/edg-backend-report-0.md`):
    - *Two models.* A form over an array of function pointers, of `K **`, or of structures that hold one by value is accepted where **both** the array of enumerations (whose cells these are) and the array of object pointers
      are accepted and the path is the same code: so also a matrix (`K *t[2][3]`: a table by state and event; automatic, global, member, row parameter) and an array compound literal (`(K *[]){f, g}`), subscripts, steps, differences and ranges over a `K **` and over a pointer to a structure that holds one.
      What both refuse stays refused with its text: a designator in an array's initializer, a counted heap block (M8), a user predicate over a structure with an array member and a list or tree node with one (M8), a **range** atom over a global or a member array by name (the whole-array atom, `reads(table)` and `reads(p->tab)`, is accepted, as an enumeration array's is), a range over a `K *` itself. An element draws no pointer-use row (`lifetime`), as an enumeration's does not.
    - *Markers and `owning`:* an initialization marker on an array of them, and on a pointer to its elements, and `owning` on a `K **`, are accepted as both models accept them ("Not built" refuses them on a function pointer itself).
    - *The read row* (Audit K, session 5): the `ensures` of a read range over such elements says `v == v` of each cell, which is no fact: without a term that reads the cells the prover loses a `const` table's known values in a caller that lends it twice in one full expression (an integer's range row reads them by accident).
      A table held whole (`reads(table)`, `reads(p->tab)`) has no such row: lent twice in one expression its values are lost, a false alarm (a range over `bool` elements has the same one since before this row; M8).
    - *No fact from the type* is written about an element's value (item 2): no range conjunct under a quantifier, in a loop's rows, in an unknown global's; zero is null. The values that an initializer gives (item 9's known leaves, a `const` table's per-index rows) are written as an integer's are.
    - *K of an element* is read from each declaration's own type at every array level; the composite type of several declarations can carry the later spelling and so lose a contract, as item 1 says of scalars. Every declaration gives the same K, else `annotation_mismatch`.
    - *Quantifiers.* The `pure` function's table parameter is `K **`; it compares an element with a null pointer constant, or two elements of one K, or takes one as a condition, and nothing else: no parameter, local or result of type K, **no designator** (`t[k] == inc`: it would make `inc` an implementer inside a specification function), no ordering, no call; the bound variable is never a K. Such a quantifier stands in a contract, in a loop invariant and in a `check`. The `check` is an exception to the
      two models (pointer elements are refused there: record 0061's rows read integers and booleans, question 259), by item 9's rule that the enumeration is the model for the cell; it stands only if 0061 item 10's rows for such an element are an enumeration's with no line of their own, else it is refused.
    - *The C front end folds an element of a `const` table* at a constant index (`table[1]`, `table[1](x)`, a static initializer) to the function's address or to a null constant, with the subscript as the constant's source tree. That is read as the element (record 0075 item 11 (d) and (e)): the table is the variable that the tree names (its entity, so a table that shadows another is itself), the index one literal in range, and
      the value the table's own initializer's, with which the folded constant must agree, else an internal error; its K is the table's; it is no conversion site. **The rule is the same for a function's address and for a null constant:** a constant of either kind whose tree reads a `const` table in any other way (`*(table + 1)`, `table[3 - 1]`, a comma, `?:`, an index out of range) is refused, never read as a plain null (a null that nobody looks at would hide a read past the end).
      A folded element of a local table (a C++ `constexpr` one) is read as 0075 item 11 (f)'s ordinary element or refused. **A table's values are known once every function has a number**, so a contract that reads a folded element is refused; so is a static initializer that stands before that point. (What is folded is the front end's choice: probed, `requires(table[1] != NULL)` alone is not and is read as any element, `x > 0 && table[1] != NULL` is and is refused. No index out of range is ever folded in C or C++: probed as a value, a callee and under `!=`.)
    - *A `const` table with an external name* can be read by another file with no atom, so a contract does not show that a function of that file may call its functions: stated on the page with item 8's limit.
    - **A pointer to `const` cells** (question 749, the owner's (a), 2026-12-23; a commit of its own after Part R's): `K *const *` is the type of a parameter or of a local whose address is not taken, and there only (no member, global, result, element or pointee of a further pointer; a `const` further up, `K **const *`, is an object pointer's own and is accepted as one). It is read as `K **` is, under `reads` and `cerastes_reads_range` (and a quantifier); a store through it is the front end's error, and no conversion takes the `const` away (every cast of a
      `K **` is refused, item 9; `K *const *` where a `K **` is expected is refused in both modes, whether the front end says something or adds the conversion itself: 0028 item 1, 0040 item 2). An `owns` atom over it is refused as one over `const int *` is (0040 item 2, 0060 item 3). The parameter is a function's, with a body or without, and that of a quantifier's `pure` function (a function type's too since item 21) (a quantifier's argument may add a pointee's `const`, record 0061 item 3, and never drops it, so a quantifier over a `K *const *` needs a function that takes one). The local takes its value from its initializer; a later assignment and steps follow the integer model. The comparisons of K, the grants walk and rule (C) see through the `const`. A `const` table decays to it as the argument of a read range or as the initializer of such a local, on record 0075 item 11 (c)'s path, half of the held share lent; a table without `const` may be passed for it as an `int *` is for a `const int *`.
11. **Results.** A function may return a function pointer; `return f;` is a conversion site; its contract may compare
    the result (`ensures(r, r != NULL)`). `pick(k)(x)` is item 6. K is that of each declaration's own result type; a `return` of a value compares K as every other site does. Such a function is itself never converted to a pointer (a function type with a function-pointer result is not built).

**The fork series and the pin (Part B)**

12. **The series** (branch `cerastes-fntype` from `f6ef17b29e`, five commits, tip `0fb5ec0fc8`, cerastes's pin since
    Commit 3; tests in C23 and C++20 under test attributes, no `cerastes` string in EDG; merged into the fork's `cerastes` as
    `c7c4769bca` after its suites on the box and Audit F; `internal/upstream/attribute-registration.md` §5.16). A new registration flag,
    `RAF_TYPEDEF_FUNCTION_TYPE`: an entity-attached attribute that has it may also stand after the parameter list of
    **the function declarator of a typedef declaration at file or namespace scope** whose declared type is that
    function type, with a prototype, written `F(params)` with no parentheses around the name, the only name the
    declaration gives. It stays on the routine type, its arguments are parsed with the parameters in scope, and the
    result name is allowed with the scopes a function's `ensures` has. A later declaration of the typedef must repeat
    an equivalent list, also when one of the two has none, else it is an error (the typedef keeps its first type, so a
    different contract would vanish). Two typedefs of one name that C++ lookup merges (a using-declaration after a
    typedef, two using-directives) are not compared, and the declaration then shows one of them only: the other's
    contract is nowhere on it (P94 (d)). So in C++ **cerastes refuses a contract type beside another function typedef or
    alias of the same unqualified name and the same function type**, wherever the two stand in the unit, used or not (the
    IL keeps every typedef); two of different signatures never merge (question 735). **A copy of the routine type that keeps
    the contract without its typedef** (a GNU attribute of the function type on a declarator or on a second typedef, a member
    function declared through the type, a composite type) is refused too: the reader looks at the attributes of every routine
    type it reaches, and takes K only from the typedef whose own declarator wrote them (Audit F, S1). Everything else stays #1835: a typedef of a pointer to a function, an alias-declaration,
    a block-scope or member typedef, a template, several names. The macro `EDG_TYPEDEF_FUNCTION_TYPE_ATTRIBUTES` says
    that the front end has it. cerastes sets the flag on `requires` and `ensures` only, **in the commit that lands the
    reader** (the pin moves first and changes nothing). **A function declared through a contract type is refused by
    cerastes**, read from each declaration's own type: the routine's type after a definition no longer shows it.

**The fork's rules for typedefs and for structures completed later** (amendment of 2026-12-26, M5b's pin move; items 9 and 12; questions 744 and 745, the owner's (b) for both)

- **A redeclared typedef keeps every contract inside its type.** A typedef declared again (an alias-declaration and an alias template too) whose type differs from the first one's in a contract of a function type **anywhere
  inside it**, behind pointers, references, arrays, member pointers, parameters and results, is EDG's error #3607 (`attr_redeclaration_mismatch`), at the later
  declarator with a note at the first declaration. Before, EDG kept the first declaration's type and the second one's contract was gone: `typedef int (*FP)(int);
  typedef first_fn *FP;`. Two spellings of one type, and equivalent contracts written on two typedefs, are accepted. Where the two types cannot be compared place by
  place (a type that depends on a template parameter), the error is given when either side has a contract. Feature macro `EDG_TYPEDEF_REDECLARATION_ATTRIBUTES`; no IL change. The known limit of item 9 is gone with it.
  **What stays silent in EDG and is refused by cerastes:** a C23 redefinition of a tag whose member differs in a contract
  (`unsupported_declaration`; it needs this check or its own when M8 opens it); a structure defined in a block; every template.
- **In C, a contract can name a structure that is completed later** (from the pin move's Commit 2, which sets the flag). (Completed by the `.c` file, over a contract that a header wrote, it is refused: item 27.) An attribute with the flag `RAF_INCOMPLETE_PLACE_OPERANDS` (0x20; feature macro `EDG_INCOMPLETE_PLACE_OPERAND_ATTRIBUTES`; cerastes: `requires`, `ensures`, and `decreases` for uniformity only: a measure holds no permission, and every form tried stays refused, Audit F) can pass, in C, a place `*p` of a structure or union type
  that is incomplete there to a function declared with `...` (`cerastes_owns`, `cerastes_reads`, ...): `struct w; typedef void cb_fn(struct w *self) CERASTES_REQUIRES(cerastes_owns(*self));
  struct w { cb_fn *cb; int n; };`. The argument is read where it is written, and every name in it means what it means there; only the completeness of the type is
  checked later, at the end of the unit: a type that is never completed is the same error as before, at the operand. The IL is the one of the same contract written after the structure.
  **Not opened, on purpose:** (1) **a member** (`self->n > 0`) before the structure is completed. Reading the contract late would open it, but the contract would then see the declarations that
  follow it, and some change its meaning without a diagnostic (question 1019). (2) **C++**, where the completion can change which function the contract calls (a base
  class, a conversion function, a friend found by its argument) or what `*(D *)p` is; `cerastes::owns(*p)` accepts an incomplete type already.

**An instance over a place (Parts N1 and N2; amends records 0069 and 0070)**

13. **The form** (answer 701; amends 0070 item 2). In a function's `requires` and `ensures`, the argument of an
    instance of a user predicate may be `*n`, with `n` a parameter whose type is a pointer to **exactly** the predicate's parameter type (another pointee type is the front end's error in cerastes's configuration, and a compiler-generated cast between two pointer types is never read through), **when an unguarded
    `cerastes_owns(*n)` stands earlier in the same clause list** (the encoder refuses any other order: Viper finds such a contract not well formed). It is the instance of the value the cell holds in the state the clause is read in: at entry for a `requires`, at the return for an `ensures` (after `*n = next` the function owes the instance of `next`).
    *The place is read from the IL's node*, the indirection of the parameter itself (`*n`; in C `*&*n` is folded to that node, in C++ it is kept and refused), never from its lowered form: `n[0]`, `*(n + 0)`, `**pp`, `*g` of a global, `*q` of a local and `cerastes_old(*n)` are refused.
    *One clause list at a time:* a list with the place instance holds `owns(*n)` before it. **The other list may hold the same `owns(*n)` alone**: unguarded, once, with no instance of any predicate beside it (amends 0069 item 4, whose reason, two liveness lines on one cell, is about one state; two lists are two states). So a function can make a list at `*n` (`requires(owns(*n))`, `ensures(owns(*n) && nodes(*n))`) and give one
    up (`requires(owns(*n) && nodes(*n))`, `ensures(owns(*n) && *n == NULL)`). In such a list a bare `g(*n)` is refused. No other atom stands in either list. **The two lists name one place:** beside a list with the instance over `*n` the other holds the same pair, the lone `owns(*n)` or no instance and no atom at all; an instance over another parameter's place, a plain one or the result's in the other list is refused (Audit N: no wrong program verified with one, and no program asked for it; M8). *Which cell:* the one the parameter named at entry, as for every place of a parameter in an `ensures`, also where the body assigns `n`.
    *A getter* may be applied to `*n` (`g(*n)`, `cerastes_seq_len(g(*n))`) where its own list holds the instance, `cerastes_old_value` of such an application in an `ensures` and the measure where the `requires` holds it (T: the chapter's filter says the list did not grow; P); the old value is the whole expression, the read of `*n` included, in the entry state.
    *One instance* (**amended by item 22:** two): a clause list with an instance over a place holds no other instance, of any predicate, over a parameter, a place or the result (question 801). Anything else of "Not built"'s by-reference list is refused, `cerastes_unfolding(P(*n), E)` in every position and a getter over `*n` in a loop invariant or a `check` among it.
    A function with an instance in its contract, plain or over a place, satisfies no function type: a contract type cannot give one (713), so its conversion is reported there (`function-type`, with `permission` where its `requires` has the instance, `leak` where only its `ensures` has).
    Two limits that a user meets, both fail closed, the same for a plain instance: a function with an instance that has a `static` local, or calls (through a pointer too) what may reach one, is refused, since the local's atom would stand beside the instance (0069 item 4); and a function that makes a list at `*n` needs a cell that has a value, since `owns(*n)` asks for one (write `NULL` first).
14. **The atom beside it.** The rule that no atom stands beside an instance (0069 item 4: two liveness lines on one
    cell would make the `requires` infeasible and the body verify vacuously) admits exactly item 13's `owns(*n)`: its
    liveness line is the cell's block's, the instance's is the pointee's, and item 16's row refuses the one case where
    they meet. Every other rule that leans on "a contract with an instance has no atom" is looked at with it (0069 item 4, 0070 item 11: a loop that carries the cell while the instance stays in the frame; the amounts lent for a liveness cell that the function holds as the instance's unit; the function's end).
15. **The address of a link as an argument.** For a callee that holds an instance over the place of its parameter, the
    argument may be `&v->m` (`v` an unmarked pointer variable whose address is not taken, or a parameter; `m` a pointer
    member of exactly the predicate's parameter type). The cell is matched by `call_atoms` first, then the instance of its value. `&(*n)->next` (VeriFast's spelling) is refused with a text that says to read `*n` into a local first.
16. **Rows.** The unit is 0070 item 3's with the cell's value as `a` (the nullable guard included; never an unguarded
    liveness `acc`), written over the cell's own text, with no temporary. At a call and at a return: the atom's rows
    first (so the cell's permission is shown before it is read), then the separation row, then the instance's rows. **The
    separation row compares liveness cells** (`*n != NULL ==> lvloc(block_of(*n)) != lvloc(block_of(n))`) at each call and
    return, category `permission`; an infeasible `requires` can be established by no caller, and the row gives the
    failure a category. (With one instance in a list this is the only pair; a list with two needs a row for each place against each instance: question 801.) The leak exemption of a returned instance is a
    snapshot of the cell's value, taken at the return after those rows, and the bound of one instance per value (`perm(P(x)) <= write`) stands beside it. No row is keyed by a parameter index for a
    loaded argument. A recursion that leaves the list at `*n` as long as it was fails `termination`.
17. **The address of a local** (Part N2; answer 716; S62 (e) of session 5: the rows are item 16's, over the local's cell, with none of their own). The argument of item 15 may also be `&x`, `x` a pointer local of
    the caller (no parameter, no `static`, no marker, not `owning`). `x` is then a memory cell (record 0032), and the instance, `fold`, `unfold`, an argument by value (`nodes_dispose(x)`) and the caller's reads take
    `x` as the value its cell holds at that point, read anew at each statement (one copy per statement, never one per variable); its address is taken only as such an argument (a check over the whole body; `check.cpp` repeats it). A call that returns an instance may
    give `x` its value (`x = create();`, and as its initializer), read as the call into a temporary and a store. Refused: a loop that carries an instance or folds one in a function with such a local (0070 item 11: both amended by item 23), a getter outside a loop's invariant and a `check` (item 23), `cerastes_unfolding` or a
    lemma over `x` (copy it into a plain local first), `&p` of a parameter, `&x->next`, `&x` for a function without an instance over that place, an `owning` list variable and every other use of `&x`.

**Diagnostics and pages**

18. One new error category, `function-type` (record 0011 item 10's tables, the harness's `DRIVER_CATEGORIES`, from
    which the lint's list is derived, `tests/README.md`, a section of "Error messages" with its must-fail example); one
    new rejection tag (item 7); every other refusal uses the existing carriers with a text that names the form and its
    home. Pages: "Annotations" (a contract on a function type; the sentence that forbids it), "Memory and ownership"
    (function pointers, their cells, `const` tables; an instance over a place), "Verifying a program" (what is trusted
    about a pointer this file did not make, the possible targets, the widened limit; the not-supported list), the
    tutorial chapter (Part D).

## Not built

Each form is refused at its C line and pinned; its home is M8 unless said.

- **Function types:** one whose parameter or result is a function pointer, `K ***` among its parameters; a marker or `owning` in a function type's
  parameter list, once a pointer to the type is used (a function declared through a marked typedef stays as 0042 item 4
  has it); a typedef of a function type with an array parameter (refused at the typedef, as today: write a pointer
  parameter); a predicate instance in a contract type's contract (713); `decreases` on a function type (so no measured
  recursion through a pointer); a contract on a typedef of a pointer to a function, on an alias-declaration, at block
  scope or in a template (the fork's refusals; M5, M7); a function declared through a contract type (`int_predicate
  f;`); a variadic function type; `functions.c`'s predicate families and predicate constructors.
- **A function whose contract holds a string atom** where the type gives none on that parameter (a plain type gives none): refused at the conversion, M8 (an implementer that needs no string of a type that has one is accepted).
- **Values:** a conversion between function types, to or from `void *` or an integer, a cast, `*f`; ordering and
  arithmetic; a designator of `main` (record 0041: `program_start` is reached once), of a `pure` function, a
  predicate, a lemma, a spec function, a library routine, a variadic or `noreturn` function, a function whose contract
  holds `cerastes_string` (a plain type has no string to give it), or of a function no direct call could name; a
  function-pointer parameter, result, local or call in a `pure` function (item 10's element comparison apart), a
  predicate or a getter (but item 24's clauses and getters), a lemma or ghost code (each reader refuses it itself, with the tag it has today for a type it
  cannot hold); one in a sequence or a measure; `owning`, the initialization markers and `not_invalidating` on one; a
  counted heap block of function pointers; the library's own callback routines (`qsort`, `bsearch`, `atexit`,
  `signal`: no contract, `void *`); C++'s own forms (references to functions, member pointers, lambdas, overload sets:
  M7).
- **An `owning` `static` local** (or one with an owning member) in the two shapes of item 8, where a method without a
  body carries its atom.
- **By reference:** an instance over any other loaded place (`nodes(s->head)` in a contract, `**pp`, an element, `n[0]`), in a
  loop invariant but item 23's, in a `check`, or beside `reads(*n)`; `cerastes_unfolding` of one; a third instance, or one of another predicate, beside one over a place; a list that gives up two places at once (item 22); the list predicates of `owning` fields over a place; a predicate
  loop beside `owns(*n)` but item 23's (two places in one loop, a getter over the cell as its measure); `fold` and `unfold` of `*n` directly; any use of `&x` but
  item 17's.
- **S15:** a `const` function-pointer object that is neither an array nor a local or a parameter whose address is not
  taken (a `const` structure of them included); a `const` matrix of function pointers, a `const` array of structures that hold one or of `K **`; `K *const *` anywhere but as item 10's last point has it.
- **Inside the row:** a form a later part builds is refused until its part lands, with a message naming it.

## Facts and the branches taken

**P94** (edg-backend, 2026-12-21, `internal/pending/m4.7/s1/edg-backend-report-1.md`; the evidence in
`internal/il-inventory.md`, "M4.7: function pointers"; `--il_display` and two readers at the sources of `6e27aaf7`, C23
and C++20):

| Probe | Found | Branch taken |
|---|---|---|
| (a) the type | in each declaration's own type the typedef survives from the pointer to the routine type, at every position and in every spelling; the composite type of several declarations loses it, for functions and for variables; `seq_shape` takes none of them, but a user's typedef of the header's own shape | item 1 as written, read from `declared_type`; the comparison extended to results and variables; a contract on the sequence shape refused |
| (b) the callee | a plain value expression at every form; `(*p)` one indirection whose type equals its operand's; no conversion node | item 6 as written; `(**p)(v)` pinned |
| (c) the designator | the routine, its address or the folded constant, the last in C too; many refused spellings fold to that constant and are told apart by its source tree only | item 4 with the source-tree rule |
| (d) under the series (session 3, before its merge; tip `59c521cb6e`, whose `src/` is the pin's; `internal/pending/m4.7/s3/edg-backend-report-1.md`) | the contract sits on the typedef's `tk_routine` entry, in written order, with record 0007 item 6's parameter levels and result name; every spelling reaches it through the typedefs of the declaration's own type (a C++ `auto` variable's through its deduced type); a redeclared typedef keeps the first entry and must repeat the list. Two silent losses: a function declared through the type (`T f;`), and two typedefs of one name that C++ lookup merges. No contract is accepted on any declarator but a typedef's (63 programs) | item 1's reader, unchanged from the plan; both losses are refused by cerastes (items 1 and 12); nothing more needed from the fork |
| (e) the graph's readers | three, all after the last body; no reader before; the VIR's own graph is rebuilt from the calls and sees the dispatcher | item 7's completion point, with no move and no pre-pass |

**S62** (the second il-analyst, 2026-12-21, `internal/pending/m4.7/s1/il-analyst-s62-report-1.md` and `-2.md`; Silicon
at the pins; the fixtures are cerastes's own emission of C programs that write the pointer as an `int` and the two
methods as C functions, with the range `requires` of the pointer's formal removed by hand; the times are measurements,
not guarantees):

| Spike | Found | Branch taken |
|---|---|---|
| (a) the dispatcher | the positives verify in 4 to 7 s: a type over integers, types that own, read and consume through a pointer parameter, one over `cerastes_old`, a reading implementer of an owning type; each of 31 must-fail twins fails at its own row and only there: an implementer that promises less (`postcondition`), requires more (`precondition`), needs or keeps a permission (`permission`, `leak`), a caller without `p != NULL`, `assert false` at every entry, in every branch and after every call; an exported function with a `static` local that calls through the pointer and then checks the local **verifies without item 8's atoms and fails at the `check` with them**, through a declared-only function too; one row of the dispatcher per clause needs `fp != NULL` as a `requires` entry of its own | items 2 and 5 to 8 as written |
| (b) cells, `const` tables (session 3; `internal/pending/m4.7/s3/il-analyst-c-report-1.md`; C23, the cells and the predicate clause edited into cerastes's own emission by hand) | 25 positives verify and 41 must-fail twins fail at their row: a member (automatic, global, heap by `malloc` and `calloc`), a global with and without an initializer, a `static` local, `K **`, structure copies, a predicate with the clause `h->cb != NULL`, `const` tables of 2, 8 and 16 functions at a literal, at a symbolic index and in a loop, a mutable table with a quantifier. On a loaded machine 6 to 17 s; a local `const` table of 16 takes 37 s, as the same table of integers does. The clause also verifies under a guard and in a recursive predicate, beside a count getter's clause (`il-analyst-c-report-2.md`: 11 twins fail at their rows). Not exercised: C++20, the real encoder | items 9 and 10 (question 742). Read again at Part C's start (session 4, the new workstation, under load: 16 to 36; twice each, alternated with the integer twins): 4.7 to 7.5 s, but the local table of 16, 18 to 21 s, and its integer twin 21 s |
| (c) an instance over a place | `nodes_filter` by reference verifies in 9 to 16 s with a count getter and with a sequence getter, and so does a caller that passes `&s->head`; the `requires` is feasible; each of 21 must-fail twins fails at a row with a category: `assert false` after the `requires`, under `*n == NULL` and after each call; the old value's instance returned and `free(node)` without `*n = next` (`permission`); a recursion that does not shorten the list (`termination`); a read of `*n` kept across the call (`check`); the cell inside its own node, from honest C and from an impossible state (the separation row); without the separation row that impossible state fails only at Viper's own precondition; `nodes(*n) && owns(*n)` in that order is not well formed; no entry hint is needed. Not exercised: two instances in one contract, `*n == *m`, a predicate loop, the call through the pointer inside the filter (S62 (d)) | items 13 to 15 as written, item 16 with the order of its rows and its snapshot; its strict pair row with a loaded pointer and two places in one contract are not carried by this evidence: spiked at Part N1's start, or refused |
| (d) the ports whole (session 5; no spike of its own: written as the tests themselves once Part N1 stood) | `byref.c` whole and `functions.c` without its predicate families verify in C23 and C++20; `check(1 == 0)` fails at each of 54 points of the two | the ports in `tests/memory/verifast/`; VeriFast rejects its own `functions.c` as it stands (the header says how) |
| (e) the address of a local (session 5; `internal/pending/m4.7/s5/il-analyst-g-report-1.md`; the caller spliced from cerastes's own emission) | the positives (fold, push twice, filter, unfold, a read, dispose by reference and by value, a null head, two locals) verify in 7 to 23 s; `assert false` fails at each of 11 points; stale copies, a lost or overwritten list, an uninitialized local, two aliased locals, a missing `fold` or `unfold` and a pointer kept past the block fail at their rows; no new row, no lint rule | item 17 as written, with its list of what stays refused |

## Consequences

- A C callback is verifiable where C puts it: the type says what a call may assume and what it needs, the conversion is
  where a function is proved to meet it, and the user writes nothing about a pointer but `p != NULL`.
- What is trusted grows by one method per function type: a function another unit converted to the type meets its
  contract. The single-unit assumption already trusts that unit's declared functions the same way.
- Termination has a wider blind spot than before (item 8): a recursion that closes only through another unit's use of a
  pointer is not seen. A recursion this unit can see is refused, so no measured recursion through a pointer exists
  before a function type can carry a measure (M8).
- An implementer is proved once per type, for every call: a function whose contract is stronger than the type's is
  refused at its conversion even where one caller would meet it. The contract belongs on the type.
- A `static` local of an escaped function (converted, or not of internal linkage) is unknown after every call through a
  pointer and after every call of a declared-only function (vlibc's apart): a program that relied on such a value needs
  a parameter or a file-scope variable. Among programs without a function pointer only those of question 717's shape
  change: an exported function that owns or reaches a `static` local and calls a declared-only function.
- The address of a `static` local of an escaped function, or of a part of it, cannot be passed under `owns` or `reads`
  to a declared-only function (vlibc's apart) or through a function pointer: `static struct state st; init_state(&st);`
  is a `permission` error at the call. It is needed: the other unit may call this unit back while it holds `*p`, and no
  contract can tell it that the call writes `*p`. The way out is a file-scope variable.
- What item 8 catches of a handed-out local is the result of a function without a body. The local can also come back as
  an argument (`poke(where())` from another unit), and another unit reads two results of `where()` as two objects: both
  are older than this row and unsound in principle (question 726: stated on the page, fixed by M6's contract manifest). A function of another file that returns the pointer
  under a type that is not compatible with its own, by a cast or through a `void *` (`void *p = where(); return p;`, with
  no diagnostic), is not caught either: (C) follows what C calls one type, not what a compiler lets through. cerastes refuses
  that file, and trusts it when it is not verified (question 738; the page "Verifying a program" says so).
- Limits: two `owning` `static` locals over calls of two declared-only functions that each hand back an owned object
  give no answer in minutes, as the same ownership written by hand does. Two `static` locals that both cover one
  output, an internal error before, are read right since Part X.
- A predicate instance over a place (`nodes(*n)`) makes the by-reference list functions of C verifiable; every other
  loaded place stays M8.

## As built (sessions 1 to 5, 2026-12-21 to 2026-12-23)

| Part | Commit | What it holds |
|---|---|---|
| A | `bd865404` | plain types, values, conversions, the dispatcher, calls (items 1 to 7) |
| X | `c17d04a6` | what this file did not convert; `static` locals beside foreign functions (item 8) |
| E, B | session 3: the pin, `3bf88bf8` | the fork series, contract types (items 1, 12) |
| C, and what the owner added | `2459f4e0`, `0288ba20`, `1c86bf41`, `d20508a3` | cells (item 9); predicates and nodes over them; the recursion refusal by contracts (item 8); strings in a type's contract (item 5) |
| R | `a40a667e`, `93c75ed0` | arrays, `const` tables, results (items 10, 11); `K *const *` (question 749) |
| N1 | `017e865e` | an instance over the place `*n` (items 13 to 16) |
| P | `79df8bde` | the two ports |
| N2 | `8fa828d7` | `&x` of a pointer local (item 17) |
| D | the commit "Commit 10" | the tutorial chapter; the pages of each part came with its commit |

- **Audits:** every part had a full round and each fix a scoped re-read (`internal/pending/m4.7/s1` to `s5`). No wrong program is known to verify through a form of this record on this branch; what is trusted and what is unsound in principle is item 8, the "Consequences" and `internal/handoff.md` §5.
- **Against the plan:** built beyond it: strings in a type's contract, the grants rule, list nodes with a callback, `K *const *`, matrices and compound literals of callbacks, quantifiers over a table in a `check`, `owns(*n)` alone in one clause list, `x = create()`. Not built though asked at some point: "Not built", with questions 800 and 801 for the owner.
- **The sizes:** five sessions of the nine (likely eleven) planned.

## As built (sessions 6 to 8, 2026-12-24)

The owner added three sessions on 2026-12-23 and 2026-12-24 (`.claude/plans/m4-7-sessions-6-to-8.md`); each item below amended this record before its code.

| Item | Commits | What it holds |
|---|---|---|
| 19 | `fa3dcfe7`, `21de9762`, `86a8ba2b` (session 6), `5e4801d9` (session 7) | a handed-out `static` local beside any output that could be it (questions 738, 821, 823, 827, 824, 828, 831; unsound before) |
| 20, 21, 22 | `2cd4eb1b`, `24d3c678`, `788cb965` (session 6) | arguments beside an instance; a table in a function type; two instances in one clause list |
| 23 | `5b447159`, `1e33b45f` (session 7) | a loop over a list held by `&x` or at `*n` |
| 24 | `21a0568b`, `f161e98c`, `a1de329b`, `88dc72af` (session 8) | what a predicate says about a callback |
| 8, what other files and the compilers can do | `06f2e7a9`, `6c6fa907`, `e9ac057c`, `c7b33450`, `5cfea18c`, `957de575` (session 7), `e7c38b43` (session 8) | `#pragma weak` and `redefine_extname`, `#pragma pack`, unread bodies and C `inline`, reserved names and asm labels, the library's own functions, a header's `static` in a shared contract (questions 832 to 836, 838, 839, 841; each older than this row's code or independent of it, unsound before) |

- **Audits:** every item had its round and each fix its re-read (`internal/pending/m4.7/s6` to `s8`). Parts B1 and B2 were read twice, by Opus in session 7 and by Fable in session 8 (question 829): nothing blocking in either. No wrong program is known to verify through a form of this record that keeps to one file; what is trusted of another file, and what is unsound in principle, is item 8, the "Consequences" and `internal/handoff.md` §5.
- **What the row leaves:** "Not built", and `internal/notes/m8.md` and `m4.8.md`, "From M4.7 session 6" to "session 8". First among them: what reaches the linker is compared with nothing (M8), contracts of two files are compared with nothing (M6's manifest, M8), and many calls on one list by reference in one function take minutes (the cause and the smallest change: `m4.8.md`).
- **The sizes:** eight sessions, five for the plan's nine (likely eleven) and the three that the owner added.

## Amended by sessions 6 to 8

Filed before each part's code (invariant 6), from the plan's §2 (`.claude/plans/m4-7-sessions-6-to-8.md`; the owner's answers 738, 740, 800, 801, 803 and 804 to 807, `internal/questions.md`); revised only by the tables below and by the audits. Items 19 to 22 are session 6's; item 23 (a predicate loop over a list held by reference) is session 7's, after the advisor's read (`internal/pending/m4.7/s7/advisor-report-1.md`); item 24 (what a predicate says about a callback) is session 8's, after the advisor's read (`internal/pending/m4.7/s8/advisor-report-1.md`).

19. **(C) goes by every type** (question 738, the owner's "Fix it now"; amends item 8's rule (C)). A handed-out `static` local is refused at its declaration where a function without a body, a dispatcher or a `fnptr_ext_<k>` that carries its atom has an output atom that the cover does not list exactly. *Listed exactly* is: the atom is
    reached through no load, its place is the result itself (below), it is no range atom, and its pointee type is exactly the local's type where the local has one address (below) or exactly the type of scalar leaves of the local that the cover lists, where every scalar leaf of the local has that type (below), no element of an array in the local has it and no sub-object of the local has an inexact twin of it (item 8's test, which reads two types as one). **An output of any
    other type refuses the local**, also one that the local holds no part of: a function of another file may keep the address and return it as a pointer to any object type through a `void *` with no diagnostic (`void *p = where(); return p;`), and the typed model takes the two for two objects, so a wrong comparison verified (`internal/pending/m4.7/s3/probes/q738_this.c`, `q738_other.c`).
    What stays trusted: a function without a body meets its contract, and its own code has defined behaviour (it forms no misaligned pointer). Beside a handed-out `static` local it is not trusted to return an object of the type it declares, nor, under a listed type, an address that the cover does not list.
    - **A block that comes back through the result** (question 824, the owner's (a); Table S2; Part S2). A block site gives the caller the cells of the block and is no output atom, so the test above never saw it: `struct B *get(void)` with `cerastes_owns_block(r)`, whose other file has `void *p = where(); return p;`, verified a false `check` (`internal/pending/m4.7/s6/audit-s/b1`). A handed-out `static` local is refused at its declaration also where a function without a body, a dispatcher or a `fnptr_ext_<k>` that carries its
      atom has, in its `ensures`, **a block site whose root is neither a parameter nor a global** (the test names the harmless roots; one it cannot read refuses): the result itself (`cerastes_owns_block(r)`, under a guard or not, an `owning` result, a `ref_to_uninit` one, a block of the library's allocator), a member of a structure returned by value, or a place behind the result, whatever atom gives that place (rule (B) of item 8 looks at `owns` outputs only, and `reads(*r) && owns_block(*r)` verified). A block has no
      cover, so no type is listed. This is the owner's 824 (a) as it was asked: a site rooted at a parameter or a global that the `requires` does not hold is refused already (record 0047 item 4) or an error of the contract's own check (record 0054 item 2).
      *Harmless, by the older rules:* a site rooted at a parameter or a global needs a partner in the `requires` on the same path and, through a load, the clause that the pointer is the one it was (`*pp == cerastes_old(*pp)`: records 0045 item 5, 0054 item 2) or a `reads` of the cell that holds the pointer, so a function that brings the local back there breaks a stated clause. A site rooted at another `static` local is written by the encoder; it rests on this unit's bodies (item 8, "The blocks they bring") as long as that local's
      address does not leave, and rule (A) refuses it where it does (below). vlibc's allocators carry no atom and are not concerned.
    - **The leaf case asks for one type** (question 821, the owner's (a), 2026-12-24; found by the advisor before the code, confirmed by a run on `a263fab538`). An output of the type of a scalar leaf is listed only where **every scalar leaf of the local, nested ones included, has exactly the output's pointee type** (and none lies in an array). Otherwise the same `void *` brings back, under a type that the cover lists, an address that it does not: that of
      the local itself or of a member of another type (`static struct { unsigned char c; int k; } s;` beside `int *get_int(void)`, whose other file has `void *p = where(); return p;`: `q->c = 1; *a = 0;` and a check of `q->c == 1` verified, and the binary returns 0; `internal/pending/m4.7/s6/orch/q1`). With one type the address of the local and of each of its sub-objects is a leaf that the cover lists. A commit of its own after
      item 19's; it changes `static_local_ext_leaf_kinds.c` and `static_local_ext_leaf_kinds_enum.c` from `verified` to `rejected` and retires their twins.
    - **The whole-object case asks for one address** (Audit S, B1; question 823, settled with the advisor under answers 738 (b) and 821). An output of exactly the local's type is listed only where the local is a scalar or a structure with exactly one scalar leaf, nested or not, that lies in no array. Otherwise the same `void *` brings back, under the local's own type, the address of a later member, which the cover (`res == &s`) does not list:
      `static struct point { int x; int y; } s;` beside `struct point *get(void)`, whose other file has `struct point *o = where(); void *v = &o->y; return v;`, verified a check of `*a == 3` after `*a = 3; *b = 5;`, and the binary returns 5 (`internal/pending/m4.7/s6/audit-s/h1b`). It holds for `owns`, `reads` and `live`, for a dispatcher and a `fnptr_ext_<k>`. In the refusal only: `cov_of` and "handed out" are unchanged, so no accepted program's
      Viper changes. Both cases rest on this: every supported scalar's size is its alignment on the supported targets (checked on x86-64), so with two leaves or more some later leaf always lies at an offset that is aligned for the structure. A commit of its own after question 821's.
    - **Only the result itself is listed** (question 827; Re-read S2, settled under answers 738 (b) and 821: fail closed, and no program of the suite has the form). An output at a member place (`owns(r->in)`) and an output whose pointee is an array refuse the local. The cover compares places, and the place of a member of the result is never equal to that of a member of the local, whatever address the other file returns, so such
      an output was listed and never covered: `struct box { int in; };`, `struct box *get(void)` with `owns(r->in)` beside `static struct pair { int a; int b; } s;`, whose other file returns the address of `s.b`, verified a false `check` (`internal/pending/m4.7/s6/audit-s2/b4`; with an array member `b3`, through a function type `b5`). The whole-object case at a member place was sound by an argument, and is refused with
      it: the list is the narrowest one that the programs need, and what is on it is shown: `r` equal to the address of the local, or to that of one of its leaves.
    - **An address that leaves without a permission** (question 828, the owner's (a); question 831; Table S3; Part S2). "Handed out" (item 8) counts a local only where a permission goes with its address. A function of another file that keeps an address it was given without one can still return it under a permission of its own, and a false `check` verified (`internal/pending/m4.7/s6/audit-s3/d/d04_noperm_hand.c`; every accepted form of Table S3). So a `static` local **whose address leaves** is refused at its declaration in two cases.
      (1) It brings a block (rule (A) of item 8) and a method without a body carries its atom, with an output or without: the other file can store any address in it, and the method gives back "its block" (P1 of Table S3). (2) The program has a method without a body that some body calls (a dispatcher's body included: a function that is only converted and handed out gives this file nothing until a body here calls it), vlibc's routines apart, **whether or not it carries the local's atom** (a local that only `main` reaches has none on any such method: P2), with an output atom of any kind or a block site that question 824's test refuses. Where the local is handed out (item 8) and the method carries its atom,
      the cover is there and rules (A) to (C) and question 824's decide instead: a listed output stays accepted.
      In the refusal only: the local does not become handed out, and `cov_of` and the lowering are unchanged, so no accepted program's Viper changes. (A local that is not handed out has no cover, so a listed output is refused too.) The message names the line where the address leaves.
    - **What "leaves" is,** by what is NOT leaving, over the VIR of the whole program. The address of the local, of a part of it or of an element (`GlobalAddr`, under `MemberAddr` and `ElemAddr` steps, an array's decay included) stays where its consumer is on this list, and leaves at every other one (a `return` but the last point's, a store in memory, an aggregate, a branch of `?:`, an argument of a function without a body or of a call through a pointer, the initial value of another variable, a capture by a lambda). The value of an assignment, of `++` and `--`, and of the
      right side of a comma is the address again, and its own consumer is asked too. Annotations and ghost code are erased and let nothing out.
      - *In place:* the operand of a read, the target of a write, an atom's operand, an operand of a pointer comparison or difference, or a pointer used as a condition (`if (p)`, which compares it with null), a value that is discarded (`(void)p;`, the left of a comma), an argument of a `pure` function whose result is a scalar and no pointer.
      - *An argument of a vlibc routine* whose result is no pointer, or is not used (the call is a whole expression statement; `strcpy` returns its argument): item 8, they keep nothing. A routine is vlibc's by the encoder's own mark, never by its path; the default is that it is not.
      - *A variable that keeps it* (question 831): the initializer or the assigned value of an automatic pointer variable whose own address is not taken, or the argument for a parameter of a function with a body in this unit (no dispatcher, and in C no `inline` function with external linkage: another file's definition may be the one that runs), where that variable or parameter does not let the address out: every use of it, under the same steps, is itself on this list. One test over variables, a least fixpoint: a variable lets the address
        out if some use of it does, or if a variable that takes its value does; two functions that only pass it to each other do not. The order of the statements plays no part: a variable that may ever take the address counts as holding it everywhere. Every node of the VIR that names the variable counts as a use; one that is not on this list lets it out.
      - *The result of a function that only this file can call* (settled with the advisor under question 831 (b), when the survey refused `tests/memory/negative/owning_field_cover_static_leak.c`, whose address never leaves the file): the operand of a `return` of a function with a pointer result, a body here and internal linkage, which nothing in the program converts to a pointer. Its result is one more variable of the test above: it takes the value of every `return` of the function, and every `Call` of the function is a use of it. So
        `static struct config *cfg(void) { static struct config c; return &c; }` lets nothing out while each caller keeps to this list. Every call is in a body that the test reads: a call in the initializer of a global or of a `static` local is refused (record 0041 item 2). The encoder sets the mark after the whole unit is read; the default is that others can call the function, and `check.cpp` refuses the mark on a function that is converted. It rests on question 832: no other name for the function.
    - **What stays open** (each unsound only where another file breaks its contract, or has the `static` structure of question 726; on the page "Verifying a program"): the parameter direction of 726, also where the function promises no permission (P3: `where(where(NULL))` of another file, in a function that writes `*p` and its own local); a write of another file through an address that it keeps without a right, trusted as for a file-scope variable; a `static const` array, which has no atom, and whose address can leave as an argument.
    - **A known over-refusal** (question 825; fail closed; M8). "Handed out" goes by type, so a `static int` counter whose address nobody takes is refused beside a wrapper with a body that returns an `int *` and a declared-only function with an output of another type (accepted before this item). An exception for such a local was tried and not built: it would accept programs on the front end's mark `address_taken`, and that mark stays clear
      where a pointer to the variable exists at run time (in C the operand of `_Generic` or `__builtin_choose_expr` under `&` in a `return`, in C++ a reference template argument, a memory operand of an `asm`; cerastes refuses each today) and where only an annotation takes the address (`internal/pending/m4.7/s6/il-analyst-c-report-2.md`, with a design for M8). The message says "may hand out".
    - *Why a refusal and not a wider cover* (question 809): for an output of another type the cover could only withhold the permission where the result is the local, and no contract can say that it is not, so every use of such a result would be a `permission` error far from its cause.
    - *In code:* `static_unclear_output` (`src/vir/vir.cpp`) loses the filter that passed over an output whose type no sub-object of the local has; the test that reads two types as one (`same_for_output`) then only chooses the message (the local could come back as its own type, or through a `void *` as another). `check.cpp` recomputes the refusal through the same helper, as before. The message names the other
      function, its output and the way out (a file-scope variable).
    - *What it refuses that was accepted:* thirteen tests that pinned the old border (`static_local_ext_*`, two `fnptr_cell_static_other_type*`; the owner's 804), each with an output of a type that C does not call compatible with a part of the local, and nine cases of the VIR self-test with the same pairs of types (the owner's 822).
    - A `static` local that nobody hands out, a function without a body with no output atom, and an output of exactly the local's type are as before.
    - **Table S0** (each kind of output site of the three kinds of method: whether `output_sites` holds it and what the new test answers): below, "Tables of sessions 6 to 8".
20. **An argument beside an instance** (question 803; amends 0069 item 4's last sentence on arguments). In a call of a function whose contract holds an instance, an argument that is neither a constant nor an unmarked variable whose address is not taken is accepted when it is a **pure read** of integer, `bool`, enumeration, character or pointer type. It is read into a local that the reader makes, declared before the
    statement in argument order (`pending_decls` and `arg_subst`, record 0073 item 11's mechanism, generalized from `link_argument_local`). *A pure read* is, by positive identification of the IL's node: a constant; a constant under operators; arithmetic, comparison, logical and conditional operators and integer casts over pure reads; a read of a variable (a global, or a local in memory, included); `p->m`, `s.m`, `a[i]`
    and `*p` whose base and index are pure reads. The list is closed: Table A0 names each accepted IL node kind in C23 and C++20, the implicit conversions included (lvalue to rvalue, integer promotion, a qualification conversion, a null pointer constant), and a node kind that is not in the table is refused. Arithmetic is over integer operands:
    pointer arithmetic, a pointer cast and array decay are refused (no consumer; M8).
    - Every rule of such a declaration applies, and its errors are reported at the argument: a read without permission, an index out of range, an overflow. The value is the one before the call. The arguments are pure, so their order is not observable, and nothing in the statement stands before them (the call is the whole of its statement: 0069 item 4).
    - The call's rows then see a constant or a plain local, so `check.cpp`'s rule and the lowering are unchanged: the emitted Viper is that of the program that writes the local itself, with one difference (Audit A): in the world of `owning` links (records 0071 and 0073) the unfolds that the reader inserts for the statement stand before the reads, so a read through another name of a node that the call unfolds is accepted, where the program with the local written by hand is told `permission`. Nothing between the unfold and the call has an effect. The other side of that order: where the tree or list argument itself is such a read (`tree_tag(b->plain, 3)`, `i ? t : u`) and the callee's `requires` takes it as non-null, the call's unfold would stand before the local that it names; `check.cpp` refuses the program (fail closed; record 0073 item 11's link had this before; the message speaks of a variable that is not declared; M8).
    - Outside a declaration statement the locals and the call stand in a block of their own, so that a later `case` label or a `goto` past the statement jumps over no declaration.
    - A function pointer is such a pointer (`f(l, w->cb)`): its function type is compared as a declaration compares it, and the read is no conversion site.
    - A default argument of C++ that is not a plain constant is refused (its error would stand at the callee's declaration; M8).
    - *Refused as before* (M8): a call, an assignment, `++` and `--`, a comma, an address other than those of items 15 and 17, a read through an `owning` link beyond 0073 item 11, an `owning` or a marked variable as the whole argument (inside a read, `o->v` or `a[i]`, a variable is judged as the declaration `T t = E;` judges it), a `volatile` read, an aggregate. The argument of a place parameter (items 15 and 17) is unchanged. A call that does not stand alone (0069 item 4) is refused as before.
    - **Table A0** (each form's IL node in C23 and C++20, and what each pinned line's program does when it is written with the local): below.
21. **A table as a function type's parameter** (question 800 (b); amends item 10's last point and "Not built"). A function type may have a parameter `K2 **` or `K2 *const *` as item 10 has them for a function (question 749), K2 another function type with or without a contract. The type's contract may hold a range atom over the parameter and a quantifier over its elements, read as a function's are. Item 8's walks follow K2 through
    the table: a caller through K1 gets the marked edges to the implementers of K2 (so a recursion that closes through the table is refused, item 7), by what K1's contract grants (item 8, "What such a function or type can call goes by what its contract grants"), and `fnptr_ext_<k1>` and the dispatcher of K1 carry the `static` locals' atoms that a call through K2 carries. Where the range atom over
    the table cannot be read positively (a guard, a count the walk cannot read), the walk by signature stands; a table under no atom, a plain type's included, gives no edge, since no implementer can read it. A parameter or a result that is itself a function pointer stays refused (M8).
22. **Two instances in one clause list** (question 801 and 805; amends 0069 item 4, 0074 item 10's "a call and a contract keep the strict rows" and item 13's "one instance").
    - *Two of one predicate.* For exactly two instances `P(a)` and `P(b)` of one nullable user predicate in a `requires` or an `ensures`, at a call and at a return: the pair's `a != b` row and the later instance's held row become the one row `((a != b) || (a == null)) && (perm(P(b)) >= ((a == b) ? (2 * write) : write))`, the text 0074 item 10 has at a loop, with one message that names both conditions. The function's
      leak bound for the instances it returns becomes `perm(P(x)) <= ((a == b) ? (2 * write) : write)` for `x` each of the two. Why it is sound: the unit of a null instance is `P(null)` alone, with no liveness cell, so holding it twice is a possible state and no block is counted twice; for two equal pointers that are not null the row fails as the strict row did.
    - *Two of two predicates.* For instances `P(a)` and `Q(b)` of two different nullable predicates the pair row becomes `(a != b) || (a == null)`; `P(null)` and `Q(null)` are two resources, so each held row stays as it is and nothing is counted. Spike S64 passed (below). No program reaches this row with
      equal pointers that are not null: both units would need the block's token and its liveness cell, so the held row of the missing instance reports first (`permission`, as the strict build). The row stays as 0069 item 4's blocks' test: with one liveness cell shared by the two units the held and liveness rows all pass, and without the pair row Viper's own exhale fails (`internal`). Its evidence is that hand-made state
      (`iso_pair`, `internal/pending/m4.7/s6/`) and a lint rule with its `lint_mutate.py` class; no C test fails at it, a hand-made `.vpr` in `tests/viper-smoke/` does (as record 0074 item 20 has it), and the mutation lane lists its mutant as one that no program kills; so it is with the first conjunct of the counted row, since every nullable user predicate holds its block and the count fails wherever the pointers are equal and not null. *Over places* two different predicates (`nodes(*a) && marks(*b)`) are refused (M8): neither spike ran them.
    - *A predicate that does not hold for null* keeps the strict row, also as one of two different predicates; so do the list and tree predicates of `owning` fields (record 0073).
    - *Over places.* A clause list may hold two instances of which one or both stand over places (`nodes(*a) && nodes(*b)`, `nodes(*n) && nodes(m)`); each place instance has its own unguarded `cerastes_owns` atom before it (item 13). The two cells are distinct by the atoms' own row. **The separation row of item 16 stands for each place against each instance** of the list
      (`v != null ==> lvloc(block_of(v)) != lvloc(block_of(place))`, `v` the instance's argument), not only against its own.
    - *The two lists name the same places* (item 13's rule for two): where one of the `requires` and the `ensures` holds instances over places, the other holds instances of the same predicate over the same set of places, or no instance; an instance over a plain parameter or the result beside a place is free in either list (`push_all(a, m)` takes `nodes(m)` and gives it up); a list without an instance may hold one lone `cerastes_owns(*n)` of one of those places (question 802). A function that gives up two lists keeps both instances and says that both are empty (`*a == NULL && *b == NULL`); `ensures(owns(*a) && owns(*b))` is refused (no consumer; M8).
    - *A getter* beside places is applied to `*n`, or to a bare parameter over which the same list (for `cerastes_old_value` and the measure the `requires`) holds an instance of its predicate.
    - *Three or more instances* in one clause list keep the strict rows, and beside a place they are refused (M8). Two different predicates in a loop invariant keep the strict row (record 0074 item 10; M8).
    - The rows and their evidence: `internal/pending/m4.7/s5/il-analyst-c-report-1.md` (places and the counted row) and S64.
23. **A predicate loop over a list held by reference** (questions 803 and 806; amends 0038 item 3, 0070 items 10 and 11 as amended by its audit D, 0071 item 11, 0074 item 10, and items 13, 17 and "Not built" here). Of the carriers that a predicate loop refuses beside its holders, exactly two are opened: item 17's local (B1) and item 13's place `*n` (B2). 0070 refused every cell because nothing asked for one, and because a cell beside an instance can hold the liveness of a block that the instance holds too; for these two a row shows that
    it does not (below). Everything else of 0070 item 11 stands: `while` and `for` only; every pointer variable the loop uses, other than `x` and `n` themselves, is a holder; and every other cell, atom, owner, global of the entry function, string literal or read-only block refuses the loop (question 811).
    - **What a loop names** is what `collect_local_uses` returns (its condition, body, step, invariants, measure and nested loops), for the reader, `check.cpp` and the lowering alike.
    - **(B1) The local.** In a function whose address-taken locals are all item 17's (judged when the whole body is read), a predicate loop may stand. For each such local `x` declared outside the loop: *the loop does not name `x`:* it does not carry the cell; its permission, its value and its instance stay in the frame, and no row is written. Or *the loop names `x`:* its invariant holds `P(x)` as a top-level conjunct. A loop that names `x` in any way (a read is enough) without such an instance is refused (M8). A local declared inside the
      loop is not carried; its scope ends before the back edge.
    - **(B2) The place.** In a function whose `requires` holds `cerastes_owns(*n)` and `P(*n)` (item 13; for item 22's two places, both pairs) and no other permission atom, a predicate loop may stand. A lone `cerastes_owns(*p)`, also one whose instance stands only in the `ensures`, refuses the loop as before (M8; question 811). *The loop does not name `n`:* the cell and what the function holds over it stay in the frame, and nothing is asked of `n`. *The loop names `n`:* its invariant holds `cerastes_owns(*n) && P(*n)`, both unguarded
      top-level conjuncts, in that order, once; and the function assigns `n` nowhere and takes `&n` nowhere, before the loop, in it or after it (judged when the whole body is read; `check.cpp` repeats it), else the invariant's `*n` would name another cell than the contract's. A loop that names two places is refused (M8), and so is one whose invariant holds the atom without the instance, `reads(*n)`, `live` or any other atom.
    - **That a cell in the frame keeps its value does not rest on the look for names:** a store or a call that reaches it another way (an address a callee kept, an alias) finds no permission in the loop and fails at its own row. The share of `*n`'s liveness that the contract lends stays in the frame, and a `free` in the loop needs all of the cell, which only an instance's unit gives; the join at the loop's exits adds amounts and nothing else (0038 item 7a). A predicate loop that leaves such a cell in the frame (a cell declared after the loop counts where the `goto` leaves its block, one declared before it always) and has a `goto` to a label outside
      it is refused (M8): the scope exit of a `goto` stands in the loop, where the framed cell has no permission (record 0056 item 11 met the same case). An outward `goto` beside a cell that the loop names is 0038 item 7's.
    - **At most one instance of an invariant stands over a cell** (`x` or `*n`), beside at most one more, of the same predicate, over a plain holder (`nodes(cur) && nodes(out)`: a loop that walks one list and builds another). The two have the counted row of 0074 item 10; a predicate that does not hold for null keeps the strict row. Two different predicates with one over a cell, two instances over cells, and three instances with one over a cell are refused (M8).
    - **The value.** `P(x)` in an invariant is the instance of the value that the cell holds in the state where the invariant is read: at the entry, at the head and at the back edge; so is `P(*n)`. The argument of the unit is the bare read of the cell, one text in the unit, the rows and the leak rows' exemption (item 16), never the guarded read that an ordinary invariant writes for a cell (0038 item 6), which would make the unit speak of `P(null)` where the cell is not held; and never a copy: item 17's copy of a statement is not used in a loop's
      clause, since its declaration would stand before the loop. The head of the loop havocs a cell that the loop writes or lends to a call that may write it; only the unit ties the value again.
    - **A getter.** `g(x)` and `g(*n)` may stand in a predicate loop's invariant after that loop's own instance over the same cell; `cerastes_old_value(g(*n))` too, since the `requires` holds `P(*n)` (the function's entry state, the read of `*n` included: item 13). They have 0070 item 10's framing row. **In a `cerastes_check`,** anywhere in the function where the instance is held, `g(x)` is accepted too (question 830, the owner's yes, 2026-12-24; amends item 17): it is read over item 17's copy, one for each getter, taken before the whole `check`: a guard in the `check` does not protect the read, so `CERASTES_CHECK(k == 0 || g(x) == 1)` where `x` has no live list for `k == 0` is a false `lifetime` or `uninitialized` (Audit B1; fail closed, pinned; M8). Refused (M8): a getter over `x` or `*n` as a loop's measure, `cerastes_old_value` of one over `x`, one over `x` in a ghost initializer or a ghost assignment, `g(*n)` in a `check`, `cerastes_unfolding` and a lemma over either.
    - **Rows** (S63; no new kind but the first, no `inhale`, no axiom). *Before the loop,* in this order: the cell's snapshots; **the framing row of the instance's argument** (`kv > none`, category `permission`: "this loop's invariant reads `x`, which ..."), before any row that reads the cell (0038 item 3 has no entry row on a carried cell, and a callee may have kept this one); in B2 the rows of the written `cerastes_owns(*n)`; **item 16's separation row for the cell against each instance of the invariant**
      (`v != null ==> lvloc(block_of(v)) != lvloc(block_of(c))`); the instances' rows of 0070 item 11 and 0074 item 10 with the cell's text as the argument. *In the `invariant`:* the cell's permission first, then the units, then the user's pure conjuncts. *At the back edge:* the same rows as before the loop, the written atom's among them, then 0070 item 11's leak rows, whose exemption is the cell's value in that state: nothing but leak rows follows the first of them. The cell's flag obligation (`uninitialized`) stays.
    - **Why the separation row stands in both:** without it Viper's own exhale fails where the cell's whole liveness is held (B1, category `internal`); with a lent share (B2) the liveness row fails. No program reaches it alone: a hand-made state pins it (a `.vpr` in `tests/viper-smoke/` and a lint class, as item 22 has it for its pair row), and must-fail programs list its line beside the held row's.
    - **Leaving the loop.** A `return` inside it lands by record 0038 item 7a; `break` and `continue` are 0070's. In the body, a call with `&x`, `&v->m` or `n` is item 13's to 17's, unchanged, and so are `fold` and `unfold` of `x`.
    - *The encoder decides by positive identification and `check.cpp` decides it again from the VIR;* the lowering's other carriers in a predicate loop stay internal errors.
    - No existing program changes its Viper: each program that this item accepts was refused.
24. **What a predicate says about a callback** (question 740, the third form, the owner's "c", 2026-12-23; amends items 2, 3, 4, 8 (question 834), 9 and 11 and "Not built" here, item 10's rule on designators in a `pure` function, and records 0062 items 4 and 6 and 0070 items 1 and 8). Three forms, a commit each; nothing else of "Not built" is opened. Read by the advisor before its code (`internal/pending/m4.7/s8/advisor-report-1.md`).
    - **(i) `p->cb == NULL`.** A member clause (item 9) may be `==` as well as `!=` with a null pointer constant. The conjunct is `cell == 0`, the `fold` row the same condition, category `fold`, under the predicate's guard, with item 9's note; `unfold` gives it. Use: the "off" state of a handler (a predicate `idle(h)` beside `armed(h)`).
    - **(ii) `p->cb == f` and `p->cb != f`, `f` a function.** The clause's other operand may be a designator (`f` or `&f`, item 4's forms, either side first). **It is a conversion site of item 4 for the type K of the member, as the member's declaration spells it:** every refusal of item 4 and of "Not built" applies (`main`, a specification function, a library, variadic or `noreturn` function, another signature, a cast), `f` becomes an implementer of K, has a number and is escaped (item 8 (a)), and the proof that `f` satisfies K is reported at the clause where that is the first site in source order. The conjunct and the `fold` row compare the cell with `f`'s number.
      The clause holds the function, never a bare number: a function has one number for every K, so "an implementer of exactly this K" is looked up among K's own. It gives identity only: a call through the member needs `!= NULL`, which `== f` implies (a number is positive) and `!= f` does not, and gives K's contract, never `f`'s own. A cell whose value this unit does not know may hold `f`, so `!= f` cannot be folded over it.
    - **The order of reading.** The completion point (item 7) writes the dispatchers' branches, so every conversion stands before it. A predicate that a contract, a `fold` or a getter names is read before it; one that only another predicate's body names, the clauses over getters (0070 item 1, step 3) and what those meet first were read after it. A function converted there would have no branch: `check.cpp` refuses such a dispatcher (its branches are its type's implementers, one for one, with their numbers and sites), so the program would end in an internal error, not in a wrong result.
      The reading of predicates (`finish_predicates`) therefore moves before the completion point, to the narrowest place: after the contracts of function types that are still pending are read, before anything reads the implementers. The move is a step of its own, before (ii)'s code, and changes no existing program's Viper, map or refusal text (function numbers follow the order of creation and stand in Viper's names). **From then on no conversion is possible:** a new number or a new implementer after that point is an internal error, asked in `Program::fn_convert`, which every conversion passes.
      A clause's designator is converted in a context of its own (a predicate can be read for the first time while a getter's or another contract is being read), after the predicate's own step 2 has ended: `f`'s contract may apply the same predicate. Where a getter compares with a function whose own contract applies that getter, it is read: the application needs the getter's signature and `requires` only, which stand before its body, and the conversion is proved in the dispatcher as any is.
    - **(iii) A getter that reads a callback.** In the body of a getter, `return cerastes_unfolding(P(p), E);` with `P` a user predicate, `E` may read `p->cb`, a member of the parameter's own structure:
      - *as the result* (`K *get_cb(struct holder *h)`): a value of type K in `E` is `p->cb`, a null pointer constant, or `c ? V : V` of two such (over a nullable predicate `p == NULL ? NULL : p->cb`), `c` a condition that a getter may hold today; nothing else: no designator as a value, no application of another getter of type K, no self-application.
      - *as an operand of `==` or `!=`* whose other operand is a null pointer constant or a designator, wherever an integer comparison may stand in `E` (`h->cb == inc`, `h->cb != NULL ? 1 : 0`). The designator is a conversion site as in (ii); item 10's refusal of one stays for a quantifier's function and for every `pure` function that is no getter.
      - *A known limit, fail closed* (Audit Q3; 0070's S56 (c), older): where the predicate's clause decides the getter's condition and the arm that is never taken reads memory (`h->cb == NULL ? 0 : h->k` under the clause `h->cb == NULL`), Silicon's output is one that the driver does not know and the run ends with exit 3, without a line of the program; write the getter without the dead arm.
      - *K* is compared as VIR types at every site: the result against the member at the `return`, each arm of `?:`, each declaration of the getter (item 1), an application against what it is compared with, a designator against the member.
    - **Where such a getter's value stands.** An application `g(p)` of type K is a value of K (item 3) in a `requires`, an `ensures`, a loop invariant and a `check` of a function with a body that is neither `pure`, a predicate nor a lemma, at every position where an integer getter's may stand there; and only as an operand of `==` or `!=`, beside a null pointer constant, a designator (a conversion site, item 4) or another value of the same K (`cb`, `cerastes_old_value(g(p))`, `g(q)`).
      The getter's own `ensures` may be one comparison of the result with a null pointer constant, `r != NULL` or `r == NULL`, proved by Silicon at its `return`; without it a caller that holds the folded instance does not know that the callback is there.
    - **Viper.** `pg_<g>(p): Int`, with no range conjunct and no other fact from the type (item 2); the default of a guarded application `(G ? pg(a) : d)` is `d = 0`. `pg_<g>__wf` has a ghost of the cell where `E` reads it, states nothing about it (no range, and not the member clause either), and draws the rows of an integer leaf. `plain()` still does not count a member clause.
    - **The unread body** (item 8, question 834). The scan that refuses a function's name in the body of every specification function skips exactly one node: the designator that is an operand of `==` or `!=` whose other operand is the read `p->m`, `p` a parameter of this body, of a member of function-pointer type, in a predicate or a `pure` function, read or not. Such a comparison calls nothing and hands no address out; without the exemption a file would be refused for a predicate of its header that it does not use. It goes by the expression's node, never by the function: the same name anywhere else in the body is refused.
    - **Refused, each at its C line and pinned** (M8): the clause as `!p->cb`, the bare member, `(*p).cb`, two members compared, two clauses over one member, `||`; in a getter the bare member as a condition, `!`, two members compared, a member of the nested instance's structure, a designator as the result; the direct form `cerastes_unfolding` over the callback in a contract (0069 item 9); a getter of type K in a value clause of another predicate, in a measure, a ghost variable or a specification function's argument, in the contract of a lemma or of a `pure` function, as a bare condition or under `!`; `r == f` in a getter's `ensures`; a call through a getter's value; in a getter's value a designator inside an argument of `cerastes_seq_concat`, `_take`, `_drop` or `_at` (these macros repeat the argument under `__typeof__`, where the scan of question 834 sees the name a second time); everything over a node predicate that cerastes writes (no program can name one).
    - **Why it is sound.** The model's value of a cell is the number of the function it holds, or 0, or a number that this unit did not give; a clause compares that number and states no more, and what `unfold` gives was owed at the `fold`. A getter's value is the cell's under the held instance, so its identity across a call or a loop is the snapshot's, as an integer getter's. Two functions have two numbers as they have two addresses (item 2).
    - No existing program changes its Viper: each program that this item accepts was refused.

**Tables of sessions 6 to 8**

- **S0** (item 19; `internal/pending/m4.7/s6/edg-backend-report-1.md`, with the probes): the kinds of output of a function without a body; `fnptr_ext_<k>` carries the type's contract, so it has the same rows, and its refusal covers the dispatcher.

| Kind of output | In `output_sites` | Before item 19 | Under item 19 |
|---|---|---|---|
| the result, `owns(*r)` or `reads(*r)`, a type that no part of the local has (a structure over an `int` local included); a function-pointer cell; `B **` | yes | a false `check` verified | refused |
| `live(r)` | yes | `permission` at the write | refused |
| the pointee of a member of a structure returned by value (`owns(*r.p)`), a place behind the result (`owns(*r->p)`) | yes, through a member or a load | a false `check` verified | refused |
| a member of the result's pointee, `owns(r->x)` | yes | a false `check` verified for a type that the cover lists (question 827) | refused |
| a range atom, a string atom, a predicate instance on the result; an atom on a formal, an out-parameter's pointee or a global with no partner in the `requires` | - | refused by older rules (records 0045, 0052, 0060, 0069) | - |
| an atom with a partner in the `requires`, on a fixed place or through a load (`**pp`, `*g`, `h->p`) | no | through a load it must say `*pp == cerastes_old(*pp)` (record 0045 item 5), so nothing new comes back | unchanged |
| `owns_block(r)`, an `owning` result (the block and the cells of `*r`) | no | a false `check` verified | unchanged in session 6; refused since session 7 (question 824, Table S2) |

- **A0** (item 20; the same report): a **pure read** is one of these nodes, after the reader's own peeling of lvalue adjustments and compiler-generated casts. C23 and C++20 give the same verdicts.

| Accepted | IL node |
|---|---|
| a constant, folded or not (`-1`, `+1`, `~0`, an enumerator, a character, a null pointer constant, `sizeof` of a type) | `enk_constant` of an integer or a null pointer; one whose VIR is no plain constant (`-1`) gets a local |
| a variable (a parameter, a local, one whose address is taken, a global) | `enk_variable` |
| integer arithmetic, bitwise and shift operators, `-`, `+`, `~`, integer casts | `eok_add`, `eok_subtract`, `eok_multiply`, `eok_divide`, `eok_remainder`, `eok_and`, `eok_or`, `eok_xor`, `eok_shiftl`, `eok_shiftr`, `eok_negate`, `eok_cast` between integer types |
| `!`, `&&`, `\|\|`, comparisons of integers and of pointers, the conversion of an integer or a pointer to `bool` | `eok_not`, `eok_land`, `eok_lor`, `eok_eq` to `eok_ge`, `eok_bool_cast` |
| `c ? x : y` with three operands of its own | `eok_question` |
| `p->m`, `s.m`, `(*p).m`; `a[i]`, `s.a[i]`, `p->a[i]`; `*p` | `eok_points_to_field`, `eok_dot_field`, `eok_subscript` (over an array member's decay), `eok_indirect` |

  Refused: the read of an `owning` or a marked **member** at any depth (record 0073 item 11's whole argument `v->m` apart); an `owning` or a marked variable as the whole argument; every address and pointer arithmetic, also under `*` (`*(p + 1)`: write `p[1]`; `p - q`); GNU's `x ?: y`, `({ ... })`, `_Generic`, a compound literal, a `sizeof` of a variable array; an assignment, `++`, a comma, a call.
  An argument that was accepted before (an unmarked variable, a plain constant, a function's name, record 0073 item 11's link, item 17's local) is read as before, so no existing program's Viper changes. The pinned lines written with the local by hand: `pred_reject_call_stand_alone_forms.c` L73 verifies, its L81 is `permission` (the global is not the function's), `pred_reject_call_address_taken_argument.c` L51 verifies.
- **S2** (item 19, question 824; `internal/pending/m4.7/s7/edg-backend-report-1.md`, with the probes in `edg-backend/s2`): the block sites in the `ensures` of a function without a body, a function type's included.

| Block site | Before | Now |
|---|---|---|
| rooted at the result: `owns_block(r)`, guarded or not; an `owning` result; `ref_to_uninit` with its block; the library allocator's block; a member of a structure returned by value; behind the result under `reads(*r)` | a false `check` verified | refused |
| behind the result under `owns(*r)`; an `owning` field below a new block; a list or tree leaf; a predicate instance; a string block on the result | refused by older rules | - |
| rooted at a parameter or a file-scope global, in the `ensures` only | refused (no partner) | - |
| the same in both lists, through a load | an error without the tie `*pp == cerastes_old(*pp)`; with it, or under `reads` of the cell, nothing new comes back | accepted |
| the parameter itself, in both lists | nothing can come back: its value is fixed | accepted |
| rooted at another `static` local (written by the encoder) | false where that local's address leaves (P1) | refused by rule (A) there |

- **S3** (item 19, questions 828 and 831; the same report, `edg-backend/s3`, and `orch/p1` to `p3`): how the address of a `static` local, structure, scalar or array, left without a permission. Each accepted form verified a false `check` that clang and gcc contradict.

| Way out | Before | Now, beside a method that can give it back |
|---|---|---|
| a `return` of a function that another file, or a pointer, can call (of the whole, a part, an element, through `?:`, in a returned structure); a store through an out-parameter, in a global, in an object, in another `static` local | verified | refused |
| an argument of a function without a body or of a call through a pointer, also inside a structure | verified | refused |
| through a local pointer, or a function with a body that returns, stores or passes it on | verified | refused |
| the used result of `strcpy` or `memset` | verified | refused |
| an `owning` `static` pointer's own address, beside any method that carries its atom (P1) | verified | refused |
| a local that only `main` reaches (P2) | verified | refused |
| `bump(&n)`, `fill(buf)`, `int *p = buf;` where nothing lets the address out | verified, rightly | accepted |
| a `return` of an internal function whose callers let nothing out | verified, rightly | accepted |
| the other file passes the local back in as an argument (P3; the parameter direction of question 726) | a false `check` verified | open, on the page |
| a C++ reference, a lambda, `void *`, another `static` local's initializer | refused by older rules | - |
- **Q0** (item 24; `internal/pending/m4.7/s8/edg-backend-report-1.md`, `--il_display`): the written forms and their IL nodes. C23 and C++20 give the same nodes where nothing is said.

| Written | IL node |
|---|---|
| `p->cb == NULL`, `NULL == p->cb`, `== 0`, `== nullptr` | `eok_eq` of `eok_points_to_field(p, cb)` and a null constant of the member's type, either side (C wraps the whole `return` in a generated `eok_bool_cast`) |
| `== f`, `f ==`, `== &f`, `!= f`; `f` `static`, declared only, or defined later | `eok_eq` or `eok_ne` with an address constant of the routine, whose tree is `f` or `&f`; its type is the plain signature, so K comes from the member's declaration |
| `(K *)f` | the constant's tree is a written cast: refused |
| `!p->cb`, the bare member, `(*p).cb` | `eok_not`, the field itself (C++: under `eok_bool_cast`), `eok_dot_field` over `eok_indirect`: none is turned into a comparison, each is refused |
| `cerastes_unfolding(P(p), p->cb)`; `p == NULL ? NULL : p->cb`; `p->cb == inc ? 1 : 0` | the comma's second operand: the field; `eok_question` over the two; `eok_question` over the comparison |
| who reads a specification function's body, and when | the routine loop (getters and `pure` functions with a contract), the bodies and what they name, the pending type contracts, then `finish_predicates` (predicates that only another names, clauses over getters); after the completion point only the scan of question 834, which converts nothing |

- **S64** (item 22; `internal/pending/m4.7/s6/il-analyst-2-report-1.md`; two nullable list predicates over one node type, cerastes's own emission with only the pair rows replaced):

| Case | Found |
|---|---|
| both null, one null, both not null, a recursion that passes both next pointers; at a call and at a return | verified; 53 of 60 `assert false` probes fail, the other 7 are dead by construction |
| equal and not null | fails at the held row of the second instance (`permission`), as the strict build does; the plan expected the pair row |
| a caller that holds one instance only | fails at the held row of the other |
| an instance that is not returned, a null one too; a second null unit | `leak`; the two predicates' leak rows need no change |

*2026-12-25, amended by 0078 item 3 (S15, Part C; question 1504): item 10's last point — `K *const *` converts to `K **` and back, and an `owns` atom over it is accepted and asks `write`; where such a pointer may stand is unchanged.*

*2026-12-26, amended by 0078 item 4 (S15, Part G1): item 9's `const` cells — a `const` function pointer with static storage (a global, a `static` local) is accepted as a read-only block of one cell whose function every holder knows; a pointer to one (`K *const *`) of static storage, and a `K *const *` whose own address is taken, stay refused.*

*2026-12-26, amended by 0078 item 5 (S15, Part G2): item 9's `const` cells — a member of a `const` structure of static storage is accepted, and every holder knows its function.*

## Amended by S18

Filed 2026-12-27, before the code (invariant 6), from the plan's §2, "H" (`.claude/plans/s18-header-contracts-and-guarded-links.md`, approved by the owner on 2026-12-25; question 842, his (b): "since we should handle unsoundness generally as soon as we find it"; his answers 1702, 1717, 1718, 1721 and, of 2026-12-27, 1730; the planner's 1713, 1714 and 1720, `internal/questions.md`); read by the advisor before it was filed (his report 1: five ways through the draft, all closed here); revised only by the tables below and by the audits (H, H2). It amends item 8's paragraph "A contract that other files can read names no object that each file has for itself" and takes the place of its "Still trusted" list. The tag is that paragraph's (`unsupported_annotation`); no `inhale`; only refusals are added.

**The hole.** A header's contract takes its meaning from what the `.c` file writes above the `#include`: `int cap(void) CERASTES_ENSURES(r, r == N);` in `h.h` verifies in `a.c` under `#define N 3` and in `b.c` under `#define N 4`, and the program of both is wrong. The rule is written as **what is accepted** (1720): two lists of what a contract may not use leaked at both cold reads.

**Terms.** The *primary file* is the one the run verifies. A *protected file* is 0011 item 4's (a system file by path, `<cerastes.h>`, a library file, one of vlibc's own sources). A *user header* is every other file that the front end opens as source text in the run (the resource of an `#embed` is none). The *output* is the front end's preprocessor output of the annotated reading (0011 item 4, "No annotation that changes the program beside it"). The **last include** is the last line of the primary file through which the front end opens a user header, directly or through other files: where the output last returns from a user header, checked against the front end's source-file records. That line must be an `#include` directive, a computed one included; opened by any other directive (`#include_next`, `#import`), the header is refused there. A second include that a guard or `#pragma once` skips opens nothing and does not count. A run that opens no user header is not touched by items 25 to 27. Files are compared by identity, never by the spelling of their name.

25. **Above the last include the primary file holds only what cannot reach a header.**
    - **Directives.** Accepted there: `#include` lines; the conditionals (`#if`, `#ifdef`, `#ifndef`, `#elif`, `#elifdef`, `#elifndef`, `#else`, `#endif`; 0011 item 4 judges what they read); `#error` and `#warning`; the null directive; the pragmas `once` and `GCC diagnostic`; and a `#define` whose name
      (i) is no identifier of **any file that the front end opens but the primary one**, protected files included (1721), their skipped groups and `#define` bodies too, nor of a command-line macro's replacement list; the scan errs toward finding a name (a word in a protected file's comment or literal counts), and
      (ii) is expanded in no such file: no macro invocation record of it has its own start or its root's start there, or a start that is not known, an erasing one included (roots, not parents: `internal/notes/m5b.md`; a name that a header pastes is seen only here).
      Every other directive line is refused at its own line, live or in a skipped group: `#undef`, `#pragma push_macro` and `pop_macro`, any other pragma, `#line`, `#include_next`, `#import`, `#embed`, a directive of another name, a `#define` that fails (i) or (ii). The scan of the directive lines leans on `ambiguous_source_text` (0074 item 18) and is checked against the front end: every macro definition that the front end places in the primary file above the last include is a line that the scan returned, else exit 3.
    - **Text.** No live text of the primary file stands above the last include: (N1) no token of the primary file, its directive lines apart, stands in the output before the output last leaves a user header; and (N2 i) no macro invocation record whose root starts in the primary file above the last include, or at a place that is not known, starts outside a directive line or ends outside the directive it starts in (an invocation that expands to nothing, or that takes the header's text as its argument, leaves no token of its own: `DROP(`, the `#include`, `)` made a header's contract vanish and was accepted). So a declaration, a definition, a typedef, an alias, a using-directive, an `extern "C" {`, a namespace or a body opened around an include, an initializer that includes its data are refused. The text of a skipped group is no live text and reaches nothing.
    - **The primary file is read once.** A run in which the front end opens the primary file again as an include, under any name (a header's `#include "a.c"`, an include of itself, a symbolic link), is refused: that copy reads what stands below the include.
    - **Two builtins name the including file:** the identifiers `__BASE_FILE__` and `__INCLUDE_LEVEL__` in a user header or in the replacement list of a command-line macro, and an invocation record of `__BASE_FILE__` that starts in a user header, are refused in a run that opens a user header. (A pasted `__INCLUDE_LEVEL__` is harmless: the level follows from item 29's premise. `__TIMESTAMP__`, `__DATE__`, `__TIME__`, `__COUNTER__` and `__LINE__` are refused in a contract today.)
    - **Reports,** always in the primary file: one for each refused directive, at its line; one for the live text, at its first line; the re-included primary file and the builtins at the `#include` line of the primary file that brings the file in. The text for a directive or live text: "this stands above `#include "<h>"` (line `<n>`): a header means the same in every file only if nothing of this file comes before it; write it below the includes, or in a header"; for a `#define` it says which file and line holds the name.
26. **What a user header begins it ends.** (N3) Where the output last leaves a user header, the tokens so far nest their brackets, `()`, `[]`, `{}` and the digraphs `<%`, `%>`, `<:`, `:>`, each closed by its own kind and none left open; and the last token is a `;`, or it is a `}` (`%>`) and the next token of the output, in whatever file, is an identifier or a keyword that is no spelling of an operator (`and`, `or`, `xor`, `bitand`, `bitor`, `not_eq`, `and_eq`, `or_eq`, `xor_eq`), or `[[`, or there is none; or no token stands before. (`static const int N = sizeof (char){ 0 }` at the header's end and ` + 2;` in the `.c` file was accepted: a `}` alone ends nothing.) (N2 ii) Every macro invocation record whose root starts in a user header ends in the root's start file or in its own start file. And no `#` of the output stands inside a line (an invocation that crosses the end of a file puts the line marker there). Else the include is refused, at its line. So no declaration, contract or macro call that begins in a user header is finished by the primary file (`... ensures(r, r ==` at the header's end, `3)]];` below the include). It is judged on live text: a skipped group can balance the brackets of the raw text, and an include guard's `#endif` is the last line of nearly every header. (An attribute that the primary file writes behind the `}` of a header's structure changes no type: every one that would is refused by 0011 item 7.)
27. **What the primary file completes** (1718). A *completed type* is a structure or union that the primary file defines, an array whose bound it gives (`extern int table[];` in the header), and every type that holds one by value (a member, a base, an element, a template argument). In what is **written in a user header**, a completed type may stand only as the pointee of a pointer, or of a member that is one and is not `owning`, which is compared with `==` or `!=`, copied, or passed to a specification function that this item judges in turn. Everything else is refused:
    - every permission atom over it, over a pointer to it or over an element of it: every atom of 0037 and later records, the ranges, the blocks and `cerastes_live` included (`cerastes_live` goes beyond the words of 1718; whether its encoding is free of the layout is not established: M8), and `cerastes_owns(*p)` over a structure completed later, accepted since question 745 (where the structure is completed in a header it stays accepted: 1730);
    - every predicate application over it or over a pointer to it, and an `owning` marker, with or without a count, on a parameter, a result or a member that such an atom covers, to any depth;
    - `sizeof`, `alignof`, a member of it, arithmetic, a cast, `cerastes_old(*p)`, `cerastes_whole` and every other use.
    **Where it looks** is decided by where the text is written, not by item 8's walk: every permission atom, predicate application and `owning` marker written in a user header that a contract of the unit reaches: in a contract (item 8's kinds), in the body of any specification function reached (a predicate or getter over an instance in C too, which item 8's walk does not enter: its reason, a header's usable `static` names, does not hold here), on a member.
    **Carriers:** the front end moves the `decl_position` of a structure to its definition; an array is judged by the header's declaration (`declared_type` without a bound). A position that is not known counts as the primary file's. An atom is *written in a user header* when its own argument's text is: its `orig_seq` or its `seq` position lies in one, or is not known; a token of a protected file's macro is read at its `seq` (`cerastes_old`'s cast belongs to who wrote `cerastes_old`), and a header's macro that the primary file invokes over its own structure (`#define OWNED(p) CERASTES_REQUIRES(cerastes_owns_block(p))`) is the primary file's own contract. The report stands at the definition in the primary file and names the header's contract; its way out: define the structure in a header, a private one that only this file includes is enough.
28. **Item 8's rule stands unchanged** (a header's contract over a file's own `static`, constant or specification function body). Items 25 to 27 report only in a run that has no other report: item 27 at the end of item 8's walk; items 25 and 26 in the driver, unconditionally, behind every gate of the back end and every comparison of the two readings, whose output they read (it is kept until then). So every refusal of today keeps its text. The files that the output names and the files of the front end's records are one set. An invocation record, a source file or an output that is missing or not as expected is an internal error (exit 3), never a skip.
29. **What it claims** (1702, 1717, 1721). Two files for which the front end opens the same files under the same names, system files included, in the same order, in the same language and with the same options, read every user header in the same state: by items 25 and 26 nothing of either file's own text reaches it. So every contract written in a user header reads alike in both, and each has the contracts the other has; item 27 covers what a file completes afterwards. It leans on 0011 item 4 for what no scan sees: a paste into `defined` (`#define T(x) defined(x##IT)`, refused there), `_Pragma`, a name outside ASCII, a linemarker.
    **Still trusted,** and on the page (M8's comparison of contracts between files; M6 must let item 8's walk enter predicates and getters when it lifts the refusal of an instance in a contract without a body):
    - a file that opens other files, or opens them under other names or in another order: another system include, an include chosen by a conditional or a macro of its own, another `-I`, a header reached another way;
    - `-D` and `-U`; C against C++ (`sizeof('a')`) and every other option; a file that changes during the run (0011 item 4);
    - a contract that a `.c` file writes itself, about anything: on a function of another file (0011 item 6), about its own `static` (item 8) or its own structure, or by a header's macro or template that it instantiates over its own things (item 27's `OWNED(p)`);
    - a contract in a protected file (vlibc's, a library's) read below the primary file's own text: 0011 item 4 guards its macros, nothing else of it is asked here;
    - C++'s one definition rule (`extern const int N;` in the header, `inline const int N = 3;` below).
30. **Refused more widely than the hole needs** (1717, 1720; the narrower rule is M8's), each with its way out: a header that a macro of the `.c` file configures, with a contract in it or not (an X-macro list, a per-file value, `#define FOO_IMPLEMENTATION`): a small header holds the `#define` and then includes the other; own code above the include of a header that no contract depends on: the includes first; a data include in mid-file: none before M8; a feature-test macro above a user header: into a header that every file includes first (`-D_GNU_SOURCE` is no way out, against the text of question 1721: 0011 item 2 refuses a reserved name as `-D`); a `#define` above the includes of a name that a system header happens to hold (`N` is the parameter of a macro in glibc's `<string.h>`): below the includes; a header whose last `}` is followed by a `;`, a `*` or `::` of the `.c` file: end the header with the `;`, or put a declaration that begins with a name first; `cerastes_live` over a structure that the `.c` file defines: the private header of item 27.

| Table | Question | Outcome (2026-12-27; the reports: `internal/pending/s18/s1/`) |
|---|---|---|
| T-H1 | which verified or `error` tests and doc examples would items 25 to 27 refuse | items 25 and 26: none (138 of 13,060 verify tests include a user header; 27 have own text or a directive above it: 26 `rejected`, one `verified` whose three `#define`s pass (i) and (ii); N1, N3 with the next-token rule and the `#` test hold on all 72 runs of the 39 verified and `error` ones, N2 too); item 27: two, `contract_incomplete_in_header.c` and its twin (question 1730: their structure moves into a private header, their `expect:` lines stay) |
| T-H2 | the carriers | the output, with the invocation records, and a new scan of the directive lines (`pp_directives`); the output alone is not enough (an invocation that crosses the end of a file), nor is the raw text (skipped groups), nor the IL (no end position of a declaration) |
| T-H3 | an accepted `#define N` against every way a header can read it | (i) or (ii) refuses each, but a paste into `defined`, which 0011 item 4 refuses; the primary file opened again and `__BASE_FILE__` were outside both: added to item 25 |
