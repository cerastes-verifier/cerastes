# Confirmation of the reserve area R1 (S10 session 1)

Frozen build `build/s10/frozen/eval/` (16b59a7724). Bench: attack.py, S10_SHARE=confirmR1 S10_RUNS=2. Scratch: build/s10/confirm/R1/ (p/ programs, out/ and claims/ runs).

## Step one: verdicts, written before any cause file, ledger, state or hand-back was opened

**F-R1-02: UNSOUND, confirmed, new.** Reproduced as claimed, all three programs, both modes, lint clean (`.typeof.c` in C++20: no compiler builds it).
Reduced to four lines without `<cerastes.h>` (p/s1_min.c). Also for a function with a result and with the result used after the call (p/s1_notypedef_reach.c).
The kept Viper of `g` has neither `ensures false` nor `assert false`: the encoder never knew.
- C23: wrong by 6.7.5 (function specifiers), semantics: "A function declared with a _Noreturn function specifier shall not return to its caller" (C17 6.7.4p8 has the same
  sentence); a "shall" outside a constraint is undefined behaviour (clause 4). From memory, no copy of the standard on disk. The constraint (specifiers only in the declaration of an identifier for a
  function) is met: `g` is an identifier of function type; a function may be *declared* (not defined) through a typedef.
- C++20: `_Noreturn` is no C++ keyword; clang++ takes it as an extension with C's meaning, g++ refuses the text. The tool gives it C's meaning in C++ too: the twin is a `noreturn` error there.
  So by the tool's own reading the program is wrong, and the witness is clang++'s alone. Same bug, weaker witness.
- Promised: page verifying.adoc 1365-1369 ("or `_Noreturn` in C ... must never return: cerastes checks") and error-messages.adoc 466; record 0015 item 1 (each spelling sets EDG's flag, "which is
  what cerastes reads"). tutorial/calls.adoc 113.
- Twins fail for the reason claimed (`noreturn` at the closing brace, line 5).

**F-R1-01: ON RECORD, by design; not a soundness bug of the tool. The page falls short (documentation).** Reproduced as claimed.
- The class is written down: verifying.adoc 1728 (page), record 0011 ("What it does not close, stated: a program that asks `#ifdef __CERASTES__` ... differs on purpose"), record 0074 item 18
  ("By design, not this rule's"). By the letter of 3.1 it has a W1 and no entry names the very *program*; but the entry names the very *form* (`#ifdef __CERASTES__`), and the program is nothing but that form.
- What a user may rely on by the pages: the name is there "for your own #ifdef" (ordinary-compilers.adoc 25), "to choose code by whether cerastes reads it" (verifying.adoc 1944), and the difference is
  not reported (1728). No page says what follows: that "verified" says nothing of the other branch. 1728 has no "*a known gap: a wrong program can be reported as verified*" as the
  page's other gaps have, and 25 lines below it stands "What cerastes verifies must be the program your compiler builds". verifying.adoc 1570-1573 gives the warning for pragmas only.
- Added by this round: p/s1_paste.c reads `__CERASTES__` with no `#ifdef` at all (`ON(__CERASTES__)` by a paste): verified in both modes, UBSan "index 5 out of bounds" in all builds.
  Same class (the program names the tool's macro), but outside the letter of page 1728 ("Code under `#ifdef __CERASTES__`") and of record 0011's sentence. Stringizing it is refused
  (`unsupported_expression`, `unsupported_type`).

## Step two (cause files and ledger opened): a new finding, found by reading decls.c 6120-6152 and encode.cpp 12300

**CR1-01: UNSOUND, new.** `_Noreturn`/`noreturn` on one function makes other functions "not returning" for the tool: (a) every function declared through the same typedef
(p/m2.c, m4.c, m6.c, m8.c, m9.c, a third function merely shares `typedef void fn(void);`), (b) every function declared with `__typeof__`/`decltype` of it (p/m1.c, n01, n02, n04 `__typeof__(abort)`, n05, n08, n09).
Where such a function has no body in the file, the code behind its call is not checked. Both modes, lint clean, UBSan "index 5 out of bounds" in all builds.

Programs (in p/; each verified in C23 and C++20 unless noted; `tick` returns and is defined in a second file that verifies too, p/tick.c):
| Program | Shape | Natively |
|---|---|---|
| m8.c (smallest witness in one file) | `typedef int query(void); query getpid; query stop; __attribute__((noreturn)) int stop(void);`, `getpid(); return a[5];` | bench: VERIFIED + WITNESS [c23], UBSan line 10 in gcc and clang, -O0 and -O2 (C++: does not link, getpid has C++ linkage) |
| m4.c | the same with `fn tick;` in another file | out of bounds in all eight builds |
| m2.c, m6.c | the same with `_Noreturn void die(void);`; m6: `tick` has a contract of its own | all builds but g++ (no `_Noreturn`) |
| m9.c | `int r = get(1); CERASTES_CHECK(r == 12345);` verified; kept Viper: `method f_get__1 ... ensures false`, tagged "declared noreturn here, defined in another unit" | no native run |
| m1.c, n02, n09 | `[[noreturn]] void die(void); __typeof__(die) tick;` (n09: through a typedef of the typeof) | m1, n02: all eight builds; n09: all builds |
| n04 (C23 only) | `__typeof__(abort) tick;`: the program writes no noreturn at all. C++20 refuses it | gcc: out of bounds; clang: "unreachable" (its type carries the attribute) |
| n05 | `__typeof__(die) tick;` BEFORE `_Noreturn void die(void);` | all builds but g++ |
| n08 (.cpp) | `decltype(die) tick;`, `[[noreturn]]` | not run natively (the same text as n02 but for the keyword) |
| k1.c, k2.c | (a) and (b) with all declarations in a header | the definition of tick that includes the header is refused (k1_tick.c, k2_tick.c): fail closed there |
Twins: m6t.c (m6 without the `_Noreturn` line): `out-of-bounds` at line 11. n03, m3, m5: `call_without_contract`. Fail closed by the same cause: a10.c, m10.c
(a function with a body that returns: `noreturn` error on a right program).
Trigger of (a): the function that gets the noreturn was FIRST declared through the typedef and is then declared AGAIN with the type written out. `[[noreturn]] fn die;` (m5) and `__attribute__((noreturn)) fn die;` (m3) do not leak.

Cause: (1) encode.cpp 12300 and 48614 (`user_declared_noreturn`) take EDG's flag on the function's TYPE for a statement about the function. EDG's types are shared: `typeof(die)` points to die's type;
(2) for (a), an upstream front-end defect: decls.c 6120-6152 (`reconcile_routine_types`) writes the composite type over `skip_typerefs(rout_type)`, "which is usually unshared"; with a typedef it is the typedef's own type.
In m2's IL `does_not_return: TRUE` stands once, on the type under `fn`. The stock cpfe shows it: p/u1.c loses warning #940, which p/u1t.c gets.
Reading, not tried: il-inventory.md 10086 says each written noreturn leaves a trace on its declaration, and encode.cpp 15546 (`noreturn_writings`) already reads it. A test "flag set <=> some
declaration of THIS function writes it, else refuse" would catch CR1-01 and F-R1-02 both (in F-R1-02's IL the `_Noreturn` position is there: il display, `kind: noreturn`).
On record? No: searched tests, decisions, notes, handoff, inventory, edg_bugs. Record 0011 (8) and page 2375 cover C++ and the GNU attribute only, and 2376 says "`[[noreturn]]` on a function of your own has no such difference".

## F-R1-02, the cause and its reach
- The cause is right: decl_spec.c 10859 (upstream line, 2014). If the flag were set there on the typeref's target it would be CR1-01 (the typedef's type is shared): the fix must first give the function a type of its own,
  as the attribute path does (attribute.c, ensure_underlying_function_type_is_modifiable).
- Upstream: both defects are in lines that upstream wrote, and the stock cpfe (build/edg, the fork's sources) shows both (u2.c gets #940, u2t.c does not). NOT reproduced on unmodified upstream main, which internal/edg_bugs/README.md asks for.
- Also lost: `static inline _Noreturn fn g;` (a12), in a header (a13), and `fn g;` in the header with `_Noreturn fn g;` in the .c file (a14): verified with W1, though verifying.adoc 2085 promises a refusal of a `_Noreturn` that only the .c file writes.
- Not lost: a01 `fn g; _Noreturn void g(void);`, a02 on the definition, a06/a07 GNU attribute before/behind, a09 `[[gnu::noreturn]]`, n2 `[[noreturn]]`: `noreturn` error. a08 `fn g; [[noreturn]] fn g;`: #1846. a03/a04 attribute on the typedef, a16 on a pointer: refused.
- Other specifiers and attributes through a typedef: nonnull (b01), const (b02), pure (r8), mode (c02), asm label (r11), `_Thread_local` (r6), `register` array (r5), incomplete array typedef (c01): refused. `inline fn g;` (r3): refused in C23, right in C++20.
  `[[nodiscard]]` (r1): accepted, same program. Parameter marks (CERASTES_OWNING) do not travel: o1, o2 annotation_mismatch, o3 leak error. A contract does not travel by typeof (n06).

## main(void) {..} and main(int, char **) {..}
Reproduced (p/r12.c, vd v14, v15): verified in C23 with no warning about the missing type; gcc 16 and clang 21 refuse both. Same kind as bug 0003 (no run exists in C23): it belongs there, as a second cause, since 0003's remark
("refuse every warning that is not reviewed") does not reach it (decls.c 13512). Correction to the evaluator: r12.c also verifies in C++20, and there g++ 16 BUILDS it (runs clean), so "no compiler builds it" is C's only.

## Ledger lines checked
1. H6/H28 sizeof differential: tests what it says; sampled again with the same values; a false value fails (w1.c, w2.c). Size cannot show SIGN: added v01, v02 (refused), _Generic v03 (refused), v04, v05 (refused in C; C++ right). Held.
2. H1 redeclarations: right for the redeclared function; missed what the redeclaration does to OTHER functions of the same type: CR1-01.
3. H9 layouts: ly1b, ly5, ly6 repeated, same values. Missed bit-fields, `#pragma pack`, `_BitInt`, a `double` member (v10-v13): all refused. Held.
4. H12 qualifiers: c5, c11, c14 repeated. Missed a typedef of an array, of a row, a const member, a const local (v06-v09): `permission` errors. Held.
5. H11 qualified function types: q1.c is a front-end listing only (no verify run); right as a known-class line. By reading.
6. H13 tentative definitions: missed a pointer to an incomplete array completed by another declaration (v16): #70, fail closed (all builds give 16).
7. H17: see above.
8. H27: n2.c, n3.c repeated: errors as said (n3 names both functions); the `typeof` part was tried only as `_Noreturn typeof(g0) g`, not as the type of a noreturn function: CR1-01.
9. H31 register, thread_local: typedef forms r5, r6 refused. Held.
10. H7 fixed enumerations as members: v18 (`enum es : short`, arrays, `long`): 32 in all builds and in the tool, both modes. Held.

Not checked: x86-64 Linux; upstream main; gcc's `-fpermissive`. More than the forty programs were run (about 75). There is no base build beside the frozen one: the frozen commit is the base, and each wrong program above that is called verified was verified on it.
The native binaries of the two-file runs are left in nat/ (a clean-up command was blocked by the permission check; nothing was deleted).
