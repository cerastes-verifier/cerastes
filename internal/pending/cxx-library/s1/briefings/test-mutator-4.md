# test-mutator, briefing 4 (a fourth, fresh instance): part P's permanent check and tests, final

Read: S/briefings/common.md (S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1); S/test-mutator-report-3.md (the check scripts/shim_fingerprint.py, its self-test and 28 tests, as your predecessor left them,
uncommitted in W); S/auditor-report-p.md (what they missed: F1, F2, F3, F5, F6, N1, N2); record 0083 item 4 with (c) to (f) and "The property"; questions 2141,
2144 to 2146 in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/internal/questions.md.
**You own:** scripts/shim_fingerprint.py, test_shim_fingerprint.py, run_selftests.py, check.sh (its one line), test_check_parts.py, tests/vlibc/. scripts/test_run_tests.py holds question 2140's
finished class: do not touch it.
**Now** (no need to wait for the final vlibc; it comes from edg-backend-B's third instance as S/frozen/p-v2/, README last):
1. **The check gets the types** (F1, N2): for every one of the 17 functions that the shim declares again, in namespace std and at global scope, the front end's type of `&f` against g++'s and
   clang's, `noexcept` included (an overload pair or a static assertion that names the exact type; in C, _Generic); in every form of the table. It must be **red on S/frozen/p-v1/vlibc**
   and on the pinned vlibc, for the functions that the audit names.
2. **F5:** the script lists the shim directory and refuses a header that it has no entry for. **N2:** each row says in the output which compilers it was compared with; the `_Exit`
   entry is bound to its form and row.
3. **F3 and N1 as forms:** NULL (and each macro that the platform's two headers define) taken away by push_macro and pop_macro before the include; `_STDLIB_H_` defined on Linux.
4. **Tests** under tests/vlibc/, each with its twin, expectations written from the record before the run: F1 (ty10.cpp, ty10s.cpp; ty9.cpp as a verified one: `long (*p)(long) noexcept = &std::labs;`),
   F2 (f2_vlibc_overload.cpp refused at the program's declaration; the kinds of entity that edg-backend-B's report lists), F3 (pop_null.cpp, pop_null_h.cpp), and
   S/edg-backend-B/p2/prove/route2.cpp and freestanding_shim.cpp (F6). Both libraries where the program is meaningful, by ties.
5. The self-test: each fault above as a faulty shim that the script must see; test_check_parts.py's DEFAULT_COMMANDS gets "python3 scripts/shim_fingerprint.py --all" after
   "scripts/check_vlibc_headers.sh" (you have my word: it mirrors check.sh, which the plan extends in this session).
**Then, with S/frozen/p-v2/:** the check over every row, its self-test, all of part P's tests through run_tests.py with the prover, the mutants (S/test-mutator/kill.py and your own:
a vlibc without the noexcept, one with __need_NULL, a driver without question 2145's refusal), run_selftests.py's classes for what you touched.
**Your share:** 6 front-end workers, 3 runs with the prover. Counsel: one call.
Report S/test-mutator-report-5.md, at most 45 lines, and hand the same text back; do not commit.
