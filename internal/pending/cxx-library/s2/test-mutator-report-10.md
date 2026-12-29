# test-mutator 5, report 10: the nine tests that M5b's C7/C8 refused first
Outcome: all nine reach their rule again; every `expect:` line unchanged (category, line, number).
Checked: frozen/x6 (row alone) and frozen/t5 (copy of join-wt's driver, built 17:39 local), run_tests.py with the prover on the nine: 13 passed, 0 failed on each (libstdc++).
libc++: silicon_timeout probe for the rejected ones; noreturn pair with the prover (verified / postcondition @ L28). declared_later and own_namespace are tied to libstdc++.
--check-headers: ok (15908). g++-16, g++, clang++-21: the four header-name programs with a main still return 2.
Eight files are in commit 4090494a52. config_read_cpp_wide_overload_pick.cpp has 3 uncommitted comment lines (layout/wording only).

## Forms
- noreturn_gnu_type_standard_address(+_wrong): `typedef decltype(std::disjunction<...>)` -> `static_assert(std::is_same_v<decltype(&die), void (*)(int)>);`, `T t` -> `int t`. The GNU spelling in the same program is refused by rule (8) at L22 (probe), so the test reaches it.
  Weaker than before: the overload pick no longer depends on the type (a function's address as a value is refused, M8; a `conditional_t<bool,..>` type is refused, 0024 item 6). The `static_assert` carries the type claim.
- config_read_cpp_wide_overloads: five `decltype(std::f(..))` globals -> five `using std::f;`.
- config_read_cpp_wide_overload_pick: local `decltype(std::wcschr(..)) q` -> default argument of `g`, `int g(int x = pick(std::wcschr(text(), L'a')))`, `f` calls `g(1)`.
  Weaker than before: the file itself has no runtime difference (an evaluated call of wcschr is refused, no contract). With a caller `g()` added, g++-16 reports index 1 out of bounds and clang++-21 exits 0 (measured); the comment says exactly that.
- header_name_decltype: `decltype(vlibc_abs(1)) x` -> `using F = decltype(&vlibc_abs);`.
- header_name_build_declared_later: `decltype(labs(1L)) q = 0;` -> `auto q = labs(1L);`, `M::labs` given a body and contract on its old line.
- header_name_build_macro_argument, _closed, own_namespace: `string("a")` -> `[[maybe_unused]] const char* s = "a"; ...string(s)`.
No counsel calls.
