# 0001 — Toolchain pins

- **Status:** accepted
- **Milestone:** M0 (2026-10-13)

## Context

M0 asks for a reproducible toolchain with every version pinned and recorded.
`scripts/bootstrap.sh` is the executable form of this record; change a pin
in both places.

## Decision

| Component | Pin | Obtained by |
|---|---|---|
| EDG front end | the organization's fork `cerastes-verifier/edg-compiler`, branch `cerastes` (decision 0066, since 2026-12-04; submodule URL https://github.com/cerastes-verifier/edg-compiler.git; from 2026-10-14 to 2026-12-04 the owner's fork `mborland/compiler`, decision 0009), currently at the fork's `9a224d16f21c42126b4be066e73e7b2db9c1780e` (2026-12-26, M5b's pin move): the tip of the fork's `cerastes`, which holds upstream `main` of 2026-12-23 (`6c9d69db9f`) and every fork rule of M5b; the pins before it (from `c8a18a5c47` back) and what each brought are in "Pin history". The base was upstream `034385ba0a` (`7.0-33`) in M2; see "Pin history" | submodule `third_party/edg`; stock preset `macos-arm-clang-debug`, built out of tree in `build/edg` |
| vlibc (C library contracts, decision 0030; from M4.5d1, decision 0046) | `cerastes-verifier/vlibc` `main` at `5962865a20f35c369bfb909a0376b9d26c1ac0e8` (2026-10-29: layout, CMake, tests, CI; `<vlibc/stdlib.h>` with `abort`, `exit` and `_Exit`); submodule URL https://github.com/cerastes-verifier/vlibc.git | submodule `third_party/vlibc` (headers only, nothing to build); guarded by `scripts/vlibc_tree.py`; its trusted contracts listed in `tests/vlibc/trusted_contracts.txt` (decision 0046 item 8) |
| Silicon | `viperproject/silicon` tag `v.26.08-release` = `6b540aa45e5af214f4727b7be463ce84b328fabd` | submodule `third_party/silicon`; `sbt assembly` → `target/scala-2.13/silicon.jar` |
| Silver | `viperproject/silver` `f02e7010639f314447d74732146644565aa8d135` (`v.26.08-release`, the commit Silicon's tag records) | nested submodule `third_party/silicon/silver` |
| Z3 | 4.16.0, `z3-4.16.0-arm64-osx-15.7.3.zip`, SHA-256 `41828fa07d5cb77bfaee326e8e6dac074f26329c09c633f9e66012bb917cf8ae`; on x86-64 Linux (S5, decision 0031) `z3-4.16.0-x64-glibc-2.39.zip`, SHA-256 `7288c49a5bd6dbafd7b0b0d1f65956b91672da24b08f09242919af159be3418e` | downloaded from the Z3 GitHub release into `build/tools/`, checksum verified |
| clang-format (the code style, S7, decision 0051) | 23.1.3, PyPI's `clang_format` wheel: macOS arm64 `clang_format-23.1.3-py2.py3-none-macosx_11_0_arm64.whl`, SHA-256 `79f53ac55434af6dda88eb90eeb65d903ff920c910f78041de41e3ca666dfba5`; x86-64 Linux `clang_format-23.1.3-py2.py3-none-manylinux_2_27_x86_64.manylinux_2_28_x86_64.whl`, SHA-256 `58bf1804216501669832a39f2415e14284337438a062ff564729792adec664ac`; the unpacked binary's own SHA-256, checked on every bootstrap run (`CLANG_FORMAT_BIN_SHA256`; the wheel is deleted after unpacking): macOS `5fd9412265516d41a7d0147c18254f78fffbc57554539be1497e4c33d82ee70c`, x86-64 Linux `5f4faeae3aadb096e72aad1fc9d36324e26bfaf7715e277637efd1da249e028f` (the newest release at least two weeks old; Homebrew's LLVM floats and Ubuntu 26.04 has only 21, so the jobs would disagree) | downloaded from PyPI into `build/tools/`, checksum verified, `clang_format/data/bin/clang-format` unpacked into `build/tools/clang-format-23.1.3/`; `scripts/format.sh` uses it |
| JDK | Homebrew `openjdk@17` (17.0.20.1); on Linux the JDK 17 that `JAVA_HOME_17_X64` names (GitHub's image: Temurin 17.0.20+1), else `/usr/lib/jvm/java-17-openjdk-amd64`; a JDK with `javac` and `jar` beside `java`, not a JRE (M4.5f1: record 0067 item 17 builds `scripts/viper_tokens` with them; Ubuntu `openjdk-17-jdk-headless`) | `brew install openjdk@17`; on Linux the image's or `apt` |
| sbt | 1.6.2 (Silicon's `project/build.properties`), started by the Homebrew `sbt` 2.0.10 launcher; on Linux the same 2.0.10 launcher, `sbt-2.0.10.zip`, SHA-256 `6ff28e1dea38d1de48ea3d4e903f0380b85b19f945a103e30ec4298717c90cd7` | `brew install sbt`; on Linux downloaded from sbt's GitHub release into `build/tools/`, checksum verified |
| Scala | 2.13.18 (silver's `build.sbt`) | fetched by sbt |
| VeriFast (differential tests, M5) | `mborland/verifast` branch `generic2` = `0fb63506a51cae559ae92348eb54ba7f7be0bf6d`: upstream `master` plus `a18da574` (generic templates) and `0fb63506` (concepts) | not built by bootstrap; see below |
| Antora (user docs, M1.5) | `antora`, `@antora/cli`, `@antora/site-generator` 3.2.1; `@antora/lunr-extension` 1.0.0-alpha.13 | exact pins in `doc/package.json`, locked by `doc/package-lock.json`; `npm ci` in `doc/` by bootstrap |
| Antora default UI (user docs) | `antora-ui-default` `master` at `0e38223adfd81eb74d4b1779e158f8ad05ff8923` (GitLab job 15385706035), zip SHA-256 `e0ac81aad26961a9cd3cf9bce692a598eff4a1bd2822ce73c9cdc13a15a1e70d` | vendored as `doc/ui/antora-ui-default.zip`; `scripts/build_docs.sh` checks the SHA-256 before every build (`doc/ui/README.md`) |
| GitHub Actions (docs CI) | `actions/checkout` v7.0.1 `3d3c42e5aac5ba805825da76410c181273ba90b1`, `actions/setup-node` v7.2.0 `8fccf151e3ba8038c300f83b40c8fd1e94f9c5ce` (the owner's Dependabot merge, PR #44, 2026-12-10), `actions/upload-pages-artifact` v5.0.0 `fc324d3547104276b827a68afc52ff2a11cc49c9`, `actions/deploy-pages` v5.0.1 `368f82528645a54fb793d4d04e342629a3f51346`; runner `ubuntu-24.04` | full commit SHAs in `.github/workflows/docs.yml` (from `git ls-remote`; all four are lightweight tags) |
| GitHub Actions (CI, decision 0016) | `actions/checkout` v7.0.1 and `actions/setup-node` v7.1.0 (the SHAs above), `actions/setup-python` v7.1.0 `6d4fd22b20465ccc0f7354476588e8df7c9ca0e0` (Dependabot, PR #16, merged 2026-10-29), `actions/cache` v6.1.0 `55cc8345863c7cc4c66a329aec7e433d2d1c52a9` (2026-06-26; its `restore` and `save` sub-actions), `actions/upload-artifact` v7.0.2 `cf430e030ddbb5b0abf93d22962f4752f3646cd9` (2026-10-07); runner `xcode-27` (GitHub's image, a public preview; `20261012.0260.1` when S2 started) | full commit SHAs in `.github/workflows/ci.yml` (from `git ls-remote`; all lightweight tags; releases at least two weeks old) |
| Node.js (user docs) | major 26 (`doc/.node-version`; CI's `setup-node` reads it); 26.9.0 / npm 11.19.1 locally | Homebrew `node`; bootstrap warns when the major differs |

Recorded but not pinned, because any recent version works and none of them
affects verification results:

| Tool | Version used in M0 |
|---|---|
| Host compiler and SDK (builds EDG; supplies the headers EDG parses) | Apple clang 21.0.0 (clang-2100.3.34.2), Command Line Tools 27.0.0.0.1788430756, macOS SDK 27.0 (build `26A425`), macOS 27.0.1 (26A434). CI selects the Command Line Tools on GitHub's `xcode-27` image and asserts their majors (CLT 27, Apple clang 21, SDK 27), recording the exact builds (`scripts/ci.sh`, 0016 item 2, 0053 item 1); the image deploying from 2026-11-04 (`20261104.0337`) has CLT 27.2.0.0.1792721180 |
| Linux host toolchain (S5, decision 0031) | GitHub's `ubuntu-26.04` image (`20261023.163.3` when S5 planned it), x86-64, glibc 2.43; Ubuntu's `clang-21`, `libc++-21-dev`, `libc++abi-21-dev` `1:21.1.8-6ubuntu1` (banner `Ubuntu clang version 21.1.8 (6ubuntu1)`, EDG emulates 210108); EDG's preset `linux-clang-debug` with ASan and the runtime library off. `scripts/ci-linux.sh` installs what is missing and asserts the majors (clang 21 with libc++ 21 at one package version, GCC 16) and glibc 2.43 exactly, recording the package versions (0053 item 1) |
| CI's toolchains (S8, decision 0053) | `scripts/ci_toolchains.toml`, validated by `scripts/ci_profile.py`: the references `macos-27` (the rows above) and `ubuntu-26.04` (the Linux rows), in both CI tiers; other toolchains (other clang and GCC majors on Ubuntu 26.04, a GCC build, Ubuntu 24.04, macOS 26) nightly or on dispatch. Each job asserts its profile's majors and records the exact builds in `build/ci-toolchain.txt` |
| GCC on Linux (the native-ok runs) | Ubuntu 26.04's `gcc-16`/`g++-16` `16-20260322-1ubuntu1`, a trunk snapshot (`16.0.1 20260322 (experimental)`): the newest GCC 16 that 26.04 packages (owner, handoff question 57); GCC 16.2.0 starts with Ubuntu 26.10 |
| GCC (the native-ok runs, 0008) | Homebrew `gcc` 16.2.0, the macOS 27 bottle (`--build=aarch64-apple-darwin27`, sysroot `/Library/Developer/CommandLineTools/SDKs/MacOSX27.sdk`, i.e. SDK 27.0); reinstalled by the owner on 2026-10-21, before which it was the macOS 26 bottle with sysroot SDK 26.5. CI installs the same formula and asserts major 16 (recording the full version) and that its sysroot is the asserted SDK (0016 item 3, 0053 item 1) |
| CMake / Ninja | 4.4.3 / 1.13.2 (CI: the image's, 4.4.4 / 1.13.2) |
| Python | 3.14.7 (the scripts need 3.9 or later; CI uses 3.14 through `actions/setup-python`, the image's cached 3.14.8) |
| ShellCheck | 0.11.0 |
| Homebrew | 7.0.9 |

Node is pinned only by its major version: nothing Antora produces depends on
the minor version, and CI uses the same major through `doc/.node-version`.
Bootstrap installs Homebrew's unversioned `node`, which floats. Homebrew also
has versioned `node@NN` formulae; switch to one if the floating major ever
breaks the build.

## Departures from plan.md

1. **EDG is pinned to upstream, not a fork.** The submodule URL is
   `https://github.com/edgcpp/compiler.git` so that anyone can build cerastes
   without access to a fork (owner's direction, 2026-10-13). Invariant 5 now
   reads: `third_party/edg` only ever pins an upstream commit; EDG changes are
   developed on a `cerastes` fork branch and land upstream before the pin
   moves. Consequence: the M1 configuration and the M2 attribute registration
   must either be upstreamed or avoid EDG source changes before cerastes can
   depend on them. M1 needed no EDG change (0002). The fork branch is
   `mborland/compiler` `cerastes`, and the rules for it are in 0003.
2. **JDK 17 instead of Homebrew `openjdk` (27).** Silicon pins sbt 1.6.2,
   whose build-definition compiler (Scala 2.12.15) cannot read JDK 27 class
   files. Under JDK 27, `sbt about` in `third_party/silicon` fails with
   `java.lang.NoClassDefFoundError: Could not initialize class
   sbt.internal.parser.SbtParser$`. Silicon's CI uses JDK 11, which Homebrew
   has deprecated; 17 is the newest LTS that sbt 1.6.2 supports. The build
   took 46 s on JDK 17.
3. **Z3 is a checksummed release download, not Homebrew `z3`.** Homebrew only
   carries the newest Z3 (5.1.0 on 2026-10-13) and changes it on every
   `brew upgrade`. Solver changes move timeouts and incompleteness, so a
   floating Z3 would make results unreproducible. 4.16.0 is the version
   Silicon v.26.08's CI tests against (`.github/workflows/ci.yml`) and the
   version of its bundled Z3 Java API jar. Silicon v.26.08 also verified the
   smoke fixtures correctly with Homebrew Z3 5.1.0, but that combination is
   untested upstream.
4. **EDG builds out of tree.** `cmake -S third_party/edg --preset
   macos-arm-clang-debug -B build/edg` keeps the submodule clean. The default
   target also builds EDG's runtime library; the whole build takes about
   10 s. Silicon builds in its own tree as the plan says; `target/` is ignored
   upstream, so the submodule stays clean.

## Running the front end

On macOS EDG has no C++ standard library of its own; it parses the SDK and
libc++ headers while emulating the installed clang. `cpfe` also needs
`EDG_BASE` to find `lib/predefined_macros.txt`. `scripts/cpfe.sh` does what
EDG's `HACKING.md` describes: it passes `--clang_version=<scraped>` and one
`--sys_include` per directory that `dev_tools/bin/edg-scrape-compiler` reports
for the installed clang. Bootstrap stores these values in `build/env.sh`.
Because of this, the headers EDG sees come from the host Command Line Tools,
which are not pinned.

**Known issue at this pin:** EDG cannot parse the macOS SDK 27.0 libc++
headers that include `<__algorithm/find.h>`, so `<iostream>`, `<string>`,
`<vector>` and `<algorithm>` fail with 10 to 17 errors in
`__algorithm/find.h` and `__algorithm/simd_utils.h`. `<cstdio>`, `<cstdint>`,
`<concepts>`, `<type_traits>` and `<limits>` parse cleanly. The hello-world
smoke test therefore uses `<cstdio>`. This is an upstream EDG issue and is out
of scope for M0 (no EDG modifications).

**Correction (M1.5, 2026-10-14):** `<utility>` does not parse either. M0 listed
it as clean, but `scripts/cpfe.sh --c++20 --no_code_gen` on a file that only
includes it exits 2 with 8 errors in the SDK's `_stdlib.h`, at lines 298 (3),
308, 345, 352, 360 and 368. Each is a parameter in Apple's block syntax (`^`),
for example `atexit_b`'s. There are three independent causes:
1. `_stdlib.h`'s block syntax, in all five failing headers (8 errors);
2. `__algorithm/find.h`, with notes in `simd_utils.h` (7 errors);
3. `__new/interference_size.h:23-24`, where `__GCC_DESTRUCTIVE_SIZE` and
   `__GCC_CONSTRUCTIVE_SIZE` are undefined (2 errors).

`<iostream>`, `<string>`, `<vector>` and `<algorithm>` have all three (17
errors); `<utility>` has only the first. Same Command Line Tools as M0 (SDK
27.0, CLT 27.0.0.0.1788430756). The owner raises these with the EDG team
(handoff, question 6). Root causes, reproduced on upstream on 2026-10-15:
`internal/edg_bugs/` 0005 (`__BLOCKS__`), 0007 (vector types not configured
for macOS) and 0006 (the interference-size macros).

**Fixes (2026-10-15).** Each cause is fixed by a branch of the fork, merged
into its `cerastes` branch and pinned here:
- 0005, pinned at `8e1eb6c0a6`: `<utility>`, `<cstdlib>` and C's
  `<stdlib.h>` parse. `<iostream>`, `<string>`, `<vector>` and `<algorithm>`
  have 9 errors left (causes 2 and 3), `<new>` 2 (cause 3).
- 0006, pinned at `99d825cff0`: `<new>` parses. `<iostream>`, `<string>`,
  `<vector>` and `<algorithm>` have 7 errors left, all in
  `__algorithm/find.h` (cause 2).
- 0007, pinned at `c1cb2bb47b` (with its test follow-up): none of the five headers has an error left,
  nor do `<map>`, `<unordered_map>`, `<functional>`, `<memory>`, `<array>`,
  `<span>`, `<ranges>`, `<format>`, `<numeric>`, `<optional>`, `<variant>`,
  `<tuple>`, `<sstream>`, `<regex>`, `<filesystem>`, `<new>` and `<cstdlib>`,
  with `scripts/cpfe.sh` and with `scripts/cerastes-fe.sh` (`--c++20`).
  `tests/edg-smoke/libcxx_headers.cpp` keeps it so. The fix enables vector
  types natively, which changes the IL layout: `GNU_VECTOR_TYPES_ALLOWED` is
  now required by `scripts/check_edg_config.sh` and `src/backend/edg_il.h`.
  The SDK's `<simd/simd.h>` now fails instead of being silently empty
  (`internal/edg_bugs/0013`).

## VeriFast

Per the pre-M0 decision, option (a) builds `mborland/verifast@generic2`
locally and option (b), recording its outcomes once, is the fallback. The
local tree `~/Documents/verifast` is on `generic2` at the pin above. Its
`bin/verifast` is a Linux x86-64 ELF, so it does not run natively on this Mac.
M5 decides between a native macOS build, running that binary in a container,
or option (b). Bootstrap does not depend on VeriFast.

**Owner decision (handoff question 8, 2026-10-13):** M5 runs the Linux
binary in a container and checks its outcomes against the recorded ones
(option (b)) as well.

## Changing a pin

1. Move the submodule (`git -C third_party/<x> checkout <rev>`, then
   `git add third_party/<x>`) or edit the constants at the top of
   `scripts/bootstrap.sh` (Z3 needs the release asset's SHA-256).
2. Run `scripts/bootstrap.sh && scripts/check.sh`. A Silicon update that
   changes error messages makes `tests/viper-smoke/fail_kinds.vpr` fail;
   update the message table in `scripts/run_tests.py` from silver's
   `VerificationError.scala`.
3. Update the tables above with the new SHAs and `--version` output.

## Pin history

- **EDG `9847356d` → `034385ba` (M2, 2026-10-14).** The owner's answer to
  M1.5 handoff question 2. The 8 upstream commits in between (`4e739c28`,
  `7a0533db`, `b971e940`, `0d49bfb9`, `d05f214f`, `996d67fa`, `435b7d16`,
  `034385ba`) touch CI, `dev_tools/`, `doc/source/testing.rst`,
  `util/eccp.sh` and `tests/expectations/`, nothing under `src/`
  (`git log 9847356d..034385ba -- src` is empty). `ninja` rebuilt nothing,
  `scripts/check.sh` was green and every golden was byte-identical. The
  version string below is unchanged because the binaries were not rebuilt;
  `git describe` is the record of the commit.

- **Submodule URL → the fork (M2, 2026-10-14; decision 0009).** Same pin
  `034385ba`, now fetched from `https://github.com/mborland/compiler.git`.
  Pins that are not yet pushed are fetched through the `fork-local` remote
  (`git -C third_party/edg remote add fork-local ~/Documents/compiler`).

- **Fork pins M2–M4.2a (2026-10-14 to 2026-10-21).** K `23f55e3628`, then
  `4ff94f065c` (EDG bugs 0003–0007), `0bcd9bf28a` (upstream `307002eae6`
  merged), P `b9519388ea` (0020 and series L, M, N, P); each is recorded in
  `internal/status.md`.

- **Upstream merge (S1, 2026-10-21).** P → `97c2141be9`, which merges upstream
  `main` `21065e551e` into the fork's `cerastes` (10 commits after
  `307002eae6`: #229, #307 (our 0005 re-committed), #302, #309, #218, CI,
  issue-template and test-filter commits). Under `src/` only four `.c` files
  change (`lexical.c`, `statements.c`, `decl_inits.c`, `lower_il.c`; no
  header, so the IL layout is unchanged; #309's hunk is compiled out with
  `DO_IL_LOWERING` 0). The full box suites at the merge match the
  expectations in both 64-bit configurations except the known `cwg1835` and
  `cwg2881`; every test's emitted Viper (667 `.vpr` and their maps) is
  byte-identical to P's; `check.sh` is green.

- **CI (S2, 2026-10-21; decision 0016).** No pin moves. `.github/workflows/ci.yml`
  runs `scripts/ci.sh` and the full `scripts/check.sh` on GitHub's `xcode-27`
  image (a public preview) with the owner's Command Line Tools, which
  `ci.sh` asserts together with GCC 16; the rows "GitHub Actions (CI)", "Host
  compiler and SDK", "GCC" and "Python" record it. A change of the image's
  tools fails the job until the owner moves the assertion and this record
  together.

- **Linux CI (S5, 2026-10-28; decision 0031).** No pin moves. New Linux pins: Z3's
  x86-64 glibc asset, sbt 2.0.10 by download, the image's JDK 17, Ubuntu's clang 21
  and libc++ 21, and the GCC 16 snapshot of Ubuntu 26.04. `scripts/bootstrap.sh`
  holds them in its `Linux-x86_64` case and `scripts/ci-linux.sh` asserts them; change
  a value in both and here together.

- **EDG bug 0022 and upstream `ec2f12cffa` (M4.2c, 2026-10-22).** `97c2141be9` →
  `f0ed5525af`, the owner's merge of branch `0022` (`3b05dd5c43`, the fix of EDG bug
  0022, based on upstream `main` `ec2f12cffa`) into the fork's `cerastes`; it brings
  the 11 upstream commits after `21065e551e` too. Under `src/`: `error.c` (0022),
  `templates.c`, `types.c`, `overload.c`, `il.c`, `il_display.c` (#173, #335, #340),
  `targ_def.h` and `defines_linux.h` (#38: 128-bit integer value limits when `__int128`
  is allowed), `il.h` (a defaulted parameter) and `il_def.h` (a comment): no IL layout
  change. Every test's emitted Viper is byte-identical to the previous pin's (1107
  `.vpr`, see `internal/status.md`, M4.2c); `check.sh` is green. One expectation
  changed, with the owner's approval: #38 removes EDG's spurious #61 on a valid
  `__int128` multiply, so the M3 probe `p9_wide_constants.cpp` is `frontend-ok`, and
  `p9_wide_constants_overflow.cpp` pins #61 on a product outside `__int128`. The box
  suites at `f0ed5525af` were not run by the session (owner's merge; the next box
  session).

- **vlibc pinned (M4.5d1, 2026-11-03; decisions 0030, 0046).** New submodule `third_party/vlibc` at `5962865`. A move
  of this pin is a soundness change: `scripts/vlibc_contracts.py check` fails on any changed trusted contract until
  `tests/vlibc/trusted_contracts.txt` is updated, and the soundness-auditor reads the diff (0030 item 5). An unpushed
  vlibc pin is fetched through a remote named `local` (`git -C third_party/vlibc remote add local ~/Documents/cerastes/vlibc`)
  and reported `NOT YET PUSHED`; `CERASTES_VLIBC_SRC` builds against another checkout (refused on `main`).

- **Submodule URL → the organization's fork (2026-12-04; decision 0066).** Same pin `f0ed5525af`, now fetched from
  `https://github.com/cerastes-verifier/edg-compiler.git`, whose `cerastes` branch holds every earlier pin. The
  `fork-local` remote still names the local clone `~/Documents/compiler`. A clone made before this runs
  `git submodule sync third_party/edg` and `git -C third_party/edg fetch --prune origin` once.

- **The spec-only series (M4.5f3 Part E, 2026-12-11; decision 0074 item 14).** `f0ed5525af` → `f6ef17b29e`, the tip of the
  fork branch `cerastes-ghost` (33 commits, S1 to S31 of `internal/upstream/attribute-registration.md` §5.15), not the
  fork's `cerastes` (`f60b5cabed`), which merges the series on top of the box session's unpinned upstream merge (M5b's,
  question 579); the pin guard holds because the tip is an ancestor of `cerastes`. No upstream commit comes in. Under
  `src/`: the attribute signature code `D` (spec-only code: `attribute.c`, `attribute.h`, which defines the feature
  macro `EDG_SPEC_ONLY_ATTRIBUTES`), its parsing and checks (`decls.c`, `decl_spec.c`, `expr.c`, `statements.c`,
  `scope_stk.c`, `il.c`), the generators' and lowering's skip of spec-only entities (`c_gen_be.c`, `cp_gen_be.c`,
  `lower_il.c`; `il.h`'s `ignore_routine_in_back_end` and `ignore_variable_in_back_end`, which cerastes does not
  call), `error_msg.txt`, one bit-field in `decls.h`: `il_def.h` unchanged, no IL layout change. Proof (F4, session 3):
  every test's emitted Viper and map byte-identical (10,308 files), the walker listing and diagnostics of all 7,211
  `.c`/`.cpp` test files identical, the rejection corpus and its texts identical, the VIR self-test identical, the
  110 walker golden tests and `tests/edg-smoke` passed (`internal/pending/m4.5f3/s3/`). The fork's suites at the tip:
  exactly the pin's own differences (`edg_x86_64` 10, `edg_x86_64_cp` 2), no spec-only test among them (session 2,
  `internal/pending/m4.5f3/s2/reports/edg-fork-report-9.md`). The
  owner pushed the fork's `cerastes` before the move, so the pin is fetched from `origin`.

- **The typedef series (M4.7 Part E, 2026-12-22; decision 0076 item 12).** `f6ef17b29e` → `0fb5ec0fc8`, the tip of the fork branch
  `cerastes-fntype` (5 commits, T1 to T5 of `internal/upstream/attribute-registration.md` §5.16), not the fork's `cerastes`
  (`c7c4769bca`), which merges the series beside the unpinned upstream merge (M5b's, question 579); the pin guard holds because the
  tip is an ancestor of `cerastes`. No upstream commit comes in. Under `src/`: a registration flag
  `RAF_TYPEDEF_FUNCTION_TYPE` and the feature macro `EDG_TYPEDEF_FUNCTION_TYPE_ATTRIBUTES` (`attribute.h`), the accepted position
  and the redeclaration check (`attribute.c`, `declarator.c`, `declarator.h`, `decls.c`, `decls.h`); `il_def.h` and every
  `il*` file unchanged, no IL layout change. **cerastes sets the flag on no attribute at this pin** (Part B does), so nothing changes:
  against the pin before, 13,376 regenerated Viper files and their maps byte-identical, the rejection corpus (4,908 runs) and its
  texts, 10,118 walker listings and the 1,448 golden and front-end tests the same (on the box, at the commit itself;
  `internal/pending/m4.7/s3/edg-fork-report-2.md`, `edg-backend-e-report-1.md`). The fork's two 64-bit suites at `59c521cb6e` (the tip
  without its last commit, which holds tests only): exactly the pin's own differences (`edg_x86_64` 10, `edg_x86_64_cp` 2); at the merge, that
  branch's own (9 and 6).
  Audit F read the series (`internal/pending/m4.7/s3/auditor-report-1.md`): nothing blocking.
- **One fix on the old pin (M5b, 2026-12-23; question 1010, the owner's (c)).** `f6ef17b29e` → `76cfd06573`, the fork branch
  `cerastes-1010`: one commit, the cherry-pick of `dec7d447a6` (record 0007, "Amendment (2026-12-23, M5b)"): 77 lines in `attribute.c`,
  `attribute.h`, `decls.c`, `decls.h`; `il_def.h` unchanged. It closes an unsound form that the merged fork closes too, whose tip cannot be
  pinned yet (`internal/notes/m5b.md`, "Owed by the pin move"). No upstream commit comes in. Proof: every older test's Viper, map, walker listing and
  rejection output unchanged; EDG's four new tests fail on the old pin and pass on the new, 106 other files with registered attributes unchanged
  (a native build; EDG's own suites ran at the tip only). The same fix for the branch `m4.7`, on its pin `0fb5ec0fc8`: `23c58997bf`. Both are ancestors of the fork's
  `cerastes` through a merge that keeps the tip's tree (`13f8ef471b`), so that the pin guard holds.
- **Both on one pin (M4.7 session 5, 2026-12-23).** `0fb5ec0fc8` → `23c58997bf`, the fork branch `cerastes-1010-fntype`: the merge of the fix into the typedef series, made and audited by M5b's session. It closes question 1010 on the branch `m4.7`, whose
  pin had the form too. cerastes built against it for the first time here: against this row's commit before it, 15,122 regenerated Viper files and their maps, the VIR self-test's files and 5,703 rejection runs with their texts are byte-identical; `main`'s
  46 changed tests pass (170 runs), and the program of 1010 (`internal/pending/m5b/s1/probes/lead-hole2/h1.c`), which verified at `0fb5ec0fc8`, is refused.
- **Three commits on it (M5b session 2, 2026-12-23; questions 1021 and 1027, the owner: "A, and you may add this one commit to the EDG pin", then "A" for the two others).** `76cfd06573` → `602e10f496`, the fork branch
  `cerastes-1021`; `il_def.h` unchanged, no upstream commit comes in; nothing changes for an embedding program that uses neither option. (1) `4af5462523`, Part I of M5b: the diagnostic `pp_value_wraps` for `#if` arithmetic that wraps, a remark by default (record 0011 item 4 (k), unsound without it; record 0022 item 3).
  (2) `57b3da70b7`: the option `--separate_pp_tokens`, white space at every token boundary that a macro expansion makes in the preprocessed output (record 0011 item 4, "No annotation that changes the program beside it": the comparison reads the front end's tokens from it). Proof: every pair of 90 (C) and 98 (C++) token
  spellings through 16 joints reads back as the two tokens; without the option the output is byte for byte the old one. (3) `602e10f496`: the diagnostic does not report a literal that does not fit its type: **record 0011 item 4 (d) is the only guard for `18446744073709551616u` in a condition and must stay.** The same on M4.7's pin
  `23c58997bf`: `c8a18a5c47`, the branch `cerastes-1021-fntype`, **the pin since M4.7 and these are in one tree.** Both are ancestors of the fork's `cerastes`.

- **M5b's pin move (2026-12-26; questions 579 and 1001; plan `.claude/plans/m5b-pin-move.md`).** `c8a18a5c47` → `9a224d16f21c42126b4be066e73e7b2db9c1780e`, the tip of the fork's `cerastes`, fetched from `origin`
  (`git ls-remote` gives it for `refs/heads/cerastes`). `c8a18a5c47` is its ancestor. **Comes in:** upstream `main` of 2026-12-23, `6c9d69db9f` (the fork's merges `81af5f444b` and `c0ad499c44`; what it changes for cerastes: `git show 9ee8ac2ba2:internal/notes/m5b.md`), and
  the fork's rules of M5b, filed in their records on 2026-12-26 (`internal/pending/m5b/record-drafts.md` says where each draft went):
  every declarator gets the registered attributes written before the declaration (0007; in the pin before as the cherry-pick `76cfd06573`);
  `RAF_FIRST_DECLARATION`, a registered attribute that must be on a function's first declaration (0007, pointer in 0006);
  an error in a lambda of a contract of a template is never silent (0007);
  a typedef declared again keeps every contract inside its type, or it is error #3607 (0076 item 12, question 744);
  in C, a contract can name a place of a structure that is completed later (0076 item 12, question 745);
  the front end reports every `__COUNTER__` and pragma operator, with the macros it stands in (0074 item 18);
  it reports every attribute that no embedding program registered, kept or dropped (0011 items 4 and 7), and none for its own texts (0011);
  a lemma's attribute-declaration and a ghost statement stand alone (0074 item 13);
  in C, spec-only code cannot declare a name that a declaration out of sight holds (0074 items 14 and 16);
  spec-only code cannot declare a structured binding (0074 item 14);
  a set of functions that mixes ghosts and real ones selects a real one or is an error (0074 items 14 and 16);
  `pp_value_wraps` also reports a signed left shift into the sign bit (0022). The `#error` guards of `src/backend/register_attributes.cpp` and `pp_events.cpp` name the fork's feature macros, so an older pin does not compile.
  No flag of the two new registration features is set in this commit (Part F of the plan sets them).
  **`il_def.h`:** new enumerators `stmk_expansion_statement`, `iek_expansion_stmt_info`, `sfk_builtin_current_exception` and `sfk_builtin_uncaught_exceptions`, `gcc_pk_diagnostic`, `pk_gcc_next_statement` (all but the next in the middle of their enum, so the later values move),
  `trk_collapsed_lvalue_reference`, `trk_collapsed_rvalue_reference` and `trk_reference_cast_type` (at the end); new bits `is_auto_cast` (`a_dynamic_init`, `an_expr_node`), `is_expansion_iterator`, `is_synthesized_expn_var` (`a_variable`),
  `is_expansion_prototype` (`a_scope`) and `in_expansion_prototype`; the entry `an_expansion_stmt_info` and its statement variant. cerastes builds with `-Werror` and no switch needed a case; the C++26 statement is unreachable from `--std=c23` and `c++20` (M8).
  The other IL facts that changed: `internal/il-inventory.md`, "M5b's pin move".
  **The tip is unsound for cerastes without two things, which land in the same commit:** the closed list of accepted pragmas (0017, the amendment of 2026-12-26: the merged front end accepts `#pragma GCC ivdep` in silence and g++ honours it) and the reader of the front end's
  events (0074 item 18; 0011 items 4 and 7: each dropped attribute is matched against the IL).
  **Proof, Step 0** (cerastes `6be6ba957d` at the old pin against the same sources on the tip; the table: `git show 9ee8ac2ba2:internal/notes/m5b.md`, "What the pin move changes"): 17,226 Viper and map files, 17,220 identical and 6 gone (`fnptr_typedef_repeated*`, question 744);
  6,402 rejection runs with their raw texts, 71 differ, 54 of them in diagnostic numbers only; 189 other rejected and front-end runs; the walker listing of 12,982 files, 20 differ; the walker oracle, none; the two readings of 24,016 runs, identical;
  626 golden and front-end files through `run_tests.py` at the tip (1,472 passed, 8 failed, each in the table; 3 macOS only); 2,384 probes. No must-fail test verifies at the tip and no rejection vanishes without a named commit (Audit C, Opus). Every `expect:` line that changes is the owner's answer (1039, 1604).
  **The final cut's proof:** the final cut against Step 0's lists of the tip: 34,440 Viper and map files byte for byte, 6,400 rejection runs and their texts the same but for the approved flips, 12,978 walker listings and the two readings of 24,012 runs the same but for those; everything else is a new test's (`internal/pending/m5b/p1/proof-c1h.txt`)

- **M5b keep-written, half B (2026-12-27; record 0084; plan `.claude/plans/m5b-keep-written.md`).** `9a224d16f2` → `27b2162025fb0e0a6414320a8f8d88ce0b6f84f7`, the branch `cerastes-keep-written`, to which the fork's `cerastes` is
  fast-forwarded with this commit; `9a224d16f2` is its ancestor. No upstream commit comes in: upstream's `main` was still `6c9d69db9f` on 2026-12-27 (`git ls-remote`). **Comes in,** ten first-parent commits:
  a constant records what the program wrote for it (`a_constant::origin`, record 0084 M1 to M9 and D);
  a written expression that names a file-scope constant is kept (EDG bug 0035, record 0084 K), and one whose value is an enumerator (0044: `_Generic`, question 2013);
  the event of a pragma operator covers its operand (record 0084 E);
  `__builtin_memcmp` folds to -1, 0 or 1 (0036); `#pragma pop_macro` gives back the macro that was pushed, with its position (0045, question 2014);
  three crashes on `_Noreturn`, `gnu::noreturn` and an attribute before `using enum` are errors or warnings (0037 to 0039).
  **`il_def.h`:** the enumeration `a_constant_origin` and the two-bit field `origin` in `a_constant`'s bit-field run, before `kind`; on Linux x86-64 the size (216) and the offsets of `type`, `expr`, `kind` and `variant` are the same (measured); on macOS half A's survey predicts the same (the run holds 31 bits there), not measured.
  The `#error` guards ask for `EDG_CONSTANT_ORIGIN` and for `EDG_PREPROCESSING_EVENTS` of at least 2, so an older pin does not compile. In this commit no reader of cerastes looks at the field.

## Dependabot

`.github/dependabot.yml` (owner, M1.5 handoff question 8) opens weekly
grouped pull requests for the SHA-pinned GitHub Actions and for the npm
packages in `doc/`. Both are pinned in the tables above, so a Dependabot pull
request must update this record in the same change (step 3 of "Changing a
pin"), and after an npm update `scripts/bootstrap.sh` must be re-run so that
`doc/node_modules` matches the lockfile.

## Raw version output (2026-10-13)

```
$ build/edg/bin/cpfe --version
Edison Design Group C/C++ Front End, version 7.0 (Oct 13 2026 13:28:50)
Copyright 1988-2026 Edison Design Group, Inc.

$ $CERASTES_JAVA -jar $SILICON_JAR <file>      # Silicon has no --version
Silicon 1.1-SNAPSHOT (6b540aa4@(detached))

$ $Z3_EXE --version
Z3 version 4.16.0 - 64 bit

$ $CERASTES_CLANG_FORMAT --version
clang-format version 23.1.3

$ $CERASTES_JAVA -version
openjdk version "17.0.20.1" 2026-08-18
OpenJDK Runtime Environment Homebrew (build 17.0.20.1+0)
OpenJDK 64-Bit Server VM Homebrew (build 17.0.20.1+0, mixed mode, sharing)

$ sbt --script-version            # launcher; the project runs sbt 1.6.2
2.0.10

$ clang --version
Apple clang version 21.0.0 (clang-2100.3.34.2)
Target: arm64-apple-darwin27.0.0

$ git submodule status --recursive
 034385ba0a6d08578aa3215fda6f674f2efb0c77 third_party/edg (7.0-33-g034385ba0a)   # since 2026-10-14; was 9847356d (7.0-25)
 6b540aa45e5af214f4727b7be463ce84b328fabd third_party/silicon (v.26.08-release)
 f02e7010639f314447d74732146644565aa8d135 third_party/silicon/silver (v.26.08-release)
```

*2026-10-20: milestone numbers follow the renumbering of 2026-10-20 (plan.md: old M4 → M5, M5 → M6, M6 → M4.5 for C and M7 for C++, M7 → M8).*

*2026-12-05, M4.5f1 session 1: the JDK pin is a JDK, not a JRE: `scripts/bootstrap.sh` compiles `scripts/viper_tokens/ViperTokens.java` with the pinned JDK's `javac` and `jar` against the pinned `silicon.jar` into `build/tools/viper-tokens.jar` (record 0067 item 17); `scripts/ci.sh` asserts both beside `$CERASTES_JAVA`. No compiler jar and no new download.*
- **M5b keep-written, half B, session b2 (2026-12-28; record 0084; questions 2030, 2036, 2039, 2143).** `27b2162025` →
  `9613577df0` (the branch `cerastes-keep-written`, to which the fork's `cerastes` is fast-forwarded with this commit;
  `27b2162025` is its ancestor). No upstream commit comes in: upstream's `main` was still `6c9d69db9f` on 2026-12-28
  (`git ls-remote`). **Comes in,** 19 first-parent commits:
  the operand of `sizeof` and `alignof` is kept inside a function (an enumerator of a local enumeration; in a local
  class a member's bound, a bit-field's width, `alignas`, `static_assert`, a default member initializer and a
  default argument; a parameter's bound in a block-scope prototype), in the function's memory region, reached by
  `lerk_constant_expr`; an operand with a GNU statement expression or a lambda (also one of a default argument it
  uses) stays a type;
  of the character devices the null device alone is opened as a source file, a pipe or another device on the include
  path ends the search with an error, and `#embed` takes a regular file only (EDG bug 0046);
  the include search passes by only a name that is not there, a path through what is no directory and a directory:
  every other failure to open is an error (EDG bug 0047);
  the mark of a written type reaches a template instance's node through the template parameter constant;
  the type that begins a compound literal right behind `sizeof` or `alignof` counts as written;
  the contract of a later declaration that the front end takes for the same as the first is kept, as it was written, in a list of its own on the routine (question 2039), where it was dropped without a trace.
  **`il_def.h`:** `a_byte_boolean is_written_type` in `an_expr_node::variant.sizeof_info` beside `is_type` (TRUE only
  where the scanner read a type as the operand), `a_bit_field is_written_type` in
  `a_constant::variant.template_param.variant.templ_sizeof` beside `is_std_alignof`, both in padding (no size or
  offset changes); a pointer at the end of `a_routine`, `unattached_contract_attributes`; the macros `EDG_SIZEOF_WRITTEN_TYPE` and `EDG_LATER_CONTRACTS_KEPT`; `--il_display` prints the node's field where `is_type` is
  TRUE.
  The `#error` guards ask for both macros, so an older pin does not compile.
  *Tests:* the six suites in both 64-bit configurations: only the known differences, 6 (`edg_x86_64`) and 5 (`edg_x86_64_cp`).
- **vlibc, the same session's Commit 4 (questions 1028, 1029, 1612):** `3e4d20f` to `3d992b46b0` (vlibc's `main`): contracts on
  `abs`, `labs`, `llabs`, `strncpy`, `strncmp` and their `vlibc_` twins. Twelve new lines of `tests/vlibc/trusted_contracts.txt`,
  read by the soundness-auditor (`internal/pending/m5b/p1/auditor-report-13.md`: nothing blocking). The row above names the first pin; the gitlink is the pin.
- **vlibc, the C++ library row's session 1 (2026-12-28; record 0083 item 4; questions 2121, 2123, 2126, 2139, 2141, 2144, 2146):** `3d992b46b0` to
  `8034236ed6` (vlibc's `main`): a forwarding `<cstdlib>`; `stdlib.h` and `string.h` forward before their guard, add their part only where the
  platform's header was read, say `noexcept` on GNU/Linux as the platform does, and `nullptr` in the contracts. Six lines of
  `tests/vlibc/trusted_contracts.txt` change (`NULL` to `nullptr`), read by the soundness-auditor
  (`internal/pending/cxx-library/s1/auditor-report-p2.md`, `-p3.md`). The driver suppresses the front end's warning #541 (2147).
