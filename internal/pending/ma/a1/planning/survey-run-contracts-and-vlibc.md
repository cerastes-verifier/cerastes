I read everything read-only and wrote no files. Path prefixes:

- `R/` = `/home/matt/Documents/cerastes/cerastes/`
- `V/` = `/home/matt/Documents/cerastes/vlibc/`

**Three findings change the plan.** g++ cannot run a contract that only a redeclaration carries, nor a contract on a builtin. `run_contracts.py` has no platform filter and no way to pass `-m` flags. `vlibc_contracts.py` would refuse most arithmetic and `#ifdef __x86_64__` contract headers. Details are in section 6.

## 1. Contracts that run

**Mechanism** [read]
- The opt-in is `-DCERASTES_RUN_CONTRACTS=1|2` with `-std=c++26 -fcontracts`, using g++ 16 or later (`R/scripts/run_contracts.py:63,68`; `R/include/cerastes_run.h:27-30`). `cerastes.h` then includes `cerastes_run.h`.
- The mappings are at `cerastes_run.h:710-727`. `REQUIRES`/`PRE` become `pre`, `CHECK` becomes `contract_assert`, and `ENSURES`/`POST` become `post` at level 2 only.
- In C the opt-in does nothing (`R/internal/decisions/0008-cerastes-header.md:177` onward, item 1).

**Declared-only functions** [read]
- g++ checks a contract in the function's definition, not at the call. The contract is therefore not checked around a linked-in implementation.
- Record 0008 item 10 (line 245): "a function that is *defined* in C, or in a file built without the opt-in: g++ checks a contract in the function's definition (`-fcontracts-client-check=pre` checks it in the caller; it works for a file that calls only functions defined elsewhere...)".
- Client check covers preconditions only, and GCC 16 hits an internal compiler error where a file also defines a function it calls (`R/doc/modules/ROOT/pages/ordinary-compilers.adoc:329` onward).

**Levels and sweep** [read]
- In the normal lane every test names a verdict for level 1 and level 2 (`ok`, `stops <pre|post|assert> @ Ln`, `refused`). Each is built at `-O0` and `-O2` (`run_contracts.py:12-20,66-67`).
- `--sweep` requires `--level`. It builds each `verified` C++20 test that has a `main`, with and without the opt-in, and compares exit status and output (`:468-483,539-553`). `check.sh` does not run it.

**Forms that do not run** [read]
- `cerastes_old(e)` is an "unknown" (`cerastes_run.h:764-766`).
- `cerastes_forall` is not called; it sets a mark and answers true (`:349-354`).
- Ghost sequences stand as the empty sequence.
- A clause that comes out false after the mark is set is **not reported** (`:101-104`).
- `owns`, `reads`, `live` and the range atoms are only null checks (`:468-558, 749-760`).
- `cerastes::old` and `cerastes::forall` are deleted (`:503-507`).
- Pure functions and predicates do run, as `inline` (`:735-736`).

**In `check.sh`** [read]
- The stage is `run-time contracts` (`R/scripts/check.sh:258-263`) and belongs to the `static` part (`R/scripts/check_parts.py:81`).
- On Linux with GCC 16 or later the canary must behave. Without it the run prints a note and exits 0. On macOS the canary decides (`run_contracts.py:25-27,647-651`).
- CI profiles `ubuntu-26.04` and `macos-27` have `gcc_major = 16`. The rotating profiles have 14 or 15, so the stage prints a note there (`R/scripts/ci_toolchains.toml`).
- The default inputs are only `R/tests/run_contracts/` and the `run_contracts*` doc examples (`run_contracts.py:59-61,388-398`).

**Looping harness** [read, plus inferred]
- I saw no input-loop harness. The samples I read (`R/tests/run_contracts/values.cpp`) use fixed values in `main`. I did not open every file there.
- The shape for `__builtin_bswap64` would be a C++ wrapper that is defined, has `const` parameters, carries `CERASTES_ENSURES(r, ...)` and returns the builtin. A `main` loop calls it [inferred].
- A violation aborts at the first bad input. The message gives function, file, line and macro name, **not the input values** (`ordinary-compilers.adoc`, "contract violation in function ...").
- The runner prints `FAIL <path>` with up to 8 `level N -Ox: ...` problems (`run_contracts.py:442-451`).
- Limits are 20 s per run and 600 s per compile (`:69-70`). A canary runs first.

## 2. vlibc's pattern

**Layout** [read]
- `V/include/vlibc/{stdlib.h,string.h}` are both explicit headers and shims. `V/src/` holds the `vlibc_` bodies (`string.c`, `alloc_core.c`, the glue). `V/test/` holds the GoogleTest tests.
- `V/CLAUDE.md`, Layout: "`include/vlibc` holds only headers named after C standard headers".

**The smallest header** is `V/include/vlibc/stdlib.h` (92 lines):
```c
#ifndef VLIBC_STDLIB_H
#define VLIBC_STDLIB_H
#include_next <stdlib.h>
#include <stddef.h>
#include <cerastes.h>
#ifdef __cplusplus
extern "C" {
#endif
// cerastes:trusted-contract vlibc: abort never returns (C23 7.24.4.1)
void abort(void) CERASTES_ENSURES(false);
...
// cerastes:trusted-contract vlibc: malloc returns NULL or the start of ...
void* malloc(size_t __size) CERASTES_REF_TO_UNINIT CERASTES_ENSURES(__r, __r == NULL || cerastes_owns_block(__r, __size));
```
The `vlibc_` twins follow in the same `extern "C"` block, with identical contract tokens under their own tags. Their bodies are in `V/src/` (for example `size_t vlibc_strlen(const char* __s)` with loop annotations).

**`R/scripts/vlibc_contracts.py` checks** [read]
- A tag line must be directly followed by a bodyless declaration of that name with a contract. A contract with no tag is an error. So are a wrong prefix (only `vlibc:`), a duplicate name and a missing reason (docstring, `:4-100`).
- No `#define`/`#undef` except the guard, and no `#pragma` or `#line`.
- The **only conditionals** are the guard, and `#ifdef __cplusplus` around exactly `extern "C" {` or `}` (`check_directives`, about `:300-380`).
- Every identifier in a contract must start with `__` or `cerastes_`, or be `NULL`, `false` or `true` (`:537`). The only casts admitted are `(char*)` or `(const char*)` of a `void*` parameter, and `(size_t)0`.
- `void *` signatures have two admitted contract shapes.
- Pairing: `vlibc_X` needs a trusted `X` in the same header, token for token, declared after it, inside `extern "C"`.
- `PARENTHESIZED_NAMES = {memcpy, memset, strcpy}` (`:740`).
- `HELPER_RE` (`:769-771`) admits only `CERASTES_PURE bool __vlibc_*(...) ... { return expr; }`, with parameters of type `size_t`, `int` or `char*` (`:772`).
- The shim directory may hold only `*.h`, and `include/` only `vlibc/` (`:954-971`).

**Trusted list** [read]
- `R/tests/vlibc/trusted_contracts.txt` lines have the form `name | header | declaration | reason`, sorted; `#` lines are ignored.
- `check.sh:142` runs `check` against it. A change is a golden change that needs an audit.
- CMake also runs `names` to generate the encoder's reserved-name table (docstring).

**Pin** [read]
- `R/third_party/vlibc` is a git submodule (`R/.gitmodules`) at `3e4d20f`. The `V/` checkout is at `3e4dd7b`, ahead of the pin.
- `R/scripts/vlibc_tree.py check` (`check.sh:118-120`) requires a clean tree at the gitlink, on vlibc's main.
- `CERASTES_VLIBC_SRC` is an absolute-path override. It is refused on `main` or a detached HEAD (`vlibc_tree.py:16-23,204-207`; `R/scripts/bootstrap.sh:314-326`).

**Driver** [read]
- `R/src/driver/verify_main.cpp:504-554` passes `--sys_include=<vlibc>/include/vlibc`, then `--sys_include=<vlibc>/include`, ahead of the platform directories. The path is compiled in (`CERASTES_TOOL_VLIBC_INCLUDE_DIR`, set from CMake's `CERASTES_VLIBC_DIR`).
- Record 0046 item 2 gives the order. Item 3 makes `include/vlibc` the "library class": trusted by path, but checked like user code.
- Item 7: a platform declaration's attributes are not held to the allow-list, and contracts must be consistent with them.
- Item 10: "`quick_exit`, the `__builtin_` functions and `<malloc/malloc.h>` stay as they are".
- Record 0030 item 3: "Declaring them *after* the system header keeps the system declaration first". Item 5: each pin move is audited and every trusted contract has a must-fail test.
- Record 0048 item 2: "`vlibc_contracts.py check` refuses a pair whose contracts differ, and a `vlibc_<name>` with a contract whose `<name>` has none".
- `R/internal/questions.md:4115-4116`: question 1030 is answered (owner, "a"). An `unpaired` tag is allowed, for `isdigit` and `<stdbit.h>`, to be built by a later vlibc session.

**Second library** [read]
- `/home/matt/Documents/cerastes/vlibm` holds only `CLAUDE.md` and licences.
- `vlibcpp` has headers but is not wired into cerastes. My grep of cerastes `scripts`, `cmake`, `CMakeLists.txt`, `src/driver` and `include` found no reference, apart from a test that rejects the `vlibm:` tag prefix.

## 3. Differential tools and `check.sh`

- **`R/scripts/regen_vpr.py --out <new dir>`** [read] regenerates `.vpr` and `.map` for every `verified` or `error` test in `tests/` and the doc examples, without running Silicon.
  - Compare with `python3 scripts/vprdiff.py <base> <new> [--allow f] [--show t]`. New entries are only counted unless `--strict-new` is given.
- **`R/scripts/rejections.py <out> [--base <record>]`** [read] records what the binaries report as `test, mode, tag, line`.
  - The corpus is **hard-coded** (`:56-58`): the `negative/` directories of `scalar`, `memory`, `vlibc` and `annotations`, plus the `frontend-error` tests under `tests/annotations`. **A new `tests/intrinsics/negative/` is not in it.**

**Session tools** in `R/internal/pending/s15/s1/tools/` (the README says they were re-pointed from S14) [read]:

| Tool | What it does | Hard-coded |
|---|---|---|
| `memrun` | runs a command in a systemd scope with memory limits (10 GB a run) | slice `cerastes-s15.slice`, 34 G |
| `proof.sh` | VIR self-test files, regeneration, rejections and texts for a frozen binary | `S=.../worktrees/s15/build/s15/s1` |
| `snap.sh` | snapshot commit of the working tree to a temporary ref | worktree `s15`, `refs/tmp/s15-s1-*` |
| `boxcheck.sh` | full long-tier check on the remote box | `W` = s15 worktree, ref `s15`, `matt@clang4.cpp.al`, `s15-check`, `~/cerastes-s15` |
| `unfreeze.py` | record 0078's inverse diff (of no use to this lane) | `ROOTS` regex for the s15 worktree (`:38`) |

**`check.sh` stages in order** [read]: edg tree (115), vlibc tree (118), build (122), lint (125), edg configuration (150), harness self-test (158), tests (167), viper lint (196), vir self-test (202), token table (234), walker oracle (252), run-time contracts (258), docs (265).
- `CERASTES_CHECK_BASE=<commit>` is the PR tier. Silicon runs only for tests changed since the base, the doc examples and a fixed 1-in-8 sample. The token table is skipped and `CERASTES_LONG=1` is refused.
- `CERASTES_CHECK_KEEP_GOING=1` applies only when every failed run is a Silicon time limit (status 75). Later stages still run, the lost tests rerun alone with `-j 1`, and the check still ends "NOT green".

## 4. Tests

**Header lines** (`R/tests/README.md:54-148`) [read]:
- `expect: verified | error <cat> @ Ln | rejected <diag> @ Ln|none | frontend-* | golden | native-ok`
- `verify-options:` is a closed list: `--strict-init`, `--strict-owner`, two self-test hooks and `-D...`. **It has no `-m` flags or `-I`.**
- `cerastes-fe-options:` goes with `frontend-refused`; `timeout:` is for `tests/long/` only; `twin:` names the positive test.
- `mode: c++20 | c23`, comma-separated, gives one run per mode. A `.c` file runs in both under `DUAL_MODE_DIRS`, unless it has `// c-only: <reason>`.
- `platform:` is a suffix on a `mode:` or `c-only:` line. `register_asm_label.c:4` reads "`// c-only: ...; platform: linux`".

**What `platform:` means** [read]: the test is **skipped**, not expected to fail: "`SKIP <test>: runs on <platform> only`" (README:474-478; `run_tests.py:3815-3819`). The values are only `linux` and `macos`, so `linux` does not mean x86-64.

**Picking up `tests/intrinsics/`**
- Discovery and CI part splitting are automatic (`check_parts.py:150-162`; no area list seen in `ci.yml`) [read].
- These lists are hard-coded in `R/scripts/run_tests.py` [read]:
  - `NATIVE_POLICY_DIRS` (482)
  - `NEGATIVE_DIRS` and `TWIN_AREAS` (498-511)
  - `ERROR_TWIN_AREAS` (515)
  - `DUAL_MODE_DIRS` (886)
  - long-test areas, which derive from `TWIN_AREAS`
- `scripts/test_run_tests.py` pins these lists (about lines 18365, 18564, 18833), and `rejections.REJECTED_DIRS` at 22466.
- `mutate.py:236` defaults to `tests/scalar` only.
- The same lists need a doc examples directory `examples/intrinsics`.

## 5. Docs

**Nav** (`R/doc/modules/ROOT/nav.adoc`) [read]: Overview, Installation; a Tutorial; a Reference block (Annotations, Building with ordinary compilers, Verifying a program, Integer semantics, Memory and ownership, Error messages); a Developer guide.

**Examples** [read]: test files under `doc/modules/ROOT/examples/<page>/`, included as `include::example$<page>/<file>[tag=...]`. `check_doc_examples.py` rejects inline C or C++, and orphaned examples.

**Error messages page** [read]: exactly one `== <category>` per driver category (23), each including an `error <category>` example (rule h). `cerastes-*` rejection tags get no section; the introduction points to the pages that describe them.

**`R/doc/modules/ROOT/pages/verifying.adoc`** [read]

(a) Lines 103-111: "A *system file* is not verified. It is a file under one of the system include directories the tool was built with (...), or exactly the `include/cerastes.h` of the cerastes checkout." It ends at 110-111: "A function declared in a system file is used only through a contract; its body is never read."

(b) Lines 221-228:
> In this version vlibc covers `abort`, `exit` and `_Exit`, whose contract is that they do not return (`CERASTES_ENSURES(false)`); `malloc`, `calloc` and `free`, whose contracts say what an allocation is and that `free` takes the whole of one (...); and six functions of `<string.h>`: `strlen`, `strcmp`, `strcpy`, `memcpy`, `memcmp` and `memset` (...). Every other function of the C library has no contract yet, and a call of one is rejected (`call_without_contract`); `realloc` gets its contract in a later milestone.

(c) Every `__builtin_` mention in the pages:
- 342-343: "On macOS the system's `<string.h>` makes `memcpy`, `memset`, `strcpy` and some others, in C, macros that call checking versions (`__builtin___memcpy_chk` and its kin) unless `_FORTIFY_SOURCE` is 0."
- 1205-1206: "`quick_exit`, `__builtin_trap`, `__builtin_unreachable` (and C23's `unreachable()`) and `std::terminate` are rejected."
- 1886-1889: "... the functions of the C library that <<vlibc,vlibc>> does not cover yet (for example `quick_exit`, `__builtin_trap`, `__builtin_unreachable` and `std::terminate`)."

**`annotations.adoc`** [read]
- Library reserved names, lines about 308-325: "The functions of the C library that ... vlibc covers (in this version `abort`, `exit`, `_Exit`, `malloc`, `calloc` and `free`, and vlibc's own ...) are an exception: their contract comes from vlibc's header only." This list already omits the `<string.h>` six.
- `cerastes_` names, lines 1447-1448: "Every name that begins with `cerastes_` or `CERASTES_` is reserved for `<cerastes.h>`".

## 6. Surprises

1. **There is no single source to run for builtins.** A builtin has no declaration, and `ma.md` puts its contract in a C++ table (`builtins.cpp`). A runnable test is a second, hand-written copy that can drift. The plan needs one source (generate the table from annotated wrappers, or generate the harness from the table) [inferred].
2. **A vlibc-style redeclaration does not run.** `ordinary-compilers.adoc:318`: "a contract that only a later declaration of the function carries. vlibc's headers do this...". g++ refuses it through `<vlibc/...>` and checks nothing through the bare header. Record 0008 lists "vlibc's own headers under the opt-in" as not built [read].
3. **There is no architecture or platform filter.** `run_contracts.py` never reads `platform:` (`test_problems`, `:419-428`). An x86 intrinsic test in `tests/run_contracts/` would fail to compile on arm64 macOS wherever the canary passes [read/inferred]. A guard inside the file, or a new runner filter, is needed.
4. **There are no `-m` flags.** `run-contracts-flags` works only with `refused` (`:177-178`). `_mulx_u64`, `_pdep_u64`, `_lzcnt_u64` and `_rdrand64_step` need `-m...` or `__attribute__((target))`, and a CPU that has the feature, or the program gets SIGILL [inferred].
5. **The test must also verify.** Files in `tests/run_contracts/` are ordinary tests with `expect:` lines (README:712-716). A random-input loop needs invariants, and a usual PRNG wraps, which cerastes rejects (record 0022). `.harness-skip` is allowed only for `tests/differential/verifast` (`run_tests.py:187`). The likely answer is a separate directory and runner [inferred].
6. **It is not always a build failure.** Without GCC 16 the stage passes with a note. A clause using `old` or `forall` can be silently unreported. The run catches contradictions only, never a weak contract [read/inferred].
7. **g++ compiles its own intrinsics, not clang's.** The front end reads clang 21's headers, while the run tests g++'s implementation of the same names. That tests the contract against the CPU, not against what cerastes parsed. I did not check which clang builtins (`__builtin_addcll`, the rotates) g++ 16 provides.
8. **`vlibc_contracts.py` would refuse a likely intrinsic header:**
   - `unsigned` in a cast such as `(unsigned __int128)__x` is not an allowed identifier.
   - `#ifdef __x86_64__` is refused.
   - A file named `immintrin.h` breaks vlibc's "C standard header names" convention.
   - The tag prefix must be `vlibc:`.
   - A separate intrinsics library directory would also need driver, trust-class and checker changes [inferred].
9. **Clang's headers** [read, `/usr/lib/llvm-21/lib/clang/21/include`]:
   - `_addcarry_u64` (`adcintrin.h`) is `static __inline__` in C but plain `__inline` inside `extern "C"` in C++. It is `constexpr` there from C++11, so a redeclaration spike must try both modes.
   - `_mulx_u64` (`bmi2intrin.h:241-247`) carries `__target__("bmi2")` and ends in `return (unsigned long long) __res;`.
   - There is no `stdbit.h` in clang's include directory.
10. **Current refusal path** [read]: `bodiless_callee_usable` (`R/src/backend/encode.cpp:39555-39577`) takes library trust first, then requires a contract, else `call_without_contract`. The `assert` recognizer matches `__builtin_expect` by name (`:46096-46111`), so a builtin table must leave that path alone. `tests/scalar/negative/reject_builtin_{expect,trap,unreachable}.c` pin the current refusals.
