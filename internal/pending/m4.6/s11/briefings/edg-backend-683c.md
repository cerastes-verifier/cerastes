# edg-backend-683c (M4.6 session 11): question 683, two closing rules after Audit D, build c3e

You take over from edg-backend-683b (context full). Read `$S/briefings/common.md`, `$S/edg-backend-683b-report-1.md` and `-2.md`, its state file, the RULE (decision 0011 item 4, last sub-item, working copy, now with (i) and (j)),
and Audit D (`$S/auditor-report-d-1.md`; probes `$S/audits/d/`). Role `edg-backend-683c`: reports `$S/edg-backend-683c-report-<k>.md`, state `$S/edg-backend-683c-state.md`, scratch `$S/edg-backend-683c/`. You own `src/backend`, `src/driver`,
`internal/encoding.md`. The worktree's `src/` holds c3d (= `$S/c3d-src/`); question 679's part is committed: its behaviour does not change. Machine share: 1 hook run, builds `-j 6` under the build lock.

Build (both at the last gate, tag `ambiguous_source_text`, as the rest of 683; keep it small: two rules, not more machinery):
- **(i) a macro's name is ASCII.** A `#define` in a verified file whose macro name (or a parameter's name) holds a character outside ASCII is refused at its line. Why: the front end answers `defined(HASé)` with 0 for a defined macro (gcc and clang 1;
  `$S/orch-probe/na/a.c`), and its list names such a macro `HAS\u00e9`, so that no lookup of ours finds it (Audit D's B2). Names in replacement lists and in code stay free (`#define N größe` is accepted).
- **(j) no string literal in a condition.** A `"` token (any prefix, raw ones too) on an `#if`/`#elif` line of a verified file, in a replacement list of the PROGRAM that the line reaches, and in a program macro that a system condition expands is refused
  (it can only stand there to be dropped); in a SYSTEM macro's list that the line reaches, a raw string's prefix is refused. Why: Audit D's B1 (`SECOND(R"(")", E(defined FOO))`), and it takes a whole class of reading differences out of (h).
  `__has_include("x")` and its kin keep their own refusal and errors.
Check with Audit D's probes (B1, B2, "another cause") and its list of forms refused on c3d: none may come back. Self-test cases for both rules (a refusal and an accepted neighbour each).
Then the sweeps as before (every tracked test and doc example with a trigger, now also a `"` on a condition and a non-ASCII byte on a `#define` line: 0 may differ; the 38 + 73 system headers; every new `source_*`/`pp_*`/`config_read_*` test),
`scripts/format.sh --check`, the driver self-test, freeze `$S/frozen/c3e` (SHA256SUMS, README LAST), sources `$S/c3e-src/`. If an existing test would change, stop at it and tell me. Report 1, short.
