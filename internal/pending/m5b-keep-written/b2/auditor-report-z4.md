# Re-read Z4: `EmptyBraces`, what changed from asm6 to asm7 (Opus, 2026-12-28, 22:01Z to 22:08Z)

- W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written
- S = W/build/m5b-keep-written/b2
- D = S/auditor-Z4 (programs, scripts, outputs)

## Verdict

**One blocking finding. The argument does not hold: a label can have a class template's name, and the table does not hold labels.** `sizeof &&pair < 5` is a less-than behind a label. The scan takes it for the start of arguments, and a wrong program verifies on asm7.

- It is older than the session: p3base, asm5 and asm6 verify it too. asm7 does not cause it, but does not close it either.
- Z3's findings are closed on asm7. All its programs in `h` and `f`, and the five in S/orch/auditZ3, are refused (exit 2) at the braces, before the prover.
- A second road, a parameter named only in a declaration, looks open by reading. I did not run it, because my 15 programs were used up. See "Not determined".

## 1. Blocking: a label in front of a less-than

`D/b/label_sizeof.cpp`, whole:

    #include <cerastes.h>
    #include <string>
    #include <tuple>
    #include <type_traits>
    #include <utility>
    int main() CERASTES_ENSURES(r, r == 4)
    {
        goto pair;
    pair:
        return (int)sizeof(std::conditional_t<(sizeof(std::string) == 24), int, std::integral_constant<bool, sizeof &&pair < 5>>{});
    }

| | Result |
|---|---|
| asm7, asm6, asm5, p3base (prover run) | **verified, exit 0**, claim 4 |
| g++-16 -O0, -O2; clang++-21 -O0, -O2 (`-std=c++20 -w`) | 1 1 1 1 |

- **Prover:** `BUILD=asm7 FULL=1 D/hook.sh D/b/label_sizeof.cpp`; outputs in `D/label.<build>.full`.
- **Binaries:** `D/native.sh D/b/label_sizeof.cpp`; output in `D/b.nat`.

**Cause**
- `record_braced_names` (S/asm/src/backend/encode.cpp, about 61210-61221) takes only variables, fields, constants and routines from `ents.entities`. Labels (`iek_label`) are in that list, but are passed over.
- So `pair` has only the class template's bits, and `class_template_alone` (S/asm/src/driver/two_readings.cpp:1118-1124) says yes.
- The `>>` counts two. The less-than uses one and `integral_constant<` the other, so `conditional_t` is never asked about. This is Z3's mechanism with another kind of name.

**Fix direction (by reading, not built or tested)**
- **Adding `iek_label` to the table is not enough on its own.** The front end unlinks the labels of a discarded statement expression from the IL (S/fork-161b/src/il.c, about 28295-28335), so some would be missing.
- **Smallest fix from the text:** in `opening_angle`, refuse an unqualified name directly behind `&&` or `and`. A label's address is always written that way.
- **Wider fix, which I recommend:** accept a `<` only if its name is qualified (`::` in front), or stands directly behind `<`, `,` or a word such as `const` or `typename`. The outermost name also needs what can stand before a value: `(`, `=`, `return`, `{`. Refuse it behind every other operator and behind `sizeof` and `alignof`.
  - This also closes the parameter road below.
  - It refuses some correct programs, such as `A && is_same<..>::value` inside a list, when the name is unqualified.
- **Tests:** this program as a must-fail test, and a self-test row with a name that has `kClassTemplate | kClass` behind `sizeof &&`.

## 2. Not determined: a parameter named only in a declaration

By reading, such a name is not in the table either. The front end keeps it as `a_param_type::name`, and `source_corresp_for_il_entry` returns nothing for that kind (S/fork-161b/src/il.c, about 5800-5820). `sizeof pair` is allowed there without evaluating `pair`.

- My probe `D/b/noexcept_param.cpp` is refused, but for another reason: the call under `noexcept`. The front end itself raised no error on the declaration.
- Z3's `Q_declpar.cpp` used the parameter without `sizeof`, and the front end refused that.

This program would settle it. Put the five includes in front:

    int h(int pair, int k = (int)sizeof(std::conditional_t<(sizeof(std::string) == 24), int, std::integral_constant<bool, sizeof pair < 5>>{})) CERASTES_ENSURES(r, r == k);
    int h(int a, int k) { return k; }
    int main() CERASTES_ENSURES(r, r == 4) { return h(0); }

Treat it as open until it is run or the wider fix is in.

## The argument, part by part

| Part | Result |
|---|---|
| Every `>` outside brackets closes a list | **Holds, by the grammar.** Inside a list the first bare `>` ends it, and a greater-than cannot stand directly before `{`. |
| `>>` counts two | Holds: the second `>` closes the outer list for the same reason. |
| `->`, `>=`, `>>=`, `<=`, `<<`, `<=>`, `->*` | Separate tokens, never counted. |
| `<:`, `<%`, `<::` | Right: the tokenizer follows the standard's rule for `<::`. |
| Name behind `operator` | Refused: `operator <` has no name in front, and a conversion function ends in `()`. |
| Every `<` stands behind a class template's name | **Broken by labels (1), and probably by declared parameters (2).** |
| Function that is only declared | Refused by the scan (`decl_only.cpp`). |
| Function that is defined | Refused by the scan (`ctl_defined.cpp`). |
| Structured binding | Refused by the scan (`binding_sizeof.cpp`); a reference binding is refused by its type. |
| Parameter of a `requires` expression | Refused as an expression (`requires_param.cpp`). The scan was not reached. |
| Template parameter; member of the user's class template | Refused: a verified file may not hold a template of its own. So only library class templates' names matter. |
| Pointer to an instance, `(X<..>*){}` | Refused by the pointer's type (`ptr_std.cpp`, `ptr_inst.cpp`). |
| Function in a block, or `::remove` | The front end stops with an error of its own, as Z3 saw. |
| Namespace, concept | By reading: neither can stand in front of a less-than as a value. |

## The other changes, by reading

- **`kFunction` only for `sfk_none`:** right. The kinds left out are constructors, destructors, conversions, operators, deduction guides, the lambda entry point, C++/CLI members and compiler builtins. None is a function a user can name in front of a less-than under a class template's name. A function template without a prototype keeps the bit, so it fails closed.
- **`plainly_fundamental_or_pointer`:** right. It asks about the names at each pointee, and refuses a library typedef, an enumeration, a member pointer or a chain that is too deep.
- **`](..){}`:** right. The last name in the parentheses is judged, so `[[a]] (T){}` and `delete[] (T*){}` no longer pass unasked. A lambda with an unnamed parameter of a computed type is refused, which is only a cost.
- **`typeof` words in the keyword list:** right. `typeof T{}` no longer counts as a declaration.
- **Head of a class:** uses the same walk, so it has the hole of (1) in principle. I built no program for it.

I found no `inhale`, `assume` or axiom added in the parts I read.

## Reproduced and not reached

**Reproduced:** asm7's checksums; Z3's table on asm7 (`D/z3.hook`); the finding on four builds and with both compilers.

**Not reached**
- The label in evaluated code, for example in Z3's `te_g` form. I expect the same result, because the scan is the same.
- An init-capture named like a class template. By reading, lambdas are refused.
- `run_tests.py`, the self-tests, `gnu++20`, and a program for the pointee change.

**Conduct:** 15 programs, at most four verifier runs at a time through `memrun` with `MEM_ONE=16G`. I wrote only under D and in my scratchpad, and left no process running.

