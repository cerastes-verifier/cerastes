# Audit W3 (Opus), scoped re-read: `noexcept(E)` specifiers (0011 (7)), the name `cerastes` in C, names in a -D body (0083 item 10)
Snapshot 768ff60ee4, frozen/w3 (checksums OK). Diff: dd1c0e93b8..HEAD, src and include. Scratch: S/audit-w3-scratch (`p` programs; acc.sh = all gates without the prover, ver.sh = whole run, nat.sh = g++-16, g++ 15, clang++-21).

**Verdict: APPROVED. No blocking finding.** Audit W2b's finding 1 is closed. No program found that the two item 10 changes newly open, but for one the record already states (note 3).

## Should fix (does not hold the commit)
1. **clang's `noreturn` in a function's type still reaches an overload, without `noexcept`** (unsound, older: the base verifies both).
   `p/e2.cpp`: `typedef decltype(std::disjunction<std::is_same<decltype(&ex), decltype(&ey)>, std::alignment_of<char>>::value + 0) T;`, `ex` being the program's own `__attribute__((noreturn)) void ex(int);`, then `pk(T)` overloaded on int / unsigned long.
   base and w3: verified. g++-16 and g++ 15: as claimed. clang++-21: reads outside `char a[1]` (UBSan, ASan). `e1.cpp` is the same against `void (*)(int)`.
   Not (7)'s subject. Half B's C7 closes it: m5b-keep-written's frozen/asm4-try3 refuses e1 and e2. Owed: 0011 (2)'s words "which only a comparison of types shows" should say that such a program verifies until C7 lands; e2 should be a must-fail test of C7.

## Notes
2. In the snapshot the must-verify test of (7), tests/scalar/noexcept_literal_operand.cpp, and its twin are refused (`unsequenced_calls`). Commit W's repaired versions: with frozen/w3 they give `verified` and the postcondition error at L41, as expected. W's src equals the snapshot's (checked 14:43).
3. `p/z3.cpp` with -DARM=CERASTES_H: an include under `#ifdef __CERASTES__` now excuses the name, so w3 verifies what w2 refused, and the binaries read outside the array. This is 0083 item 10's stated choice for `__CERASTES__`; the direct read (`z2.cpp`) passed in w2 already.
4. `noexcept(2)` and `noexcept(1'0)` are accepted; all three compilers reject them (narrowing). With -Wno-narrowing they agree with the front end (`l2.cpp`, verified). Harmless.
5. A cast or a local pointer with a computed specifier inside a function (`c2`, `h1`, `h3`) is refused by an older rule whose text speaks of an array bound: misleading, fail closed.
6. The snapshot's text of (7) has two clauses with no counterpart in the code (a specifier without a place; one kept without its operand). W's text is already corrected.

## By the points
1. **Specifier: held.** Refused by (7): ub1, ub2, nr3, nr4, z3b; after `)` with comments and new-lines; before a trailing return type; function typedef, pointer typedef, alias, parameter, struct member, several declarators, namespace, `extern "C"`; `std::add_pointer_t<int(const char*) noexcept(..)>`; spliced, pasted, through macros, macro parentheses, `true` or `noexcept` as a macro, a -D body; a user header, one behind a symbolic link, one read twice. Refused earlier: `_Pragma` between, #line, a linemarker, system_header in a header, lambdas, member functions, a specifier in a contract. An attribute, or `-> int*`, before the word is a syntax error for the front end.
   By reading: none of the tokens in `precedes_an_operand` can stand before a specifier in the grammar; a specifier follows `)`, a qualifier, `]`, `>` or a name.
   *Literals:* nullptr, 'a', -1 refused; 0, 1, 0x0, 00, 0b1, 1uz, 1L, 0'0, (1), ((0)) accepted, and `l1.cpp` proves three of them with the compilers' types.
   *The operator by another way* (about 50 programs: bool_constant, conditional_t, integral_constant, integer_sequence, tuple, extent, array bounds, alignas, bit-field, enum base, concept, requires, default member initializer, default argument, decltype operands): each refused by an older rule. `t14` is accepted; its type does not depend on the value.
   *Paths:* one call site, in verify_command, before the pipeline and behind the other gates; C23 is skipped; a `.c` file with --std=c++20 is asked. --keep-vpr writes nothing for a refused program.
2. **`cerastes` in C: held.** `n6.c` verifies. `#define cerastes`, push_macro with a define, and -Dcerastes stay refused by 0008's rule.
3. **-D bodies: held.** A read of the macro above the include is refused at its place: in `#if`, `#ifdef`, a call, a declaration in a namespace, and a program macro defined above and used below the include. Skipped include: refused. A name that -D itself defines is refused (six tried) except -DVLIBC_STDLIB_H, which w2 accepts too (the header is then empty for both readers). (f) not re-tested.
4. **False refusals:** none new without a stated reason. 76 standard headers in one file, and eight common ones over libc++ and libstdc++ 15: accepted. New and stated: `noexcept(kNoexcept)`, `noexcept(!(0))`. The operator after `&&`, `)`, a cast: w2 refused it already. Move constructors and `swap(S&, S&)` are refused by older rules.

Reproduced: --selftest 1750 passed; the 12 noexcept_operand_* tests give their expected line; both header_name_command_line tests of W, in c23 and c++20. No inhale, assume or axiom in the source diff.
**Not determined:** the implementer's 25,936 runs without a flip, run_tests.py, run_selftests.py, macOS; (f); noexcept types over libc++ beyond ub1.
