# edg-backend (a fresh instance), M4.5f3 session 3: the preprocessor channel (Audit G's blocking finding)

Read first: `build/m4.5f3/s3/briefings/common.md` (rules for every agent); `build/m4.5f3/s3/edg-backend-g-state.md`
and `build/m4.5f3/s3/edg-backend-g-report-2.md` (your Part G predecessor: the reader and the sweeps are built and
frozen as `g1`; its cautions hold: **never run `scripts/format.sh`**, format your files with `. build/env.sh;
"$CERASTES_CLANG_FORMAT" -i <files>`; frozen binaries read the LIVE `include/cerastes.h`); Audit G's report
`build/m4.5f3/s3/auditor-report-2.md`, finding 1, and its probes `build/m4.5f3/s3/audit-g/m01_counter_ghost.c`,
`m02_counter_check.c`, `m04*`, `m06*`, `m07_push_pop_ghost.c`, `m08_push_pop_check.c` (`v.sh <file> [mode]`);
**record 0074 item 18, the new paragraph "The preprocessor channel"** (`internal/decisions/0074-ghost-sequences-and-
ghost-code.md`, filed before this code; the owner chose this rule, question Q-s3-4); `annotation_checks.cpp`'s
`check_macro_unchanged` / `check_macros_in_il` / `directive_in_system_file` (how the back end already reads the
program's files and the IL's macro list).

**Your files:** `src/backend`, `src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`. **Machine share: 1
verifier run.** Role name `edg-backend`: report `build/m4.5f3/s3/edg-backend-p-report-1.md`, state
`build/m4.5f3/s3/edg-backend-p-state.md`. Build only through `flock build/m4.5f3/build.lock cmake --build build/cmake`.

**Build:** the rule of record 0074 item 18's new paragraph: a program whose own files (the main file and every header
that is not a system header: the same notion of "system" the back end already uses) hold the identifier `__COUNTER__`
or the operator `_Pragma` anywhere (code, an annotation, a macro definition; not inside a comment, a string or
character literal, or a header name) is refused, at the token's own line, with a tag and a message that says why
(propose the tag: an existing one if one fits, e.g. `annotation_macro_changed`, else a new one with its
`diagnostics.def` line; tell the orchestrator). Positive identification: read the files' preprocessing tokens (or the
exact lexical rules), not a substring search that a comment or a string would trip or a `\`-newline split would
escape (attack your scan with those). It runs in every mode, before anything is encoded. **Also:** check the pinned
system headers that a program can include (the glibc and libc++ headers under the `--sys_include` directories of
`build/env.sh`, clang's resource headers, vlibc's headers and `include/cerastes.h` itself) for macros whose
definition uses `__COUNTER__`, `_Pragma("push_macro` / `pop_macro`, or any `_Pragma`; list what you find with file and
line (record 0074's listed limit records it).

**Proofs** (on a frozen build `build/m4.5f3/s3/frozen/g2/` you cut when done, telling the orchestrator; nobody else
builds now): the audit's six probes refused in both modes; `vprdiff` against `build/m4.5f3/s3/g1/run2/vpr` (no file
changes: the rule only refuses), `rejections.py` against `g1/run2/rejections.txt` (only the new pins added),
`rejtexts.py` against `g1/run2/rej-out`, the VIR self-test against `g1/run2/selftest`, `run_tests.py --check-headers`,
your files' format. Hand back with the report.
