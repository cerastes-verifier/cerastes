# 0084 — What the front end vouches for in a constant (M5b "keep what was written")

- **Status:** **filed** (2026-12-27, M5b keep-written, half A, before any commit of the fork's code: invariant 6), written from §2 of the plan `.claude/plans/m5b-keep-written.md`, approved by the owner on 2026-12-26, after the tables T-V, T-O, T-C, T-N of A0, two calls of counsel and the advisor's read (Fable): `internal/pending/m5b-keep-written/a1/` (`tables/`, `counsel-report-1.md`, `counsel-report-2.md`, `advisor-report-1.md`). From its filing on it wins over the plan.
  **What differs from the approved text:** value 3 of the field is "an enumerator as named", not "an address as written" (84 bare uses of enumerators in 42 test files met no clause; no test reads a bare address); an aggregate with members carries the field itself (the advisor's B2); value 2 is set by the callers that handle the written form (B1); M5 has two carries and more forms; in M9 the operand, not the constant, remembers the range, so that no position of the IL moves; C1 (c) to (g) are more exact and "last gate only" rows exist; C3 says in which places an array type without a written bound is accepted (**question 2011**, unsound and older, found by A0; the owner, 2026-12-27: "A", half B closes it).
  Settled by the planner for the owner's review: 2003, 2004, 2009, 2010.
- **Parts:** F (the fork, half A): the field, the kept expressions, `__builtin_memcmp`, the pragma operator's event. C (cerastes, half B): C1 to C3 and C6 with its Commit 2, C4 and C5 with its Commit 3. Until those commits, record 0020's amendment of 2026-12-26 is what cerastes does.
- **Amends** (with half B's commits) 0020, "Amendment (2026-12-26 ...)": item 5 (how a constant shows what it is, and "Not closed") is replaced by C1 to C3; item 3 gains C4's sentence; item 7 points here; 0024 items 2 and 3 (the readers of a `static_assert`'s condition ask C1, the skip of item 3 stays), item 6 (template arguments, through C3); 0074's amendment of 2026-12-26 (C5). No new category, no new tag, no `inhale`, no axiom, no trusted row. No file under `src/vir` or `src/viper` changes; under `src/driver` only `two_readings.cpp` and its self-test, for C6's keyword (**question 2016**, the owner, 2026-12-27: "a").

## Context

The front end folds a constant expression to a value. Mostly it keeps the expression that was written behind the value, and cerastes judges that expression. Where it does not, the value looks in the IL exactly like a literal: **a literal has no expression by design** (`il_def.h` 4798), so "no expression" means both "the program wrote this number" and "the front end computed it and dropped what was written".
The front end's value need not be the compilers' value (another library, another `sizeof`, another run of compile-time code), so a dropped expression is a wrong verification: `constexpr int x = (int)sizeof(char[DIFF]) + 0 * (int)sizeof(std::string_view("").find('a'));` is 2 for the front end and 1 in the binary (question 1616; 33 programs verified on the day of the planning, `internal/pending/m5b-keep-written/wrong-programs.md`).
Commit 3 of the pin move closed five such ways with rules that test what is *missing* (a position, a call mark, a name in the text); each was passed by leaving out one thing more.

**What was measured** (`internal/pending/m5b-keep-written/planning/`, `.../a1/tables/`): one upstream commit, `20f4cc541d`, drops all four probes and an everyday form (`enum { W = 2 * 8 };` at namespace scope, `constexpr int x = W + 1;` in a function); EDG's own flag of this kind, `is_simple_zero`, is inherited wrongly by results that start as a copy of an operand; other sites drop expressions, and some can keep nothing in principle (a template argument at its instance, an enumerator without `=`, `#if`).

**Why both a mark and the kept expression.** The expression alone cannot be the sign, for the reason above: a site that the fork misses would still look like a literal and be verified. The mark alone would refuse ordinary programs. So *the mark makes acceptance positive (a miss is refused), the kept expression keeps programs accepted.* What the fork now keeps is *seen*, not refused: a wrong program whose expression is kept is refused for what it holds.

## Decision

**F. The fork.**
- **M1. The field.** `a_constant` gains a two-bit field (name: the implementer's with counsel), default 0, "not
  vouched for".
  *1, "a literal":* the value of one literal token (integer, character, floating, `true`, `false`, `nullptr`, `__null`), or
  of the string literal tokens that the language joins (or of its first characters, where the array that it initializes is
  shorter), in its own type or in the one that M5's carries give it, with nothing applied but parentheses or the braces of
  an initializer; **on an aggregate with members: the braced list that was written** (or the part of one whose braces were left out). On a string it says that a token gave
  it, not that the program wrote it: `__FILE__`, `__BASE_FILE__`, `__FILE_NAME__`, `__DATE__`, `__TIME__`,
  `__TIMESTAMP__` and `__VERSION__` give such tokens too (record 0075 item 2).
  *2, "a zero of the front end's own":* the value of an initialization that writes no value (`{}`, `int{}`, `E{}`, a member
  or element that has no initializer of its own, the `return` added to `main`), and an aggregate without members that such
  an initialization makes.
  *3, "an enumerator as named":* the copy of an enumerator's constant that a use of its name makes, with nothing applied but
  parentheses; the copy keeps the enumerator's name and type. An enumerator's definition never holds 3.
- **M2. Birth.** Value 1 is set where the primary-expression scanner makes an operand from a literal token (`expr.c`
  45873, 45893, 45964, and the keywords' sites 45918, 45938, there after the zero is made and converted), by the token's
  kind: not for a constant that a module or an injection supplies, not in the lexer (`#if`, pragmas, attributes, the message
  of a `static_assert`); on the string that a literal operator's call gets as its argument (`"abc"_s`: the token's own text;
  not on a number's), since it is shared with every literal of that text (libc++ has `""sv`); and on an aggregate with members where `decl_inits.c` makes it from a written list. The bytes of an
  `#embed` are integer literal tokens by the language and hold value 1; cerastes refuses the directive itself (record 0075
  item 10 (h)). Value 2 is set only at Table O's sites, after the zero is made and converted; **on an aggregate by the caller
  that handles the written form, on it and on the empty base aggregates under it, never inside
  `make_value_initialized_constant`** (one of its ten callers is a read of a subobject that a list left out, picked by a
  computed index: `folding.c` 12546). `make_sym_constant_operand` writes the field on every path: 3 when the symbol is an
  enumerator, 0 otherwise (a template parameter, whose argument may carry a value; a non-standard member constant).
- **M3. Default.** `clear_constant` sets 0, and so does `set_constant_kind`: a result that the folder, a converter or the
  interpreter builds, also in place, is not vouched for. Every birth sets the field after both.
- **M4. Losing an expression never leaves a mark: a constant of the IL never holds both an expression (or a reference) and a
  value of the field.** `copy_constant` from a constant with an expression or a scope reference sets 0; the functions that
  put a constant into the IL (`move_local_constant_to_il`, `alloc_unshared_constant_full`, `alloc_shareable_constant`) set 0
  when it has one; so does every site at which a constant loses an expression that it had, is copied without it, or gets
  one after it was allocated, a raw copy that leaves a scope reference behind included (Table C, part 2: a closed list by
  search and by the compiler's list).
- **M5. A copy of an operand is not a literal.** 0 is set at every grammar form whose result can be an operand's own
  constant: unary plus, a cast (same type too; a braced functional cast with an empty list converts no operand and keeps
  value 2), `?:`, the comma, GNU minimum and maximum, `_Generic`, `__builtin_choose_expr`, `__generic`, `__real` and `__imag`, a member
  selection that yields a constant (`s.A`, `p->A`), a builtin that returns an argument (`__builtin_expect`, `abs`, `fabs`,
  `ceil` and their kin), a statement expression, `__extension__`, `__builtin_addressof`, an element, member or `*p` read of
  a constant, the value of a named constant, an enumerator made by increment or truncated in place. A site that
  hands on an IL constant itself copies before it clears. **Where M4, M5 or M9 clears a container, the containers and
  members inside it keep what they hold** (`__builtin_choose_expr` or `_Generic` over two compound literals: the container holds its expression and no value,
  the members of the list that was picked hold "a literal"); only the value of a named constant is copied with its members
  cleared. A member's field says that the member was written, not that its list was the one the program uses: C1 (e).
  Parentheses keep the field. **Two conversions carry value 1,** each only from an integer or character literal to an
  integer type (no enumeration in the first, no pointer) and only when the value is the same integer before and after, the
  sign included: the one in `cast_operand_full` that records `orig_type` alone, and the
  conversion of an enumerator's literal initializer to a fixed underlying type
  (`check_enum_value_for_fixed_underlying_type`). Table C, part 1, is the closed list by grammar form and by site.
- **M6. Sharing.** The field is part of the strict comparison of shared constants, for every kind of constant but a string.
  A string is shared by its bytes as before, since the front end compares the addresses of strings by it
  (`__builtin_FILE_NAME() == "x.c"`); **one that is shared between constants whose fields differ holds 0,** whichever came
  first (question 2012: the literal loses its mark, a computed string never gains one). A string that is no
  expression (the message of a `static_assert`, an attribute's argument and their kin) is not shared at all: it has no field,
  and would take it from every literal of the same text (libc++ has `static_assert(..., "")`).
- **M7. Shown.** `il_display` prints it when it is not 0. A feature macro (`EDG_CONSTANT_VOUCHERS` or the
  implementer's name) is defined beside the series' others; `ext_intf.rst` states M1 to M9.
- **M8. What it does not promise.** IL written and read back, and a template instance's copies, may lose it; they never gain it.
- **M9. The range guard** (M5 is the rule, this is a net behind it). The *operand* remembers the range that its literal, or
  its enumerator's name, was written at: set where M2 sets value 1, and for value 3 at the end of `scan_identifier` (a
  qualified name has its range only there); null in every operand made otherwise. The parenthesis scanner compares the
  operand's range with the remembered one before it widens, and remembers the wider one only if they were equal;
  `cast_operand_full`, which builds the operand anew, hands the range on when the conversion is implicit and the field is
  still 1 or 3 after it. Wherever an operand's constant becomes a constant of the IL (Table C: every such place, the bounds of C
  and of `new` and the arguments kept as operands too), the comparison is made once for
  the operand and holds for every constant that the site makes from it: value 1 or 3 survives, on the copy, only if a range
  is remembered and the operand's equals it in all four coordinates (`seq`, `column`, `orig_seq`,
  `orig_column`: inside a macro the first two are the outermost invocation's). It does not see a form whose first and last
  tokens come from the same place of one macro's text (`#define ONE 1`, `(ONE == DIFF ? TWO : ONE)`), nor what is folded on
  IL nodes, nor a form that hands the operand on with its range unchanged; and it is not behind value 2 or a container's
  members. **Shown to bite:** the forms' tests run once on a build without M5's operand-level clears; each form that Table C
  says M9 sees shows 0 there, each other one keeps the field, and the output is kept. The remembered range is the front end's own and no part of the IL: no constant's position changes.
- **K. Kept expressions.** A tree that refers to a file-scope constant is not "mixed" for that reason: the expression
  behind such a constant is the constant's own. Below a file-scope constant a file-scope node no longer counts as the tree's
  own; a node of a function's region, or one that names a block-scope variable, still makes the tree mixed, however deep it
  stands (the verdict is the walk's over the whole subtree, not the region of its root). The drop of `20f4cc541d` stays for
  trees mixed otherwise.
- **D. A constant with an expression behind it is not a definition** (question 2013, unsound and older; Audit M, F3; bug 0044).
  The front end shares the use of an enumerator with its definition, and took the definition also where a construct had put
  an expression behind the use: `_Generic(n, int: B, default: A)` left B alone in the IL, no `_Generic` and no operand, in an
  expression, a bound, a bit-field's width, in C and C++. A named constant that holds an expression or a scope reference is no
  definition and is not shared as one, and a construct that puts an expression behind its operand's constant takes
  `is_named_constant_definition` off it. A selection that leaves no node (EDG's `__generic`) does the same and clears the field.
- **V.** `__builtin_memcmp` folds to -1, 0 or 1. **E.** A pragma operator's event carries the macros that its operand's
  tokens came through and the positions of `(`, the string and `)`.

**C. cerastes.**
- **C1. A constant is accepted only when** one of these holds:
  (a) an expression stands behind it, found as a node (its own, or the one that the scope's reference yields: the flag
  alone is no sign), which is then what is judged; **where a constant has both, the reference's expression is the written one
  and is judged:** its own can be shortened (the bound of `int a[sizeof "ab"]` in a function holds `sizeof` of the string's
  *type*, and the reference keeps `sizeof "ab"`). A constant's node in it is a read, and C1 is asked again.
  **"Is what is judged" holds for a null pointer and for an address too** (questions 2018, 2020 and 2021; unsound and older: a
  reader took them from the folded value). *A null pointer* is one whose expression, through parentheses and casts, ends in a
  zero that meets (b), (c) or (f), in an initialization that writes no value (`P()`), or in a `const` pointer object so
  initialized (not one of a `static` local). *An address* that is taken from the constant is `&v` or the decay of the named
  array `v`, through parentheses and casts, `v` the constant's own variable. *A member or an element* of a `const` object or of a written
  temporary, read by a path of `.` and `[]` (`s.p`, `q[2]`, `m.p[0]`; the `[]` since the merge with S15's `const` arrays), is judged by its
  own constant in that object's own written list, found by walking the list from its root; an index is a literal, an enumerator or a
  `const` object so initialized, inside the bounds; a place that the list leaves out, itself or with what stands around it, is
  null, unless a default member initializer stands there. An address takes the `.` steps only (an element's address has S15's
  readers). Everything else is refused: a computed value or index, an array designator, a repeat, a copy, a union, a base class,
  a `mutable`, `volatile` or weak object;
  (b) it is an integer, a floating or a string constant, the field says "a literal", it has no expression and no reference, and `orig_type` is NULL, or it and the type are
  integer types (the carry vouches that the value is unchanged); a string's bytes are read only through record 0075 item
  10 (d);
  (c) the field says "a zero of the front end's own", and its value is zero by its kind (an integer, `false`, `+0.0`, a
  null pointer) or it is an aggregate without members, but for the empty aggregates of its base classes;
  (d) it defines an enumerator whose position supplement is present and holds a null `enum_value_range` (nothing was
  written), the enumerator before it in the same enumeration meets C1, and its value is that one's plus one (0 for the
  first), which cerastes computes;
  (e) it is a container: **an aggregate with members whose own field says "a literal"** and whose members each meet C1; a repeat, by the constant that it repeats; a
  run-time element (`ck_dynamic_init`), by what it holds (nothing, an expression, a constant, a constructor's arguments;
  any other kind is refused); a field designator, which holds no value (an array designator is refused). An aggregate that
  meets (a) as a whole covers its members *only for a reader that reads the list behind the expression*. **A member's value
  taken from the front end's folded list is accepted only when the member meets C1 by itself and every container around it,
  out to the constant that the reader started from, was judged too:** each by its own field, or by its expression, read as an
  expression. The member alone is never enough, nor the member with the list next to it (re-read M2, N-c; counsel's third
  call): in `__builtin_choose_expr(sizeof(long) == 8, (struct R){{8, 9}, 1}, (struct R){{10, 11}, 1})` only the outer list holds 0,
  and `{8, 9}`, 8 and 9 hold "a literal". *As built:* where a folded list stands for a temporary `S{1, 2}`, for `S()` or for a
  copy of a `const` object of a verified file or of a part of one that the same walk finds (`struct S t = u;`, `struct P t = T[1];`), the written list is judged out to its root, each leaf's
  expression included, the two lists are compared, and the folded one is read, so that the Viper is what it was; a difference is
  an internal error. The leaves of an automatic `u` are judged at `u`'s own declaration in the same function;
  *For (a), (d) and (f) alike: an enumerator of an enumeration that no verified file declares meets none of them* (question 2033,
  unsound and older: `error_collate` is 1 in libc++ and 0 in libstdc++, and an index, a bound or a `case` label took it; record 0018 item 2 refused it as a
  value only);
  (f) the field says "an enumerator as named", it has no expression and no reference, it is not itself a definition, its
  type is an enumeration, or the `int` that the IL affiliates with one in C, in whose list exactly one enumerator has its name, that enumerator meets C1, and the two values
  are equal;
  (g) it has a row in Table O marked "last gate only" and meets the row's condition: the last gate passes over it, and **no
  reader accepts a value by (g)**.
  Everything else is refused where it is read, `unsupported_expression`, "a constant that the front end computed without
  keeping what was written". A position, a value of zero, a string's kind, a keyword flag and "inside an element" are signs
  no longer; a position outside the verified files excuses nothing that a verified function reads.
  *One excuse by position is left* (Audit E): `reject_library_size` skips the size of a library's class that a system header
  writes in its own text. Without it a program that only includes `<filesystem>` is refused (`shared_ptr.h`). No program is known
  that reads such a value through verified code; home: the C++ library row (record 0083).
- **C2. Every reader asks C1,** the four that did not and the five that asked in silence included. Record 0020 item 5's
  exception stands here and in C3: a `static_assert` whose condition calls a library function is the front end's alone.
- **C3. The last gate.** Behind every other refusal, in C and C++: every constant that the IL of a verified function
  holds (its scopes' constants, its expression nodes, the scope's references), the `bound_constant` of every array type
  and the template arguments of every type that it names, and the constants of the file-scope entities at positions of
  a verified file meet C1. *At a constant that meets (a) the gate walks the expression,* not the folded value nor its
  members. *Not walked, by who holds them:* the message of a `static_assert`, the constant arguments of the allow-listed
  attributes (record 0011), and the target of an address constant that meets (a) (a reader of the target's bytes asks C1 of
  the target); an address constant that does not meet (a) is refused. **No template argument is accepted by the field:** a type of a verified function whose instance has a constant as an argument,
  or an array bound inside a type argument, is refused. The front end keeps one constant an instance, that of the naming that
  came *first*: after `S<5> a;`, in a header too, `S<DIFF + 4> b;` names the same instance, and nothing in the IL says what was
  written there (Audit M, F1; the literal naming `S<5>` is refused with it until M5's planning keeps something of each naming).
  **An array type with a count and no `bound_constant`**
  is accepted **only** in these places, and every other occurrence is refused, written or not (a type operand of `sizeof` or
  `alignof`, `__typeof__`, `decltype`, a deduced type, a typedef, a pointer or reference to it, a member, a template
  argument, the hidden variable of a range `for`):
  (i) the type of a variable whose `declared_type` is an array without a count (`int a[] = ...`; a typedef, a `__typeof__` or
  `auto` shows there), of a compound literal or a `new` written with `[]`, whose own initializer meets C1; cerastes counts the
  list's elements or the string's bytes itself; and, since the merge with S15, the same count under `__typeof__` or `decltype` of
  such a variable where it is `const` (`const int a[] = {1, 2}; __typeof__(a) b;`; of a mutable one it is refused, although right);
  (ii) the type of a string literal that meets C1 and whose token has a written position (record 0075 item 10 (d): the token
  of a predefined or command-line macro has none). *"Written" is read from the front end's records of the macro invocations*, since
  such a token does have a position: in the literal's range, at any depth, stands no predefined or command-line macro and none
  that a system or library header defines (`<cerastes.h>` excepted: record 0074 compares its expansions), and a string that
  `#` made is `#param` or `#__VA_ARGS__` of a macro that the program's text invokes, or stands at the end of one chain of macros
  that only hand the argument on (`XS(x)` to `S_(x)`; no `##`, no `__VA_OPT__`, no named variadic list), and inside the argument
  nothing is expanded but macros of `<cerastes.h>` whose bodies are not empty (question 2025: the front end counts white space
  around an empty expansion otherwise than gcc and clang, and a system macro's text is the library's; `XS(VERSION)` is refused with it). Shown by
  40,488 generated texts in C and C++: 30,952 accepted, each length equal in the front end, gcc 16 and clang 21. *Not seen by it:* a name that is a macro only in the library that the build links
  (`XS(LC_ALL)` behind `<string>`, question 2032, older, C++ only), and a literal that touches a macro's name (2029). "Predefined" means the
  front end's own set: what gcc alone predefines is record 0011 item 4's stated residual. *Refused although right* (re-read E2; a home in half B's next
  session): the length of a prefixed or raw literal in a bound (`sizeof(u8"ab")`, `sizeof(L"ab")`, `sizeof(R"(ab)")`), since the test takes ordinary literals only;
  (iii) the type of an expression over one of these: the variable, the string, `&`, a decay, a subscript, under `sizeof` and in
  a bound too;
  (iv) the function-name variable of Table O: its declaration and its decay as the argument of a call.
  (v) the decay of a string that meets C1, where neither its bytes nor its length is read (the stringized condition and the
  `__FILE__` that C's `assert` hands to the library): the gate passes over the type there; a reader that takes the bytes or the
  length asks (ii).
  (Question 2011: `sizeof(__typeof__(__PRETTY_FUNCTION__))` is 18 for the front end and 22 in g++'s binary, and
  `char b[sizeof(__FILE__)]` has the length of the path that the command line spells; both verified.)
  One report a line, none on a line that has one. What stands *behind* an accepted
  constant is judged by today's readers: the encoder where it encodes it, `reject_bounds` for every bound in C++.
- **C4. Bounds.** Record 0020's list stands. In a `sizeof` or `alignof` operand inside a bound, what is accepted is what
  the same operand is accepted as outside a bound; the refusals of a run-time bound, a lambda, a statement expression
  and a library class's size stand there too (the last until 2026-12-29: record 0083 item 7 accepts it where the operand is the type).
  **One exception: a call** (question 2019, the owner, 2026-12-27: "B"; 2002 (a) promised it). Outside a bound a call in a
  `sizeof` operand is `side_effect_not_evaluated` (record 0020 item 5); inside a bound, in C++, it is accepted where every callee is
  named directly and declared in a verified file, nothing in the operand names a function or a class of the C++ library (its
  return type or the overload would be the library's), no type in it has a run-time size, and no other effect stands in it
  (`x++`, also as an argument), **and the call can mean one function only:** the callee's name has one declaration in the whole program; its return type is written, not deduced (`inline auto h()`); no type of the C++ library stands in the operand or in the return type, as a class, a member, an alias or an enumeration, as far as the front end keeps the name;
  and **no header of the C++ library is read in the program** (in C++ `<stdlib.h>` and `<cstddef>` are such headers)**:** libstdc++'s `<cmath>` and `<stdexcept>` declare `labs` and `toupper` where libc++'s do not, so that one declaration here can be two in the build (Audit B, B1; re-read B2, B1). Nothing runs the call, and its type is then the declaration's to say.
- **C5. Pragma operators.** An event is the platform's only when its chain is not empty, **the operator itself does not stand
  outside every macro** (its two places differ: record 0074 item 18's refusal, which an empty chain said before the chain held
  the operand's macros too), every macro in it is a system file's, **the operator's own position and every invocation in the chain stand in system files, as today,** and the three
  operand positions and the places where those tokens were written lie in system files. Neither half replaces the other: a
  stringized argument takes the position of its first token, so that a system macro's string around a word of the program
  looks like the platform's by its position. (*Audit C, 2026-12-27:* without the clause in bold a system header that ends in `_Pragma(S(GCC ivdep))` is accepted, the
  pragma binds to the program's loop behind the `#include`, and a program verifies with 63 whose gcc `-O3` binary returns 2; the
  pin's commit holds the clause already. *Still accepted, older, stated in record 0017 item 4:* the same whole operator **inside**
  a system macro (`#define DO(x) _Pragma(#x)`, and `DO(GCC ivdep)` as a header's last text); no installed header was found that ends so; M8.) **C5 does not suffice alone** (Audit P): a system header that ends inside a macro's
  argument (`SYS_DIAG(`), which the program goes on with, gives an event in which nothing shows the program, because an
  invocation has only its name's position; the driver's check of the annotated reading refuses it, and stays (2010). A `__pragma`
  event is refused outright (its operand's middle tokens have no position; cerastes does not run Microsoft mode). The guard
  asks for `EDG_PREPROCESSING_EVENTS` of at least 2.
- **C6.** `noexcept(e)` over a call of a function of the C++ library is refused: its answer is the library's (1615's reason;
  `f05`). *As built:* record 0020's `side_effect_not_evaluated` refuses every such program that was tried first; the gate's own
  message stands behind it as a net, and no program is known to reach it (Audit E). Where nothing reads the value
  (`void g() noexcept(noexcept(std::strlen("")))`) nothing is refused. **The keyword `__generic`** (EDG's type-generic
  selection, a keyword in C only; no other compiler has it: gcc 16 and clang 21 reject a program that uses it, so no wrong
  program is known) is refused in the text of verified code, C and C++, where the names of question 1610 are (the annotated
  reading, after macro expansion: no paste, macro of the command line or of a system header hides it), by its exact name and with
  a text of its own: it leaves no trace, so `n + __generic(1.0,,, x, y, z,,,)` is `n` plus one arm for every reader (re-read M2,
  S1). In C++ it is an ordinary, reserved identifier, and refused all the same. **The words `__real__`, `__real`, `__imag__`, `__imag`** are refused at the same
  place, C and C++ (question 2034, the owner, 2026-12-28: "A"; unsound before, in C++): over an operand that is not complex the front end drops the word without a trace, and for g++ and clang++ `__real__ x` is no plain name, so that
  `decltype(__real__ x) y = x;` is a reference there and an `int` here. Complex types are refused anyway; the price is `int y = __real__ x;` over an `int`. Any other refusal that T-W shows missing is built the same way (2009).
- **C7. The type of what stands under `sizeof`, `_Alignof`, `__typeof__`, `decltype`** (question 2026, unsound and older; the owner, 2026-12-27: half B
  closes it, in a commit of its own). These operators take the front end's *type* of an expression that nobody evaluates, so no reader judged it, and gcc or clang
  can see another type: `sizeof(*(1 ? (void *)(0 && a) : p))` is 4 for the front end and 1 for both compilers. **The operand is accepted only when it is on the
  list below; everything else is refused,** `unsupported_expression`, at the operator, "the type of the operand of ..., which GCC and Clang may compute otherwise".
  The list is read on the written tree: a constant is followed to its expression, the scope's reference first (C1 (a)); a conversion that the front end made is walked through.
  (i) *Leaves.* A literal of a standard arithmetic type (none with a bit-precise, `_Float`*N*, decimal or imaginary type; in C++ no integer above 2^63 - 1 without a `u` that is decimal, which g++ gives the type `__int128`, or has the suffix `z`, which is signed for g++ and unsigned for clang: refused wherever it is written, question 2038; *not closed here:* a literal that a header of the compiler's own writes, `0x0001U` in Clang's `<xmmintrin.h>` and `0x0001` in GCC's: question 2040); `nullptr`; `__null`; a string literal,
  but in C a `u8` one only as the whole operand of `sizeof` (its elements are `char` for the front end, `unsigned char` for both compilers); the name of a variable,
  of a parameter, `this`; in a contract its own names too (a parameter as the contract refers to it, the result, a quantified variable); an enumerator of an enumeration of a verified file (record 0018);
  `sizeof` and `_Alignof` themselves (`size_t`; what stands in them is judged by itself). In C++ no name of the library's (C6's test).
  (ii) *Places.* `.`, `->`, `*`, `[]`, `&`, a decay, parentheses, a reference's own nodes. **No bit-field** anywhere in the operand, a library structure's either (gcc
  keeps its width through operators, clang promotes otherwise).
  (iii) *Operators* `+ - * / % << >> & | ^ ~ ! && || == != < > <= >=`, unary `-`, unary `+`, over operands on the
  list with an arithmetic type, or an object pointer's where the language has it (**in C, under `__typeof__` and in a deduced type, no operator and no `?:` whose own type is an enumeration,** and, as the whole operand, no enumerator of an enumeration with a fixed type: the front
  end keeps the enumeration through `+e`, `-e`, `~e`, `e << 1`, `c ? e : e`, where both compilers have its integer type; size and sign are the same in all of the 56 cases measured, so `sizeof` takes them); an assignment, a compound one, `++`, `--` (their type is the left operand's), where
  record 0020 lets an effect stand unevaluated.
  (iv) `?:` whose arms are on the list. The arms are compared as written, before the front end's own conversions: both arithmetic, or both of one structure type or one sequence type, or
  pointers to one type apart from the pointee's outermost qualifiers (a pointer to an array: the same type), or, where the arms' types differ, **one arm a null pointer as written:** under parentheses only, the literal `0`, `(void *)` over that
  literal (in C), `nullptr` or `__null`. A cast, an operator or a name in such an arm is refused: which spellings are a null pointer *constant* is what the compilers disagree about. The condition has no say in the type, but in GNU's `a ?: b` the first operand is an arm too.
  (v) *What writes its type ends the walk:* a cast, `T(e)`, `T{e}`, a compound literal: the type written there is judged, the expression under it has no say in it. **One form hides it:** of `T{}` with an empty list over a scalar type the front end keeps the resulting type alone, no name, no alias, no template argument, so that `std::conditional_t<(sizeof(std::string) == 24), int, long>{}` is
  an `int{}` for every reader, in evaluated code too, where it picks an overload (found by the C++ library row's audit, 2026-12-28; unsound, older). In C++ such a constant is accepted only where the
  program's text shows no type in front of the braces, a fundamental type's own words, the name of an enumeration, or the name of a plain typedef of a verified file (one that leads, through such typedefs alone, at the pointee too, to a fundamental type or a pointer to one, with no template argument, `decltype` or member of a template on the way).
  *Asked twice.* At the constant's place, as far as the text there can be read; and, because parentheses, an outer brace, a comment, a splice, a digraph, a macro or `sizeof(T{})` each took the type out of that text (re-read Z, all verified wrongly), **once over the program as the compilers see it, behind the macro expansion:** every pair `{` `}` of a verified file whose two tokens stand side by side. What stands in front decides, **and a name is asked before its surroundings** (re-read Z2: where the scan walked back over `<`, `>` and `->` to tell a declaration from an expression, a comparison led it astray, `id(x) < 5 && m > ::Y{}`, twice verified wrongly):
  (1) nothing that names a type: an operator, `return`, `=`, a comma, an opening bracket, a fundamental type's words; the `]` of an attribute or an array's size, the `)` of a function or a condition (behind a `]`, the last name in the parentheses is judged, because `[[a]] (T){}` is no lambda); `final` and `override` behind a function's parameters unless a type of the program has that name: accepted; `decltype(..)`, `typeof` and every other builtin with its operand: refused, but for `-> decltype(..) {}`; the type in the parentheses of a compound literal is judged as a name is;
  (2) a name without template arguments, however it is qualified: accepted if every type, alias or template of that name in the whole program is an enumeration, a class, a class template, or a plain typedef of a verified file as above, which may also lead to a class of a verified file (`typedef struct Node Node_t; Node_t{}`), or if no type has the name and a variable, a member or a function has it (`S() : a{} {}`);
  (3) a name with template arguments: accepted if a class template of the program has the name and no other type or alias, *and the `<` that begins the arguments is certain by the tokens alone,* without asking what the names in the list are (a label or a parameter is in no table: `sizeof &&pair < 5`, re-read Z4; `n::f < n::f`, re-read Z3; both verified wrongly). Walk back from the `>` in front of the braces, over whole bracketed groups, counting each `>` (`>>` twice) up and each `<` down, to the `<` where the count is zero; then on, over whole groups, to the beginning of the statement or of the bracket around it: if one more `<` stands there, the name is refused; so it is where either walk meets the word `operator` (the `>` of `&S::operator>` closes nothing). *Why this is certain* (read by re-read Z5): outside brackets the first `>` ends a list for g++ and clang++ (the front end alone reads one between `?` and `:` as greater-than; such a program has no build), so between the true beginning and the braces every such `>` closes a list, and every list's own `<` is matched by one; a less-than among them can only end the count too early, at a `<` behind the true beginning, which then stands to the left of it, in the same bracket and the same statement. The price: `i < n && X<int>{}` and a list in a comparison's right side are refused;
  (4) *the one place where the surroundings count for a name that (2) refuses:* it is unqualified and stands directly behind a word that is no operator (`T n{}`: two words side by side are a declaration), or behind `*`, `&` and qualifiers that follow a fundamental type's word (`int *pointer{}`);
  (5) the head of a class, enumeration or namespace, from its keyword to the braces without a base clause and without template arguments (behind these the name is judged by (3)); the last name of a base clause is judged as a name.
  **Everything else is refused, also a name that nothing in the program explains.** The name that an unnamed class or enumeration takes from its `typedef` is its own. A template parameter of `<cerastes.h>`, or of a template that the front end declares for itself, is passed by, because no program can name it. This refuses a few correct programs: a library's typedef behind `->` in front of an empty body, a variable or a class of the program that is named like a library's alias (`pointer`, `iterator`) outside (4). What each name is comes from the encoder; without that the run is a tool failure (exit 3). Lookup among types of one name is the language's, the same in every compiler; only an alias has a target that is computed. The way out: `T(0)`.
  (vi) *A call* of a function that is named directly and declared in a file (no builtin): in C any whose name has one declaration and that is not `overloadable` (clang's `<tgmath.h>` is built of such functions: `sqrt(e)` picks its type by `e`; re-read T2), and its arguments are not asked; in C++ one of a verified file or of `<cerastes.h>`, its arguments on the list too, because they pick the
  overload. Its type is the declared one. Where a call may stand under `sizeof` at all is record 0020's and C4's to say.
  (vii) *A function's name* only as the whole operand of `__typeof__` or `decltype`, under `&` or decayed to its address; a pointer to a function stands under `==`, `!=`, `!`, `&&`, `||` (the result is `int` or `bool` whatever the operands are) and as both arms of
  a `?:` over one function type, or beside a written null.
  (viii) *What `<cerastes.h>`'s own macros write, in an annotation or the body of a `pure` function alone:* a comma whose left operand is a direct call of its `cerastes_unfolding_` has its right operand's type; a call through an operand of a sequence type (`cerastes_seq_at`) has the element's.
  (ix) *A statement expression,* in C and as the operand of `sizeof` only, whose last statement is an expression on the list with an arithmetic type that is no enumeration (question 1611 kept it), **and whose block declares nothing but variables written with an integer or floating type:** no reader judges a declaration there, and
  `({ __auto_type t = (1 ? (void *)((void)0, 0) : p); *t; })` was measured with the front end's type (Audit T, B2).
  *Never, outside what a cast, a written type or a C call's argument hides:* a result of type `void`, a function type under `sizeof`, a vector, `_BitInt`, `_Complex`, `_Atomic`, a type with a run-time size; `_Generic`, `__builtin_choose_expr` and
  every other builtin; any other comma or statement expression; a lambda; any node that is not named here.
  **In C++, no `__extension__` under `decltype` nor in the initializer of a `decltype(auto)`** (found by this session's comparison, unsound, older, in `main`): for g++ and clang++ `__extension__ x` is no name any more, so that
  `decltype(__extension__ x) y = x;` is a reference; the front end drops the word, and `y = 5; return x;` verified with the old value of `x`. The node says that it stood there, and the whole operand is searched for it.
  **`_Alignof` of an expression** is refused (all three compilers give a name's own object, and gcc looks through `*&` too); of a type it stays, but for a function type (1 for the front end and gcc, 4 for clang: found by this session's comparison, unsound before) and `void`; and **neither `sizeof` nor `_Alignof` takes a type that is `_Atomic`,** itself or as an array's element, through a name too: clang and the front
  end pad an atomic structure of 3 bytes to 4, gcc does not (Audit T, B4).
  **In C, `__typeof__` keeps the qualifiers** of an lvalue for both compilers, and the front end drops them unless the operand is a plain name: `__typeof__(*p) x` over a `const int *p` is a `const` object in the
  binary. Refused where the operand's node has a qualifier (an array's elements counted; `const`, `volatile`, `restrict`) that the typeref's type lacks (the node's type is that of both compilers in about 200 forms; lvalue or not: a member of a
  returned structure keeps its own), and where a member is named through an anonymous structure or union that is qualified itself (gcc adds its qualifier, the node does not show it); not inside an annotation, where no
  object is made (`cerastes_old(*p)` is written with it). Only the typeref that `cerastes_old`, `cerastes_old_value` or `cerastes_whole` writes is passed over, known by its operand, which is the very argument of that call; never a typeref below it, which is
  the program's own type (Audit T, B1: one `cerastes_old(x)` let every `const` object of `x`'s typedef through); and only where the cast stands in an annotation or the body of a `pure` function and its type is itself the unnamed pointer that the macro writes (re-read T2: one
  macro's text used twice has one written position). **In code, `cerastes_old`, `cerastes_old_value`, `cerastes_whole` and `cerastes_unfolding` are refused in a type too** (`spec_call_in_code`, as the sequence macros were: `__typeof__(cerastes_old(*gp)) x` is no `const` object
  for the front end and one for both compilers, and the compilers read `cerastes_unfolding(P, e)` as `(e)`, an array that does not decay). `typeof_unqual`, which drops them rightly, cannot be told from it in the IL and is refused with it.
  **`sizeof` and `_Alignof` of a type are accepted only by a positive sign that a type was written:** inside a function the front end dropped the operand of a `sizeof` in a local
  enumeration or structure and kept its type, field for field like `sizeof(int)`. The fork keeps the operand there now (question 2030), and the node says when its type was written; a node that holds a type
  without that sign is refused.
  **Typerefs by a list of kinds:** none, a name for a type (an alias, a template's too), attributes of a type, `__typeof__` and `decltype` (of a type; of an expression by the list above), a deduced `auto`, `__auto_type` or `decltype(auto)`.
  **The underlying type of an enumeration** (`__underlying_type`, `std::underlying_type_t`) is accepted for an enumeration of a verified file alone, however it is reached: that of `std::memory_order` is `unsigned` in libc++, which cerastes reads, and `int` in libstdc++, and a call
  that picks an overload by it verified with the wrong one (this session's tests; the kind of question 1617, closed here for this form).
  Any other kind (`__make_signed`, `__remove_pointer` and their kin) is refused unless it stands behind a name that a system file declares (`std::remove_pointer_t`); most such typerefs have no position of their own, so that a missing one excuses nothing.
  **A deduced type** is its initializer's: a local's, where it is evaluated, is code that the encoder judges (a selection and a `u8` string are refused there; of the five null arms that only the front end takes under `sizeof`, four have the type `void *` for all three when they are evaluated, which is refused, and `(void *)((void)0, 0)`, an `int *` here, is refused as a null pointer that the front end computed), but in C
  an operator whose own type is an enumeration is refused in it, as (iii) says; outside a function the initializer is on the list above. (The typeref's own expression is the constraint of the `auto`, not the initializer: the gate goes from the variable.)
  *Where:* in the last gate, for every such node and type that C3 reaches, and for each declaration of a function or a variable at its own position (a contract on a function that a system header declared first); C4 asks the same function for the operands
  inside a bound. A `static_assert` whose condition cerastes does not read (record 0024 item 3: a type trait, a library call, a system enumerator) is not asked by C7: each compiler checks it with its own types, and nothing is assumed from it. *Evidence:* the types of about 57,000 generated operands in the front end, gcc 16 and clang 21 (`internal/pending/m5b-keep-written/b1/tables/operand-types.md`), and this session's comparison of the forms that those leave out, then of the built rule: of about 25,000 accepted rows (operand and program, C23 and C++20) none has another type, size, sign or value category in a compiler; a pair that differs leaves the list.
- **C8. The function that a call picks, in evaluated C++ code** (question 2038 (B), unsound and older). Where the call can reach more than one declaration of the callee's name (those of the callee's own scope, of the scopes around the call and of the namespaces of the arguments' types; all of the program's where it has a `using` declaration or directive), compilers do not always choose the same one, and the front end's choice is taken only where every argument is one on which g++ 16, clang 21 and the front end agree (about 330,000 generated overload sets, session b2).
  Refused, `unsupported_expression`, are: a constant zero that is not written as the literal `0` or as `nullptr`, where an overload has a pointer at that place (`int{}`, `(long)0`, `1 - 1`: which zeros are null pointers is what they disagree about); a string literal, under parentheses, a cast, an addition or as an arm of `?:` too, where an overload has a pointer to a character type that is not `const` there (clang ranks that conversion last, g++ does not: `g("ab")` over `char *` and `bool`);
  a braced list that builds a class (which overload a narrowing or a nested list excludes; one for a scalar, `g({x})`, leaves no trace in the IL, and in 21,000 generated cases the three differ there only over reference parameters, which are refused, or over a string literal). *The reach counts too many rather than too few* (re-read Z: three layouts were missed and verified wrongly): a directive that names an inline or unnamed namespace brings what stands in the one around it; a function with C linkage has one entry however many namespaces declare it, so where one of the name has it, all of the program's declarations count; so they do where an argument names a function with more than one declaration or a function template, because argument-dependent lookup takes the namespaces of every one of them and the IL keeps the chosen one. *Not closed here:* an overload picked by a type of the library, or a library function of the same name that only one library declares (question 1617's kind; the C++ library row).
- **C9. A template argument list, as written** (questions 2043 and 2160; C++ only; unsound, older, in `main`; the C++ library row's session 3, read by counsel). The front end makes one instance for each list of argument *values* and keeps the
  list of the naming that came first; what a later naming wrote is gone. After `typedef std::remove_const_t<int> a; typedef std::remove_const_t<char> b;` and a program's own `extern "C" int abs(int);`,
  `sizeof(std::remove_const_t<std::conditional_t<noexcept(abs(k)), int, char>>)` verified as 1 and is 4 for g++ and clang++: no reader of the IL sees the `noexcept`. Record 0083 item 7 would open the same for every class template
  of the library (`std::pair<short, ..>`). *Rule,* read from the tokens of the annotated reading behind the macro expansion (as C7 (v)'s braces are), in every verified file:
  (i) *Which lists.* A `<` directly behind the name of a class template, an alias template, a variable template or a concept of the program (a member too) where the name is qualified, stands behind `template`, or can be found unqualified: it is declared outside every
  namespace (the front end's own too; an unnamed or inline namespace counts as what is around it: re-read RX4), a using-directive for a namespace that has the name itself (inline namespaces counted, nested ones not), or a using-declaration of the name (read to the `;` outside its brackets), stands in a file outside the chosen library's directories, or a verified file opens a namespace that a library header declares (every word between `namespace` and its `{` is read, whatever stands between: `namespace [[]] std {`), or a verified file declares anything whose own scope is such a namespace, or a class or enumeration inside one, under a qualified name (`struct std::ios_base { .. };` behind `<iosfwd>`: in its body `pair` is found without `std::`; re-read RX2). The back end tells the last from the entity's scope, because an alias of the namespace hides its name from the tokens. **A namespace is the library's if anything in it, in any of its parts, is declared outside the verified files** (re-read RX3), and `std`, `cerastes` and `__gnu_cxx` always: one that the program opens in front of the header
  (`namespace __gnu_debug { struct fwd; }`, then `<debug/safe_sequence.h>`) went by its first declaration and was the program's. Two kinds of outermost `<`
  are comparisons and are passed by, the scan going on at the next token: one with *no token that begins with `>`* outside brackets before the `;` or the bracket that ends its group (not by counting: `(n) < 5` inside a list unbalances the
  count); and one behind `C::` where every entity named `C` is a class or enumeration of a verified file. Inside a list nothing is passed by. *Function templates are left out:* no accepted program names one of the
  library's (a call of it has no contract, 0084 C6 and C7 refuse it under `noexcept`, `sizeof` and `decltype`, and its address is a library function's), and `count < n && n > 0` is ordinary code under a using-directive; whoever accepts a call of a library function template (M5, M7) puts them in. So does whoever accepts a member type or a member function in a program's own class (M7: `element_type` and `operator-` carry a computed type into `pointer_traits` and `iterator_traits`), a class with a library base (its injected name, its member templates, `Derived::rebind<..>`), a specialization in `std` (its body finds `std`'s names) or `operator X<..>`: each is refused today by another rule.
  (ii) *What it may hold.* **Each argument is parsed, from its first token to the `,` or `>` that ends it (`>>` counts twice), by this grammar and no other; what does not parse is refused.** (The first form, a set of tokens in any order, let a value pass that is made of type names alone, `(std::is_trivial<S>())`: Audit X.)
  An argument is a type or one literal: an integer literal, `true`, `false`. A *type* is `const` or `volatile` in any place among: the words of a fundamental type, or one name; then a declarator without a name: any row of `*` (with `const`, `volatile` or `noexcept`'s kin behind it), at most one `&` or
  `&&`, a class's name and `::*`, then at most one group `(` declarator that begins with `*`, `&`, `&&` or `C::*` `)`, then any of `[` nothing or an integer literal `]` and one parameter list `( .. )` with `const`, `volatile`, `&`, `&&`, `noexcept` (without an operand) behind it. A *parameter list* is empty, or types with a comma between them, each with an
  identifier behind it or none, and `...` at its end. So `T()` is the type of a function, as the language reads it, and `(T())`, `T() && U()`, `bool(T() & U())` and `(bool)T()` are no types. A *name* is a chain: `::`, `typename`, namespaces, then a class, an enumeration, a typedef or a **class** template with a list of its own, which is judged by this rule, then a member of these.
  **Inside a list no type is computed from types** (re-read RX): `std::common_type_t<std::is_trivial<S>, std::true_type, char>` holds nothing but names of types, and is `int` for g++ and `char` for clang++ and the front end, because the compilers' answer about `S` is a type there. So an alias template with a list
  (`std::remove_const_t<..>`, `std::conditional_t<..>`) is refused as an argument, and so is a member of a template's instance but for a closed list of names that hand on what the instance was given: `value_type`, `size_type`, `difference_type`, `pointer`, `const_pointer`, `reference`, `const_reference`, `iterator`, `const_iterator`,
  `reverse_iterator`, `const_reverse_iterator`, `local_iterator`, `const_local_iterator`, `key_type`, `mapped_type`, `node_type`, `allocator_type`, `element_type`, `first_type`, `second_type`, `char_type`, `traits_type`, `container_type` (never `type`, and no function, `std::numeric_limits<T>::epsilon()`, which would read as
  a function type). The same holds behind a typedef that leads to an instance. **No trait stands in a list,** as an argument, in front of `::` or behind a typedef: no class template of which an instance is or derives from `std::integral_constant` (but the names `std::true_type` and `std::false_type`), none of `std::conjunction`, `std::disjunction` and
  `std::negation`, which derive from the class that a trait picks (`std::conjunction<std::is_trivial<S>, std::alignment_of<long>>::value_type` is `bool` for g++ and `unsigned long` for clang++), none whose name begins with `is_` or `has_` (a trait of which the program has no instance shows no base), and none with a reserved name. The outermost template may be an alias (`sizeof(std::remove_const_t<int>)`): its own instance shows what it was given, and record 0024 item 6 judges that.
  **A name is accepted only if some type has it, every type of the name is accepted, and no enumerator, variable (constant or not), parameter, static member, member function or variable template has it,** unless `struct`, `class`, `union` or `enum` stands in front (a name that is a type here and a value there: `bool(a && x)` is a function type or an expression by what `a` is). (A constructor is no such function: no `C::C` is a type or a value here. A local variable or a parameter counts only for a name without `::`, since no qualifier finds one, and only where one can be seen: not for a list that stands in no bracket but the braces of namespaces and of `extern "C"`, with no `(` since its declaration began, so that `int g(struct node* node); typedef std::vector<node> Nodes;` stays accepted. An enumerator of a scoped enumeration of a verified file counts behind every `::` (`geo::circle`), and without one where a local could be seen, or if a file outside the chosen library's directories has a `using enum` or a using-declaration of its name; one of a file that is not verified counts behind a class, and without `::` behind such a `using` alone. So this stays accepted: `enum class Shape { circle }; struct circle {..}; typedef std::vector<circle> Circles;`.) What the library has of the name counts only
  where this naming can reach it (a member function only behind a class, an instance or a qualifier that is not known): behind `::` if the qualifier is a namespace of the library's or is not known, or where the name can be found unqualified (a program's own `struct data` or `app::value` is no reason to refuse `std::vector<data>`; a template's parameter is not counted: every template of a verified file is refused today, and M5, which ends that, must count it, because it can hide a type). Of a name with a list behind it a constant of the library
  counts only where a literal follows (`std::less < 0`); behind a class it counts always, and so does a member function of the name. A `>` inside a bracket never closes a list that was opened outside it. *Accepted types:* a class or an enumeration; a typedef of a verified file (in a block too) if each step is a plain typedef or alias (`trk_none`, `trk_is_alias`) that leads to a fundamental type, a class, an enumeration or an accepted
  instance, on whose way stand no alias template, no other member of an instance than the listed ones, no attribute and no array bound that is no literal; a typedef that is no template, declared at namespace or class scope in a file that is not verified, however that file writes it (libc++'s `size_t` is a `decltype`;
  `<compare>` has an `int32_t` of its own inside a class).
  **Everything else is refused** (`unsupported_expression`, at the list, "a template argument that is computed: the front end keeps only what the first naming of the same type wrote").
  (iii) *Where not.* In the parentheses of a `static_assert`: each compiler judges it with its own types, and nothing is assumed from it; a computed list first named there can only make a later plain naming refused.
  (iv) *`<cerastes.h>`'s own templates* (2043). A function template of the header that is no member, whose instance has `expl_template_arg_list_used` (the front end sets it at a later naming too and never clears it), is refused wherever a verified file names it:
  `cerastes::old<int>(n)`. The list of `cerastes::seq<..>`, and that of a member template of `seq` (`s.first<unsigned char>(3)`), is judged by (ii); a list behind `.` or `->` is read only where an instance of a member template of that name has the
  mark, so that `p.first < a && b > c` is a comparison.
  (v) *A contract written again* (C7, question 2039). The walk of such a contract asks a parameter's `declared_type` beside its `type`, unless it is an array: the front end takes the outermost `const` of a parameter's type off, and with it the name of the trait or the `decltype` that
  gave it (`std::add_const<T>::type`; `typedef const decltype(hh(int{}, 1)) L;` and `(int (*)(L))nullptr`).
  `search_constant` gives a finding when it stops at its depth of 64, not silence.
  *The price:* with a using-directive for `std`, `list < n && n > 0` over an own variable that is named like a class template of the library is refused (`list`, `array`, `pair`, `map`, `stack`), not `count`, `size` or `max`; without the directive only a qualified name (`app::list < n && n > 0`), a using-declaration or a file that declares something in the library's namespace meets this; an alias template inside a list (`std::vector<std::pmr::vector<int>>`): write the class; a list of a class that is named like a variable, an enumerator or a member function of the program, and, inside a function or behind the `(` of a declaration, one named like a local variable, a parameter (`struct node` and a parameter `node`) or an enumerator of a scoped enumeration (this one behind a `::` too, and everywhere with such a `using`): write `struct node`, `struct geo::circle`. A name with a list that is also a constant of the library is refused where a literal follows (`std::less < 0`). `read_scopes` says that no local can be seen behind a `}` that `::` follows, and in `[x = X{}] -> ..`; the front end or an older rule refuses these today, and M5 and M7 must look again. *Not chosen:* the front end can keep every naming's list as a typeref (`trk_template_arg_list`) under `CREATE_LEXICAL_TYPEREFS`, another IL layout, off here: for M5's planning, which must
  extend (i) to the program's own templates.
  *Order:* reported behind C7 (v)'s braces, the constants that nothing was kept of, the pragmas and the late errors, before the build's reading, so that a program refused before keeps its message.
  *Held by self-test rows alone,* because an older rule refuses every program that was tried first: a computed array bound inside a list, `true` or a literal bound as an argument, `cerastes::old<int>` outside an `ensures` ((iv) is tested with `owns<int>`), (v)'s `const decltype(..)` typedef (it is
  tested with `std::add_const<int>::type`), the unqualified name in a namespace of the library's that a verified file opens, the finding at the depth of 64.

- **Why sound.** A wrong value reaches Viper only through a constant that C1 accepted. (a) is judged as written, by
  rules that T-W checks on every known wrong program. (b), (c), (e) and (f) rest on M2 to M5: the field is set at a handful of
  places, lost wherever a new value is made, an expression is lost or a range grows, and a place that forgets to set it
  refuses. M9 stands behind values 1 and 3 for every form that works on operands (Table C names the others); behind value 3
  stand also the name, the type and the equal value, so that only a form that *chooses* between two enumerators could pass
  with a wrong one. (c) rests on M2 and M5 alone. (d) computes the value itself; (e) asks each container's own field, from the outermost in, and each member; (g) lets
  nothing be read. (a) leans on K and on who made the expression. Trusted beyond
  that: the lexer's value for a token, as before.
  A container that is made anew, or cleared at its top, is refused whatever its members hold.
- **Half B's duties that the tables found.** (*As built:* `unfold_aggregate` does not open an `enk_temp_init`: three refused
  tests would verify, which nobody asked for (M7); the temporary's list is judged as (e) says.) `unfold_aggregate` opens an `enk_temp_init` as it opens an `enk_initializer`:
  six verified files read the elements of a temporary `S{1, 2}` from the folded list today
  (`memory/struct_literal_member.c`, `struct_literal_value_cpp.cpp`, `struct_value_cpp.cpp`, `struct_value_literal.c`,
  `scalar/constant_front_end_made_values.cpp`;
  `struct_init_self.cpp` already reads the list). A must-fail test for `explicit(sizeof(int) == 4)`, whose refusal was only read.

## Table O: every kind of constant, its maker, its field, its clause

Front end at `9a224d16f2`; seen on probes under a debugger or read in the source, per row in
`internal/pending/m5b-keep-written/a1/tables/to.md`. *Held*: a verified or `error` test holds such a constant (T-V, 17,344
runs over every such test and example; every constant fell into a row). "Field" names the value and where it is set.

| Written form | Made by | Field | C1 | Held |
|---|---|---|---|---|
| a number, a character, `true`; the literal that a macro gives (`INT8_MAX`, `__INT_MAX__`, `__LINE__`) | `scan_expr_full`, `expr.c` 45964 | 1 there | (b) | yes |
| a floating literal | the same, 45873 | 1 there | (b) | no |
| `(5)` | the parenthesis scanner | 1 kept | (b) | yes |
| a `case` label, a bound, a bit-field width, an `alignas` argument that is one literal | scanned as above | 1 kept | (b) | yes |
| `nullptr`; `__null` | `make_zero_operand`, called at 45937 and 45917 | 1 after the call | (b) | yes |
| `"abc"`, `"ab" "cd"`, `#x`; the same as the initializer of an array; `__FILE__` and the six others of record 0075 item 2 (their bytes and their count are refused) | 45893, after `concat_string_literals` | 1 there | (b) | yes |
| `{}` of a scalar, also in a list | `value_initialization`, `overload.c` 26714 | 2 after the call | (c) | yes |
| `int{}`, `E{}`, `P{}` | the same, then `scan_braced_init_list_cast` | 2 kept | (c) | yes |
| `int()`, `T()` | an expression is kept | 0 | (a) | yes |
| `{}` of a class or an array | `aggr_init_class` 3803, `aggr_init_array` 2358, `aggr_init_class_remainder_if_needed` 2886 and 3013 (`decl_inits.c`); the callers of `make_value_initialized_constant` that are written forms: `overload.c` 26660, 26714, `decl_inits.c` 788, 7246 | 2 on the empty aggregate and its empty bases, after the call | (c) | yes |
| a member left out before one that has an initializer | `aggr_init_class_remainder_if_needed`, `decl_inits.c` 3015 | 2 there, not by the flag `implicit_aggr_element` (a member's own initializer has it too) | (c) | yes |
| `P p = {7};`, the rest | no constant | | | yes |
| a member's own default initializer | the interpreter; an expression is kept | 0 | (a) | yes |
| the `return` added to `main` | `check_void_return_okay`, `statements.c` 8294 | 2 there | (c) | yes |
| a braced list; a temporary `S{1, 2}` | `decl_inits.c` | 1 on the aggregate, its members by their own | (e), or (a) as a whole | yes |
| the elements of a list that the front end folded | the interpreter | 0; the elements of a list that a selection picked (`__builtin_choose_expr`, `_Generic`) keep 1 | by the (a) of the container, read through its list; read alone: refused, whatever they hold (C1 (e)) | yes |
| a run-time element `{x, k}`; `.b = 2`; the rest of an array of a class | `ck_dynamic_init`, `ck_designator`, `ck_init_repeat` | 0 | (e) | yes |
| `&x`, a decay, `&a[2]`, `a + 2` | an expression is kept | 0 | (a) | yes |
| an address constant without an expression | none was found in a test | 0 | refused (M8) | no |
| `A = 2`, `A = 'y'` in an enumeration without a fixed type | `scan_enumerator_list` | 1 kept | (b) | yes |
| the same with a fixed type (`enum class G : unsigned char { R = 1 }`) | `check_enum_value_for_fixed_underlying_type`, `decl_spec.c` 5676 | 1 carried (M5) | (b) | no, ordinary code |
| `B = A`, `G = -1` | an expression is kept | 0 | (a) | yes |
| an enumerator without `=` | incremented in place, `decl_spec.c` 6102 | 0 (M5) | (d) | yes |
| the use of an enumerator as an operand, with no expression behind it (D) | the node refers to the definition's constant | the definition's | as the definition | yes |
| the use of an enumerator as a whole initializer, an element, a `case` label, unconverted | `make_sym_constant_operand`, `exprutil.c` 8715 | 3 there | (f) | yes: 84 constants, 42 files, 20 of them verified |
| the value of `const int N = 3;`; `sizeof`, a cast, a fold | an expression is kept | 0 | (a) | yes |
| a `static_assert`'s condition | as written | 1 or 0 | (b) or (a); C2's exception | yes |
| its message; the string of an allow-listed attribute | the lexer's token | 0 | not walked, by its holder | yes |
| `__func__`, `__PRETTY_FUNCTION__` (every `assert`) | `make_function_name_operand`, `expr.c` 43001 | 0 | (g), **last gate only**: the `initk_static` initializer of a variable that is `compiler_generated`, `sc_static`, `is_local_to_function`, without a name and not `is_compound_literal`; a `ck_string` without expression or reference; the array type of that variable is passed over with it, there alone | yes |
| the end of `for (int v : a)` | `check_range_based_for_array_case`, `expr.c` 51657 | 0 | (g), **last gate only**: found by structure (a `stmk_range_based_for`, its end variable's initializer, the second operand of that `eok_padd`), equal to the element count of the range's array type, which is no run-time array | yes, 2 tests |
| the string behind `__builtin_FILE()` | the interpreter | 0 | not walked: the target of an address that meets (a) | yes |
| `&U::n` | `scan_ampersand_operator` | 0 | refused (M7) | no |
| an element under a conversion in a static list of over 1,000 elements | `cast_operand_full`, `exprutil.c` 10733 | 1 where M5's carry holds, else 0 | (b), else refused (M8) | no |
| the operand of `12_w`; a class-valued default argument | | 0 | refused (M8) | no |
| `sizeof(S::m)`, a member named through its class (C++) | the front end keeps the number alone | 0 | none: refused (Audit E; nothing in the constant says what it is; `sizeof(((S *)0)->m)` keeps its expression) | no |
| a template argument outside a template | no expression is recorded; one constant an instance, the first naming's | 1 for one token of the first naming | none: refused (C3; M5's planning) | no |

Kinds without a row (`ck_complex`, `ck_imaginary`, `ck_label_difference`, `ck_void`, `ck_template_param`): refused.

**Numbers that the IL holds without a constant** (`tables/tn.md`): an array's count without a written bound (C3); the index
of an array designator, a range designator's count, a bit-field's width, an alignment, a vector's size, the width of a
`_BitInt`: each belongs to a construct that is refused today; `noexcept(bool)` and `explicit(bool)` keep a constant.

## Table C: the closed lists behind M4, M5 and M9

The whole table, with a probe for each grammar form and a verdict for each line of the compiler's two lists (995 copies and
hand-ons, 172 writes to an expression or a reference), is `internal/pending/m5b-keep-written/a1/tables/tc.md`; the lists
were made by the compiler in two independent ways that give the same 204 raw copies. Lines of `9a224d16f2`.

**What sets the field to 0, by site** (M4, M5):

| # | Site | Form |
|---|---|---|
| E1 | `copy_constant`, `il.c` 6286 | a source with an expression or a reference |
| E22 | `set_constant_kind`, `il_alloc.c` 785 | every result written through it: the converters, the folders, the interpreter, an exploded string |
| E23 | `move_local_constant_to_il`, `alloc_unshared_constant_full`, `alloc_shareable_constant`; `exprutil.c` 23142, 23399 | a constant that holds an expression when it goes into the IL, or gets one after (`var_constant_value_full` and `prep_default_arg_expr` take the expression off, copy, and put it back) |
| E2 | `type_change_constant_full`, `folding.c` 2849 | every explicit cast, `T(e)` and `T{e}`, same type too: cleared unless the conversion is implicit and the types are identical (`{}` and `int x{5}` never reach it as explicit) |
| E4 | the ends of `unary_operation` 3692 and `binary_operation` 6716, `folding.c` | `+`, the comma, GNU minimum and maximum; every other operator builds a new constant |
| E5, E6 | `do_padd`, `do_pdiff`, the base casts, `fold_field_selection`, `folding.c` 5479, 5579, 1241, 1447, 1834, 1926, 6853 | addresses |
| E3 | `cast_operand_full`, `exprutil.c` 10670 to 10800 | sets 1 again, M5's carry with its conditions on kinds and value |
| E7 | `implicit_or_explicit_cast`, `folding.c` 246 | casts that change the type in place, implicit ones too |
| E8 | after a folded builtin, `folding.c` 12068 | `__builtin_expect`, `abs`, `fabs`, `ceil` and their kin |
| E9 | the one `return` of `constant_value_at_address`, `folding.c` 12560; 12625 | an element or member read of a constant, `*p`, the zero made for a subobject left out |
| E10 | `make_sym_constant_operand`, `exprutil.c` 8726 | writes 3 for an enumerator, else 0 (M2) |
| E11 | `var_constant_value_full`, `exprutil.c` 18075 | the value of a named constant (a copy is cleared, never the IL's own; also where a caller copies what it hands out: `folding.c` 7618, `il.c` 21829) |
| E12 | `conv_glvalue_expr_to_prvalue`, `exprutil.c` 23131 | `?:`, `_Generic`, `__builtin_choose_expr`, members and variables as glvalues (a copy, as above) |
| E13 | `do_question_operation`, `exprutil.c` 17342 | `?:` |
| E15 | each line of the list at which a constant loses an expression that it had | M4 |
| E16 | `expr.c` 5581, 20344, 29991, 30228, 16093, 16108, 37509, 43342 | `__builtin_choose_expr`, `_Generic`, `__real`, a statement expression, `__builtin_addressof`, `&*`, a selected member constant, `__extension__` |
| E17 | `il.c` 22942 to 22988, 21655, 21659, 22767, 23107; `exprutil.c` 27770 | substitution of a template parameter, the rescan of `?:`, copies in an instance |
| E18 | `copy_interpreter_object_to_constant`, `interpret.c` 36101; 26914 | the interpreter's results |
| E19 | `decl_spec.c` 6037, 5666, 5706 | an enumerator without `=` (before it is incremented in place), one truncated in place |

**Kept:** parentheses; the braces of an initializer (`int x{5}`, `= {5}`, `(int){5}`); a default argument (the call refers to
the declaration's expression); an attribute's argument; M5's two carries. **The field is set on the operand's constant,
never on the token's global one** (`const_for_curr_token`), which `__func__` reuses (`expr.c` 43005).

**Where M9 compares** (three sites and the parenthesis scanner): `extract_constant_from_operand`, `exprutil.c` 6905 and 6918 (every
initializer, label, bound, enumerator and template argument); `alloc_node_for_constant_operand`, 6132 (every operand of an
expression); the element of a C++ braced list, `expr.c` 48946; the scanner, `expr.c` 30728. **M9 does not see, so they rest
on M5 alone:** what is folded on IL nodes and not on operands (E9, E11, E12, E17, E18, E19), a builtin that keeps its
argument's range, `__extension__`, a form that begins and ends in one place of one macro's text, and the array that C
initializes from a compound literal (`expr.c` 57925).

## Tests beyond the tables

Each form of Table C is a fork test with a literal, an enumerator, `int{}` and a braced list as its operand, in a context
that records no expression (a template argument outside a template). Beside them, must-fail:
`arr[COND].s`, `__builtin_choose_expr` and `_Generic` over two braced lists, a nested one too, read at the inner member; a member whose own initializer folds to 0, left out
of a list; `enum { A, B = <dropped, equal to 1> }` against (d); `__func__` straight after a string literal; a static compound
literal with a computed initializer against (g); question 2011's spellings (`decltype`, a typedef of the `__typeof__`, `auto&`,
a `const __typeof__(...) s` with an initializer of equal length, `char a[sizeof(__FILE__)]`); a header outside the verified
files that defines the constant which a verified function reads; `'\xff'` and `4294967295u` under each carry;
`S<COND ? int{} : 1>`; `(ONE == DIFF ? TWO : ONE)`, refused, and kept in M9's run without M5: the limit is then on record.

## Not built, with homes

- *An address constant as written*, value 3 of the field in the approved plan: no test reads an address constant without an
  expression, so nothing needs it; one is refused (M8). A third bit brings it back.
- *An expression at every site that drops one:* 14 kinds of site, some impossible in principle; with the field a miss is
  refused. *A list of written bounds on the scope:* the same reason.
- *Constant template arguments outside a template* (`S<5>`, `f<-1>`, `S<2 + 1>`): refused; M5's planning decides whether each
  naming keeps what was written (`internal/notes/m5.md`): the instance's own constant cannot say it (C3).
- Lambdas (M7), run-time bounds in C++ (M8), calls in a bound and the text gates of 1610 and 1611 (the compile-time model,
  M6/M7), the size of a library class (the cxx-library session, record 0083): as record 0020's amendment has them.
- User-defined literals, a class-valued default argument, other conversions in a static list of over 1,000 elements: M8.


## As built (half A, 2026-12-27)

The fork's branch `cerastes-keep-written` (from the pin `9a224d16f2`, tip `27b2162025`: `59dcfb6e98`, which the
suites and audits read, and one commit of text; not pushed; half B's pin commit moves
`cerastes` to it): 0035 `fe443d74f1` (K), the field `a8fafbf1ee`, the event `8f77e97627`, 0036 `9e8bb66e3a` (V), the crash fixes 0037 to
0039, 0044 `d864b360cc` (D) and 0045 `5cc08e6f5c` (`pop_macro` gives back the definition that was pushed, question 2014, and its
position, which C5's chain reads).
- **Names.** `a_constant::origin`, `enum a_constant_origin`: `cno_unknown` (0), `cno_literal` (1), `cno_empty_initializer`
  (2), `cno_enumerator` (3); the macro `EDG_CONSTANT_ORIGIN`; the operand's `written_range`. The pragma operator's event
  has four positions (`(`, the operand's first and last token, `)`), and `EDG_PREPROCESSING_EVENTS` is 2. **Half B's guard asks
  for both macros.** `--il_display` prints `origin:` when it is not 0, always (T-D: 19 tests at most), and asserts that no
  constant that it prints holds an expression and an origin (M4).
- **K** stops at a file-scope constant whose whole subtree lies in file scope and names no variable of a block, through a
  lambda's captures too, and only from a node in a function's region (a node in file scope can stand for a constant that is no
  entry of the IL: upstream's `gh-725`).
- **M1.** The field stands on a list whose braces were left out, not on a list in parentheses (`S s(1, 2)`): that one is refused.
  A braced list as a *template argument* holds 0 on the aggregate (M9), one that names its class (`C<B{1, 2}>`) on its members
  too (the interpreter makes them anew). An operand of class type remembers no range, so M9 clears a compound literal that
  initializes an object or a member at file scope in C++ (`P s = (P){11, 12};`) and a nested one at file scope in C: refused,
  where `P{..}` and block scope are not (re-read M2, N-b; the tests hold such literals only in tests of refusal).
- **M6, strings.** Identical strings stay one object (the front end's own `static_assert`s need it), and one that stands for
  strings of different origins has none. The messages of `static_assert` and the strings of attributes are not strings of the
  program and are shared with none of them; without that nearly every C++ file with a library header lost its marks on `""`.
- **M2, strings.** The string argument of a literal operator's call holds value 1, for a string literal operator template too
  (the object of class type that is made from it holds nothing); the number that a numeric literal operator gets holds none.
- **M5, `__generic`** (the front end's older C keyword) leaves no node; a constant that it picks holds no value, but a string or
  a variable is handed on as it stands: C6 refuses the keyword.
- **D** (0044): every construct that gives a constant a backing expression clears the flag "this is the enumerator's
  definition". Left as they are: `[__real__ B]` in a C bound is recorded as `B`. No node stands for parentheses in cerastes's
  configuration (`PARENS_IN_IL` is off), so `(B)` is `B` to every reader.
- **M9** compares the coordinates that the configuration records: all four in cerastes's; in the fork's own suites only two
  (`FULLY_RESOLVED_MACRO_POSITIONS` is off), so inside one macro invocation M5 alone holds there. The parenthesis of `sizeof`,
  `alignof` and `__typeof__` widens the remembered range as a written one does. **Shown to bite** on a build without M5's
  operand-level clears (`tables/m9-bites.md`): `?:`, `__real` and a `?:` inside one macro are cleared by M9 alone; the limit is on
  record with `(L ? L : L)`, `L` one macro (`(ONE == DIFF ? TWO : ONE)` is cleared by its computed condition). The clears on IL
  nodes (E9, E11, E12, E17, E18, E23) are held by no test but the assertion above; Audit M read them.
- **Measured** (T-V's last pass, 17,344 runs over every verified and `error` test and the examples; the 62 wrong programs were a pass of their own):
  every constant in a verified function, in a bound or in a type's argument meets a clause of C1 or C3 (three files with the
  string `"\xe9z"` fail only the script's own comparison of texts); 1,925,618 constants hold
  "a literal", 2,213 "a zero of the front end's own", 469 "an enumerator as named", and no computed value holds any; none holds an
  expression and a field; no node names an enumerator's definition for a longer text; no test names a type with a constant template
  argument. T-I (24,322 runs, the pin's IL against the fork's): 4,050 differ, 14 of them negative tests whose dropped expression is
  back, the others only in which constants are shared; no constant of a test's own file lost its position or its expression.These
  two were run on `5c4f87e028`; at `59dcfb6e98` the IL of every one of the 24,322 runs is the same but for ten negative tests, whose
  `compare` is 1 there and was 2 (0036), and none of them has a computed value with a mark. **The 62 wrong programs are refused at that
  tip by today's encoder** (58 with exit status 2; rows 27, 29, 47 and 48 with 3), also the 33 that verify at the pin: the expression
  that was dropped is back, and today's rules refuse what it holds.

## As built (half B, session b2, 2026-12-28)

Commits: the pin `404ac20508` (EDG `9613577df0`; the walker's listing `1d45ccd40d`), C7 `b4663038b0`, literals and words `710b8cd676` (records 0011 and 0074's side:
`src/driver/two_readings.cpp`), C4, C5, C8 and what came back `98e16868c9`; C7's later contracts to the end of their types, under libstdc++ too: `a9f3546302`. Audits in the order they read: `internal/pending/m5b-keep-written/b2/auditor-report-*.md`.

- **C7** stands in the last gate (`encode.cpp`): `gate_node` and `gate_type` ask `agreed_type` for the operand of every `sizeof`, `alignof`, typeof, `decltype` and deduced type that they reach, a closed list
  (`agreed_operation`, `agreed_conditional`, `agreed_call`, `agreed_constant`, `agreed_initialization`, `agreed_statement_expression`); what is not on it is refused. The front end's `sizeof_info.is_written_type` says that a
  type was written; without it an operand was dropped. A `static_assert`'s condition that cerastes does not read is not asked.
- **A later contract** (question 2039) comes from `a_routine::unattached_contract_attributes`, and of a redeclared typedef from its secondary entry; `judge_later_contract` takes names of the program, literals, operators and written
  types, nothing of the library, no member of an instance, no builtin. A type is looked through to its end (`unjudged_type_in_later_contract`): what a pointer, an array, a function type (result, parameters, a computed exception specification) and a pointer to a member are made of, an array's bound by its expression,
  `decltype` and `__typeof__` by their operand, with the same rule; a kind of type that is not listed is not judged, so refused. (Function types and bounds were passed over until the evening of 2026-12-28: `sizeof(char[sizeof(std::remove_const<..>::type)])` written twice; found by the C++ library session's table of 48 spellings and by re-read Y.)
- **Under libstdc++ the front end resolves six traits by itself** (`std::remove_const`, `remove_cv`, `remove_volatile`, `remove_reference`, `remove_cvref`, `enable_if`; member `type`; not under libc++, whose names stand in `std::__1`): the typedef that it
  makes stands at the program's own line and in the file's scope, and what stood in the arguments is gone. It has a flag, `typeref.is_intrinsic_member`, and with it counts as the library's in every question above (`library_intrinsic_member`). Found by the C++ library session on the tree of the joint check (a contract written
  again through such a trait was judged by nobody), before the check.
- **Empty braces** are judged in the driver (`EmptyBraces`, `check_empty_braces`) over the macro-expanded reading, with the names that the encoder hands over (`VerifyOutput::braced_names`). It classifies tokens. Five reads found
  four ways round it before the beginning of a template's arguments was made certain without any table. **The lasting form is a mark by the fork on the value of an empty list, as `is_written_type` is for `sizeof`** (`m8.md`).
- **C8** counts declarations by scope (`reaches_several`, `using_brings`); 1,471 generated layouts on which g++ 16 and clang++ 21 differ are refused (re-read Z2).
- **Measured:** every Viper file and position map of the verified and `error` tests (37,672) is main's, byte for byte; of 7,110 refusals five change their outcome, on the owner's word; 9,580 C++ runs pass the gates.
- **Not closed here** (unsound, on the page): questions 1617, 2040, 2041, 2042, all the C++ library row's; 2043 (a type argument written out on a template of `<cerastes.h>`; three spellings of a trait in a function pointer's parameter in a contract written twice).

## Consequences

- **Read by the Fable advisor:** the text of `365e4e492e`. What came after it (C3 on template arguments, C6's keyword, D, M6 on strings, C1 (e) on
  containers) was read by Opus only: half B's Audit E (Fable) reads it.
- A constant that the front end does not explain is refused where it is read; a new site in a later upstream that computes a constant refuses too, unless it copies a marked operand: **at every merge of upstream into the fork, Table C's compiler-made list is made again and its difference is read** (`internal/notes/m5b.md`).
- The unsound direction is one: value 1, 2 or 3 on a constant that is not what the value says. M3 to M5 and M9 guard it, a fork test for each form of Table C, Audit M, and C1's own conditions.
- The feature macro ties the two halves: cerastes does not compile against a front end without the field.
