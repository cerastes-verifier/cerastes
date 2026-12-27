# Builds for half A (edg-backend-A).  All on the old computer (mborland@192.168.1.167), lane ~/cerastes-lanes/keep-written
# clang 21.1.8, linux-clang-debug preset, no ASan.  Ready since 2026-12-27 ~02:00Z.

| label | EDG commit | binaries in the lane |
|---|---|---|
| up  | 6c9d69db9f (upstream main, unmodified) | build/up/bin/cpfe (lowers to C), build/up/bin/cpfe-cp (C++-generating back end: prints C++). No cerastes-fe. |
| pin | 9a224d16f2 (the pin) | build/pin/bin/cpfe, cpfe-cp; out/pin/cerastes-fe (cerastes CMake of W at bb6ded467d, vlibc 3d992b46) |

## How to call (from this workstation; one local file each, plus the quoted-include headers of its directory)
- S/tools/rfe.sh  <label> <--c23|--c++20> <file> [options]   our cerastes-fe, IL display to stdout (label pin, later kw...)
  DISPLAY_OPT=--cerastes_walk for the walker's listing.
- TOOL=cpfe|cpfe-cp S/tools/rcpfe.sh <label> <mode> <file> [options]   the stock front end (default cpfe); --il_display works.
  GEN=1 prints NAME.int.c after the run: with cpfe-cp that is the C++ it generated (shows a dropped or kept expression).
- A run takes about 2 s plus ssh.  Full paths for the files.  Diagnostics name the basename.  Output is stdout+stderr.
- Hundreds of MB of IL display for files with library headers: redirect or filter, do not print.
- Not covered: a file that needs -I or -D: pass them as options (headers must be in the file's directory).

## Also on this workstation
The frozen pin front end of the orchestrator: S/pin/fe.sh (same commit, 9a224d16f2).

| m-a4 | kw-snap-4 = 5c4f87e028 (commit 2 amended e22b6a13d3 + event 010f341882 + trial merge of 0044) | build/m-a4/bin/cpfe, cpfe-cp; out/m-a4/cerastes-fe (FULLY_RESOLVED as the pin's cerastes configuration) |
| m44 | 0044 alone on upstream (WIP) | build/m44/bin/cpfe, cpfe-cp |
| m-fin | cerastes-keep-written = 59dcfb6e98, the final tip of half A (edg-backend-A4) | build/m-fin/bin/cpfe, cpfe-cp; out/m-fin/cerastes-fe |
| m-fin2 | cerastes-keep-written = 27b2162025 (m-fin plus one commit of text and comments), tree = the lane's `tree` (edg-backend-A5) | build/m-fin2/bin/cpfe, cpfe-cp; out/m-fin2/cerastes-fe |
