# Re-read R7, Commit 3's last increment (Opus), 2026-12-26, 23:53Z to 00:07Z

**Verdict: (a) the `case` label change holds. (b) holds for classes; 1 blocking by your rule's letter: library types that are no class. It is older than the pin move, and no form I found is ordinary.**
`R` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/auditor-r7`. All [R] unless marked [I]. "Verified" is a full Silicon run with `frozen/t6` (same bytes as `W/build/cerastes`). Native is g++ 16 and clang 21.

**Blocking**
1. **`src/backend/encode.cpp:18596` (`library_class_in`): an enumeration or member typedef of the library passes, though its size differs between libc++ and libstdc++.**
   - `R/k33.cpp`: `char a[2] = {}; a[sizeof(std::filesystem::perm_options)] = 7; return a[1];`, `r == 7`. Verified by t6. Native writes `a[4]`: 0 from clang -O0/-O2 and g++ -O2, stack-smashing abort from g++ -O0. The old pin and t4 verify the sibling `R/k32.cpp` (`return a[0]`, `r == 0`), where ASan with g++ reports the overflow.
   - `R/t/t1.cpp`: `sizeof(std::messages_base::catalog)`, `r == 8`, native 4; verified by t6, t4 and the old pin. `R/t/t2.cpp`: `sizeof(std::regex_traits<char>::char_class_type)`, `r == 2`, native 4; verified by t6.
   - **Extent:** of 78 library enumerations and typedefs compared (`R/enums.py`), 5 differ: these three, and `chrono::days::rep` and `years::rep`. `days::rep` is refused by record 0024 item 6; I did not run `years::rep`.
   - **Refusing `sizeof` alone does not close it.** `R/t/u4.cpp`: `std::messages_base::catalog c = 3000000000; return c == 3000000000 ? 0 : 1;`, `r == 0`. Verified by t6 and the old pin; native 1.
   - **Your decision:** fix now, or state it in record 0020 item 6, whose "A type that is no class ... stays" gives no hint of it. Possible fix [I]: also refuse enumerations of `std` except `std::byte`, and typedefs that are members of a `std` class. That would also refuse `std::string::size_type`.

**Should fix**
2. **Record 0020 item 6** does not say that a program's class *holding* a library member or base is refused; the code does it.
3. **`reject_library_class_sizeof_wrong.cpp`** has no case for `alignof`, an array, or a member or base. All are refused today; nothing pins them.

**Notes**
4. `library_class_in` returns "none" past depth 32, so it fails open. I could not reach it: a 33-dimension array is refused by an older rule. Refusing there would be safer.
5. A program's class with a library member or base is already refused at its declaration, so that recursion is a second line of defence.

**What held**
- **(a) Labels:** 36 programs with a computed zero are refused by the new check: converted to 8 types, six enumeration forms, nested switch (inner and outer label), macro label, `default` first, and zeros in a `case` body. `case a ... b`, templates, and named constants or enumerators set from the call are refused by older rules. `R/p/az17.cpp` verifies at the old pin.
- **(a) Over-refusal:** 50 functions with ordinary labels and bodies verify in one run (`R/jo.cpp`): `0` over 7 types, `'\0'`, `false`, `int{}`, `C{}`, `constexpr int Z{}`, an omitted array element, `S{}` and `= {}` in a body. The flag is scoped to the label; I found no path that leaves it on.
- **(b) Classes:** 60 forms tried, none accepted with a library-dependent size: alias, `decltype`, reference, array, nested class, `chrono`, member, base, bound, enumerator, constant, `case`, contract clauses, own header. A few are refused by older rules only.
- **(b) Over-refusal:** `tm`, `div_t`, `size_t`, `byte`, `nullptr_t`, `max_align_t`, `mbstate_t`, pointers to library classes and an own `n::std::string` are accepted; 24 such sizes equal both compilers' (one run). One file including about 90 standard headers verifies.
- **No inhale, assume or axiom** in the diff.

**Not run:** suites, self-tests, lint, macOS, C `case` labels (written, not run), system-header macros (`-isystem` is not an option of `verify`). Question 1616's gap was not attacked. One native probe aborted on purpose. My binaries are deleted and nothing of mine is running.
