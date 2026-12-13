# cerastes

A deductive verifier for C and C++ that verifies template code generically.
Contracts are written as `[[cerastes::...]]` attributes. The EDG front end
parses them, and the program is encoded into Viper and verified with Silicon
and Z3. Errors are reported against the C/C++ source.

Status: in development. `cerastes verify` checks C23 and C++20 programs that
use integers, control flow, calls with contracts, pointers and ownership, C
structures, the heap (`malloc`, `calloc` and `free`), arrays and pointer
arithmetic, quantifiers, pure functions and predicates. Classes and templates,
the project's aim, are not verified yet. The Overview page of the user
documentation says what is covered; `plan.md` is the roadmap and
`internal/status.md` says where things stand.

Website: https://cerastes.dev/. User documentation:
https://cerastes.dev/cerastes/doc/ (source in `doc/`; build it locally with
`scripts/build_docs.sh`).

## Getting started

cerastes is built from source on macOS on Apple silicon or on x86-64 Linux
(checked on Ubuntu 26.04). `scripts/bootstrap.sh` stops with an error on any
other system. On Windows, cerastes runs in Ubuntu 26.04 under WSL 2: install
the Linux packages below in the distribution, and clone and build there (in
your Linux home directory, not under `/mnt/c`). There is no native Windows
build.

On macOS, bootstrap installs what is missing with Homebrew; it needs Homebrew
and the Xcode Command Line Tools. On Linux it installs nothing and only checks
for its prerequisites, so install them first. On Ubuntu 26.04:

```sh
sudo apt-get install --no-install-recommends git curl unzip cmake ninja-build \
  python3 nodejs npm shellcheck openjdk-17-jdk-headless \
  clang-21 libc++-21-dev libc++abi-21-dev gcc-16 g++-16
```

Then, on every platform:

```sh
git clone https://github.com/cerastes-verifier/cerastes
cd cerastes
scripts/bootstrap.sh   # prerequisites, submodules, EDG + Silicon builds, pinned tools
scripts/check.sh       # build, lint, harness self-test, tests (the full suite takes hours)
```

Bootstrap is idempotent. The tool versions it pins are listed in
`internal/decisions/0001-toolchain-pins.md`; the
[Installation page](https://cerastes.dev/cerastes/doc/installation.html) of the
user docs has the details for each platform.

## License

Apache License v2.0 with LLVM Exceptions; see `LICENSE.txt`. The submodules
under `third_party/` carry their own licenses.
