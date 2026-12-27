# Cold read of the cxx-library session plan

Nothing was run except the allowed compiler queries. Two findings block the plan as written, both from rule 4 (the shim after the library's directories). `S` is `/tmp/claude-1000/s/094487129815/scratchpad`.

## Blocking

**B1. Rule 4 changes an `expect:` line that §1 does not list, under both libraries.**
- **Test:** `tests/vlibc/negative/reject_guard_defined_before_stdlib.c` (`// mode: c23, c++20`, expects `rejected cerastes-call_without_contract @ L16`, pins 0046 item 4, audit S1).
- **libstdc++, shim after:** 83 front-end errors, the first `"<CXXLIB>/bits/std_abs.h", line 58: error #282: the global scope has no "abs"` (`S/s3/c3/results.tsv` row 1395; `S/s3/f3/results-c3-s16_after.tsv`).
- **libc++, shim after:** 4 errors at `<CXXLIB>/stdlib.h` lines 126 and 128, `identifier "ldiv_t" is undefined` (`S/s3/f3/results-c3-v1_after.tsv`).
- **Shim first:** the same test is `same` (`S/s3/d16/results.tsv` row 1395).
- **Cause:** the test defines `VLIBC_STDLIB_H`, and the shim now sits between the library's `#include_next` and glibc, so glibc's header is never read.
- **What is wrong in the plan:**
  - Fact 5 and §1's "No change, measured: … every C test read as C++" rest on the 3,406 identical rows of `d16`, the shim-first run. Under the adopted order `c3` has 1,960 C rows and `f3` 1,675, each with this one differing.
  - Commit 2's net ("byte-identical regeneration under libc++ … the same rejection texts") is already measured false. Its fallback (move the shim for libstdc++ only) still leaves the libstdc++ failure.
- **Smallest repair:**
  - Add the test to §1 as a new 2106 item. Its c++20 outcome cannot be written as `expect:` lines, because the errors sit in the library's header.
  - Correct fact 5 and the "No change" sentence.
  - State in rule 4 what a predefined shim guard gives.

**B2. Rule 4's sentence "whichever header the program names" is false for `<vlibc/stdlib.h>`, and a wrong program may verify.** Traced, not run.
- **Route:** EDG starts `#include_next` "at the search path entry after the one in which the current file was found" (`/home/matt/Documents/cerastes/cerastes/third_party/edg/src/lexical.c` 8018 to 8023). `<vlibc/stdlib.h>` is found in vlibc's `include/` entry, which now lies after the library's directories. Its `#include_next <stdlib.h>` therefore reaches glibc directly and never reads the library's `stdlib.h` wrapper.
- **What the compilers read:** with `-I <vlibc>/include` they do read the wrapper, which brings `abs(long)` (`/usr/include/c++/16/bits/std_abs.h` 61, through `stdlib.h`'s `using std::abs`; libc++'s `__math/abs.h`).
- **Why it matters now:** `m5b`'s tip is Commit 4 (`53dd9983f8`), whose vlibc pin `3d992b4` gives `int abs(int)` a contract. §8.1 merges it. The spikes ran on the earlier pin, where `abs` had no contract.
- **Candidate program:** only `<vlibc/stdlib.h>` and `<cerastes.h>`, overloads `pick(int)` returning 1 and `pick(long)` returning 2, and `long v` with `0 <= v <= 9`; `return pick(abs(v));` with `ensures r == 1`. Cerastes would pick `::abs(int)` and return 1; g++ and clang++ call `abs(long)` and return 2.
- **Today's order does not have this:** `<vlibc/…>` continues into the library's wrapper.
- **Exposure:** 12 C++-mode tests include `<vlibc/stdlib.h>` on the Commit 3 tree, and `tests/vlibc/abs_call.c` joins them at Commit 4.
- **Smallest repair:** correct the sentence, add this probe to Step 0 with a stop if it verifies, and say that 2107 ("no vlibc change") is open until then. No order of directories repairs it: with vlibc's `include/` first, the shared guard makes the shim empty when the library's `#include_next` reaches it.

## Should fix

1. **A harness self-test flips under libstdc++ and is not listed.**
   - `test_vlibcs_contracts_hold_when_the_platforms_header_is_skipped_in_cpp` (`scripts/test_run_tests.py` 19845 to 19861) defines glibc's `_STDLIB_H`, includes `<stdlib.h>` in c++20 and requires `(0, "")` and `: verified (`.
   - By reading, under libstdc++ `<cstdlib>`'s `using ::div_t` and kin then fail, in either order.
   - The plan names only "the guard `_LIBCPP_STDLIB_H`"; adding `_GLIBCXX_STDLIB_H` makes the wrapper empty, and the shim is never reached.
   - Repair: tie it to libc++ and add a libstdc++ counterpart that expects exit status 2.

2. **The audit-S5 check loses half its purpose, and the record citation is wrong.**
   - EDG marks a file "included by a system header" as a system file (`lexical.c` 8219 to 8224).
   - In probe mode the shim reached as `<stdlib.h>` in C++ now always comes through the library's wrapper, so `scripts/check_vlibc_headers.sh` reads it with the relaxations it exists to exclude. Only the `<vlibc/name.h>` form stays non-system.
   - The include order is record 0046 item 2, not item 1 (item 1 is the pin); item 3's words "ahead of the platform's" also need the amendment.

3. **`stdlib_values.py` as described is red on its first run.**
   - Over libstdc++ 16 the front end fails rows R184, R185 and R188 (`S/s2/asserts.s16.log`: "the final comparison was 1 == 2"). g++ and clang fail the same three (`S/s2/nat.gxx.s16.log`).
   - The printed values are run-time values (`__builtin_memcmp`); the assertions are constant-evaluated. So "agrees on all 598" holds only as "the same assertions fail".
   - Over libc++ the front end passes those rows and clang fails them, so the libc++ row (macOS's only row) is red until keep-written's item 4 lands.
   - Repair: compare assertion outcomes per row between front end and compilers, with a pinned list of these rows.

4. **Rule 7 lacks a residual: the library's configuration set on the build's command line.**
   - `-D_GLIBCXX_USE_CXX11_ABI=0` and `-D_GLIBCXX_DEBUG` change `sizeof(std::string)` and `sizeof(std::vector<int>)`.
   - Cerastes refuses `-D` of any reserved name (0011 item 2), so the user cannot mirror the build.
   - `CERASTES_BUILT_WITH_LIBSTDCXX` tests only `_GLIBCXX_RELEASE`. Today the size refusal covers this case.
   - Repair: state it under "Stated, not closed" and on the page; rule 2 and rule 3 also amend 0011 item 2 (the allow-list), which the plan does not name.

5. **Rule 3 against the real answers.**
   - The search lists of g++-15, g++-16, clang++-21 and `clang++-21 -stdlib=libc++` fit the intended parse, and `-include version` gives the version macro on all four.
   - Read literally, the rule refuses every answer: cerastes's C list itself starts with clang's resource directory. Say "cerastes's C directories after its own resource directory".
   - `g++-15 -stdlib=libstdc++` and `g++-16 -stdlib=libc++` fail with "unrecognized command-line option", so `--compiler=g++-15 --stdlib=libstdc++` is refused for g++'s reason.
   - The rule does not say how the resource directory is recognised in one run: g++ prints none; only its position before `/usr/local/include` identifies it.
   - `-include version` searches the working directory first (GCC's documented behaviour; not tried), so a file `./version` replaces `<version>`. Repair: feed `#include <version>` on standard input.
   - I found no wrongly accepted answer here: `g++-15 -m32` lacks `/usr/include/x86_64-linux-gnu` and is refused.

6. **Harness work is larger than §3 says.**
   - **The tie has no carrier outside verify kinds.** `// verify-options:` is refused unless the kind is verified, error or rejected (`scripts/run_tests.py` 728 to 731), and `// cerastes-fe-options:` unless `frontend-refused` (701). The three `frontend-ok`, one `frontend-warning` and ten golden tests cannot be tied; they pass under both (`S/s3/fe.16.smoke.log`, `S/s3/golden`), so say so.
   - **Goldens.** `golden_path` keys on `len(modes)` (1379 to 1382) and `find_orphan_goldens` claims only those paths (1514 to 1531). On macOS the ten `.libstdc++.golden` files become orphans, which is an error.
   - **Value-bearing libstdc++ tests must be tied to libstdc++.** `library_class_size.cpp`, the write-behind test and 1617's tests otherwise fail in their libc++ second run and on macOS. §7's untied `build/cerastes verify tests/scalar/library_class_size.cpp` suggests they are not.
   - **A tied test must get no second run:** the driver refuses the option twice.
   - **Scripts keyed on modes and not named:** `scripts/rejections.py` (line 123, the tool behind "the same rejection texts"), `scripts/ci_profile.py` (line 86, exclusions by mode), and the twin rule's `uncovered_modes`.
   - **Size:** `test_run_tests.py` has 347 mode-keyed lines in 23,882.

7. **Rule 5's fact is the back end's, and no one owns it.** The driver gets results through `cfg.out` (`src/driver/verify_main.cpp` 953). The file walk exists in `src/backend/system_read.cpp` (line 123), and `src/backend/verify_config.h` needs the library's directories. Commit 3 gives this to edg-backend-A, whose files are the driver's. Name the two back-end files and one agent.

8. **Rule 6's exemption can be turned into a value.**
   - `CERASTES_*` names are protected (`src/backend/annotation_checks.cpp` 1771), so defining first or `#undef` is refused.
   - `static_assert` is not protected; only `_Static_assert` is (1767).
   - `#define static_assert(c, m) int v = (c)` before the check line gives the program the value of `_GLIBCXX_RELEASE == N`.
   - Repair: exempt only when no program macro takes part in the expansion, as lemma rule R10 does.

9. **Start-up reading and Step 0.**
   - `tests/README.md` alone is 125,007 bytes. The handoff is 53 to 61 KB, the named record items about 35 KB, the plan 33.7 KB. That is about 125 KB without the README and 250 KB with it, against "about 95 KB" and the protocol's 120 KB. Name the README's sections.
   - The handoff's limit is "at most 20 concurrent verifier runs across all sessions and agents together"; §0 reads as 20 runs in total.
   - `asserts.py` and `order-spike.diff` do not exist in `S` (only `asserts.*.cpp` and the edit at `S/tree3/src/driver/verify_main.cpp` 564 to 585).
   - Step 0 has two configurations; libc++ with the shim after (macOS, the second run) is a third.

10. **CI profiles are not mentioned.** `scripts/ci_toolchains.toml` has rotating profiles with gcc 14 and 15 and clang 18, 20 and 22. "libstdc++ as clang selects it" is then not the native-ok GCC's library, and libstdc++ 14 was never measured. A test with a literal `CERASTES_BUILT_WITH_LIBSTDCXX(16)` and `native-ok` fails there.

11. **The order after keep-written is the planner's, not the owner's.** `plan.md` 217 says "Any time, blocking nothing", and keep-written has no plan. Give it a question number and the fallback.

## Notes

- **Counts that hold:** 435 C++ tests; 24 differ; 10 fail (`S/s3/h3/s16.log`: 28 passed, 10 failed); 14 hold; six `<cstdlib>` tests; 45 golden lines (46 occurrences); libstdc++ 15 and 16 goldens identical; sweep 117, 111 and 107; 79 differing values; the five `expect:` lines at L17, L26, L36, L45, L55. Plan size 33,728 bytes.
- **Search order mechanics:** EDG keeps `-I` and `--sys_include` in one ordered list (`cmd_line.c` 10843 to 10857), so `/usr/local/include` keeps its place behind the shim. It is empty here, so nothing was exercised.
- **Worktree:** three untracked files in the root (`hello.int.c`, `libcxx_headers.int.c`, `libcxx_headers.ti`); remove them before the planning commit. `CLAUDE.md` forbids any Claude trailer on commits.
- **Default against `g++`:** plain `g++` here reads libstdc++ 15 while the default row is 16. The table's version is a bootstrap-time label; comparing it with the version macro the front end saw in the run would keep it true.
- **Session size:** Commit 3 holds the switch, the harness mode, five follower scripts, about ten new tests, 20 golden files and six pages. Sessions 1 and 2 as written are likely three.
- **libc++ before 20:** from memory, its `stdlib.h` has the `#include_next` inside `_LIBCPP_STDLIB_H`; only 21 is installed here. If so, item 1's self-test also fails under shim-after on the clang-18 profile.
- **Other:** `run_contracts.py` uses g++ and must skip libc++-tied tests. vlibc's header comment "comes first on the system include path" becomes false. MA A1's "built with -mbmi2" will stand beside "built with libstdc++ 16".

### Critical Files for Implementation
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/src/driver/verify_main.cpp
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/scripts/run_tests.py
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/scripts/test_run_tests.py
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/scripts/check_vlibc_headers.sh
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/tests/vlibc/negative/reject_guard_defined_before_stdlib.c
