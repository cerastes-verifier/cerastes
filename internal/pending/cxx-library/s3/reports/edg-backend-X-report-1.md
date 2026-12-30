# edg-backend X: record 0084 C9 built (questions 2043, 2160)
**Outcome.** b1, b2, b3, b6 (verified 1 in `main`, compilers 4), w1, w2, w6, later3 are refused under both libraries (w1/w2 libstdc++ by C8 as before; libc++ by C9). No verified/expect line flips. Diff S/x.diff (6 files), binaries S/frozen/x1, tree S/x-wt (647a0f9f3f).
**Built.** `record_written_names` (encode.cpp) gathers `written_name` bits (verify_config.h); `WrittenLists` / `written_list_findings` / `TwoReadings::check_written_lists` (two_readings.cpp); called in verify_main.cpp where the reading is still there, reported behind pragmas, includes, user dirs and late errors, before the build's reading; (v) `declared_type` + depth-64 finding in the later-contract walk.
**Departures, with "yes" from main:** library typedefs at class scope accepted; a library constant does not disqualify a name followed by `<`; a `seq` member template is judged by (ii), free header function templates refused; report behind late errors.
**Choices to check (not asked):**
- A name followed by `<` that is also a library constant is refused when a literal follows (`std::less < 0`): closes the scan's `is_same_v<..<std::strong_ordering::less < 0,..>, int> > 0` reading.
- `.name<` is judged only where an instance of a header member template of that name has `expl_template_arg_list_used`. Then, in that program, `p.first < n && m > 0` is refused.
- Alias-template steps of a typedef are accepted (list judged where written). Array bound: literal only. Deduction guides are no templates here (their position-less names made `span`, `pair`, `array` findable).
- Measured: the front end does set the flag on the instance (w6, seq `first<long>`); function templates keep computed arguments themselves.
**Price (measured).** With `using namespace std;` in a verified file, `count < n && n > 0` over an own `count` (and `max`, `size`, `data`, `list`, `old`, `first`, ... 57 of 75 common names, libstdc++) is refused. Without a using-directive all 75 are accepted, and `Limits::max < n`.
**Ran.** -Werror build; --selftest 2381 passed (2284 base + rows for each clause, both ways, main's `std::strong_ordering::less` rows); format.sh --check ok (189 files).
- S/edg-backend-X/gen_atk.py + run_atk.sh: 42 computed-argument programs, both libraries, values from g++-16/clang++-21: none verified; with the scan forced (scratch build, mkscan.sh) 41 are refused by C9 (the 42nd does not compile).
- S/edg-backend-X/ok/ok1.cpp (54 everyday lists, 16 comparisons), ok3.cpp (75 names): no finding, both libraries.
- scan (scanlib.py, hook) over all C++ tests, both libraries, 13880 runs each: 4 differences each, all fixed and re-run (seq_class_shapes and its 2 twins; noreturn_gnu_type_audit2_t6's message).
- C++ Viper against S/frozen/base: byte-identical for all 10060 runs that write one (default library), 0 differences.
- Counsel's needs: typedef `__remove_cv(..)` refused by its own rule (no tokens-rule needed); `same_as<decltype..>` refused (enk_concept_id); `L` in first/later/evaluated refused (C8 zero); name-type-and-constant refused.
**Not done / open.** Tests are not written; doc/modules/ROOT/pages/annotations.adoc about line 281 still states the 2043 gap. No full check. No C9 row for C++ programs' own templates (refused today, M5 must extend (i)).
**Test sketches (test-mutator).**
1. b1.cpp as `rejected cerastes-unsupported_expression`; twin with `std::remove_const_t<int>` only: verified.
2. w6.cpp (explicit `old<..>`), rejected; twin `old(n)`-form verified. later3.cpp, rejected "contract written again".
3. `constexpr int N = ..; struct N` name in `std::remove_const_t<std::conditional_t<N,int,char>>`: rejected; twin with `true`.
4. `using namespace std;` + unqualified `remove_const_t<conditional_t<noexcept(..),int,char>>`: rejected.
5. `typedef char Lc[sizeof(int) == 4 ? 4 : 1]; std::pair<Lc,int>` rejected; `char Lp[4]` not by C9. libc++: `std::vector<std::size_t>` not by C9.
6. verified: own `array < end`, `pair.first < n && n > 0`, `seq_class_shapes` kept.
