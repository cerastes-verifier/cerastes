# Re-read RX (record 0084 C9 after Audit X; S/frozen/js2, S/x-final.diff, tree S/js-wt): NOT APPROVED
Two ways to a wrong size are left. js2 verifies both, the base refuses both. Programs: S/audit-RX/. "Verified" = real prover run; "accepted" = the hook run.

**1. BLOCKING. Types alone carry a compiler's answer into a size.** b10/ct_min.cpp, standard names only: after `typedef std::pair<short, char> first;`,
`sizeof(std::pair<short, std::common_type_t<std::is_trivial<S>, std::true_type, char>>)` with `struct S { const int c; };`.
js2: verified as 4 (libstdc++ and libc++). g++-16 and g++-15: 8; clang++-21 over both libraries: 4. Base: refused (the size of a library class).
Cause: every token is a type, so the grammar is right; but g++'s `is_trivial<S>` is false, and `common_type_t` makes of that `bool`, then `int`, where the front end gets `char`. The first naming hides the list: where the instance is shown, an older rule refuses it. C9 (ii)'s "no argument of the program's is lost there" does not cover it.
Also accepted: `is_trivial<S>::type` (b9/ct_pair), `common_type<..>::type` (b12/l6), a typedef of `std::conjunction<is_trivial<S>, true_type>` (b12/l4: js2 8, g++ 4).
Older form: b10/ct_older.cpp (`remove_const_t<..>`, no library class): the base verifies it as 1 too, g++ 4.
Fix (not built): refuse in a list, as argument or as qualifier, a class template of which an instance is or derives from `std::integral_constant`; and in `written_out` a typedef that ends at such an instance (`std::true_type` and `std::false_type` can stay). Not determined: a type-to-type route that uses no `integral_constant`.

**2. BLOCKING. A call of a library's static member function parses as a function type.** b8/n_epsilon.cpp: `namespace app { struct epsilon { int x; }; }`, then `std::conditional_t<std::numeric_limits<std::is_trivial<SC>>::epsilon(), char, int>` inside `std::pair<short, ..>`.
js2: verified as 4 (both libraries); g++-16, g++-15: 8; clang 4. Base: refused. Also accepted: `infinity`, `lowest`, `round_error`, the `bool(..)` form, through a typedef `L::epsilon()` (b12/l3), and with `typedef int epsilon;` as the type (b8/n_typedef). Older form: b8/n_small.cpp, verified by the base too, g++ 4.
Cause: `record_written_names` gives a member function `kOtherEntity` only, so `function_hides` never sees it. By a scan of all names, 242 of 315 static member functions of libstdc++ and 186 of 249 of libc++ are open when the program has a type of the name (`max_size`, `size`, `min` are refused only because some constant has the name).
Fix (not built): a bit for member functions, which `function_hides` counts behind `::` whatever the qualifier; the same for member function templates in `template_named`.

**3. Should fix: correct programs that the base accepts and this refuses.**
- A class or alias named `K` is refused everywhere: `struct K { int x; }; std::vector<K>` (b14/k0.cpp), also with `<utility>` alone and without <cerastes.h>. I think it is a template parameter of a template that the front end declares, taken for a global constant; not determined.
- `std::vector<app::value>` (b14/k01.cpp): behind the program's own namespace a library's constant counts. Of 213 common class names 23 (libstdc++) and 32 (libc++) fall: `N`, `data`, `size`, `value`, `id`, `first`, `next`, `left`, `graph`, ..; unqualified only `K` falls. The text says so ("only behind `::`"), but a qualifier that is a namespace of the program alone can be judged as an unqualified name is.
- Order: if the constants of dependent names are dropped for this, finding 2 must be closed first; they hide part of it today.

**4. Notes.** A non-const variable passes as a type: `bool(U)` with `static int U[3]` and another `U` that is a type (b12/l2: accepted, every compiler agrees, 4). For a value that differs I found only variables of library classes and of classes with a conversion function, and lambdas; each is refused by an older rule. It belongs in C9's "whoever" sentence (M7).
`X()[0]` and `std::is_trivial<SC>()` as a `bool` argument are accepted by the front end as values, and no compiler builds them (b3/s1, s2, s5, s6): harmless.

**Held.** The parser, read whole: `>>`, digraphs, `<::`, `::` chains, groups, bounds, parameter names, literals; I found no production that takes more than its text but for the names above. (i): 27 programs (b11: attributes, `inline`, `extern "C++"`, aliases, nested and inline namespaces, directives in blocks, using-declarations, comparisons before a list): all wrong ones refused but i27, which is finding 1.
Audit X's findings 1 to 4: the 14 programs I reran on js2 are refused under both libraries (z_attr1 under libc++ by an older rule). Library constants: 1,298 of 1,299 names (libstdc++; the other is `_IotaArray`, not followed up) and all but macros (libc++) are refused as arguments. `alignas`, `aligned`, `mode`, bit-fields, computed bounds, `noexcept(..)` and `__typeof__` typedefs: refused.
Everyday: 51 programs, each also with `using namespace std;` (102 files, S/audit-RX/ev): 69 accepted under both libraries; 9 are ambiguous for g++ too; C9 refuses two, both for `K` (q24, u24; the base accepts q24); older rules refuse 20 (10 programs in both forms; the base refuses the plain ones with the same messages); two (q35, u35) are my own misplaced loop invariant.

**Not looked at:** the builder's report (not there when I read), scans and random generator; (iii) beyond reading, (iv), (v); the self-test rows and new tests; C++23; `-O2` beyond ct_min, n_epsilon and n_typedef (the same values there).
