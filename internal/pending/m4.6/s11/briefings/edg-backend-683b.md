# edg-backend-683b (M4.6 session 11): question 683 after Audit B, build c3c

You take over from edg-backend-683 (context full). Read `$S/briefings/common.md`, `$S/edg-backend-683-report-1.md`, `-2.md`, its state file, then the RULE (decision 0011 item 4, the last
sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers", (a) to (g), uncommitted working copy; it is updated for this build) and Audit B's report
(`$S/auditor-report-b-1.md`, part 2; its probes under the path it names). Role `edg-backend-683b`: reports `$S/edg-backend-683b-report-<k>.md`, state `$S/edg-backend-683b-state.md`, scratch
`$S/edg-backend-683b/`. You own `src/backend`, `src/driver`, `internal/encoding.md`. Question 679's part is COMMITTED (`3a69b4aa`): do not change what it does. The worktree's `src/` holds
c3b. Machine share: 1 hook run at a time, builds `-j 6` under the build lock.

**The design change: positive identification in place of a list of bad shapes.**
- **(c), (d):** a `u`, `U` or `u8` character constant or an integer constant of the refused sizes is refused in EVERY replacement list of a macro of a verified file or the command line, reached
  from a condition or not (a macro's name can be formed, `UINT64_C(A_)` -> `A_UL`; a system header's `#if` can read it), and on every `#if`/`#elif` line as now. At the `#define` (no position for `-D`).
- **(f):** on an `#if`/`#elif` line of a verified file, a paste is accepted in one form only: a function-like macro of a SYSTEM file that pastes a parameter onto written text (`UINT64_C`) whose argument,
  as written on the line, is one plain number; and an object-like system macro (`SIZE_MAX`, `UINT64_MAX`) whatever it does inside. Every other reach of a paste is refused (user macros that paste, `__CONCAT`, `UINT64_C(NAME)`).
- **A system file's condition that expands a macro of the program** (macro_channel.cpp knows these: the invocation records rooted in a protected file's `#if`/`#elif` line that decision 0011 exempts, `_POSIX_C_SOURCE`,
  `_GNU_SOURCE` ...): the program's macro is then read in a condition: its text and what it reaches must pass the same rules as a verified file's `#if` line ((c), (d), (f), the predicate names, 0074 item 18 (6)); else refused at the
  program's `#define`.
- **(g):** a computed include is accepted only when the line's whole operand is one object-like macro whose replacement list (through further object-like macros of the same form) is exactly one plain string literal without a
  prefix. Everything else (a function-like macro, a paste, a stringized name, `<`) is refused at the line.
Whatever else the report lists as blocking comes with it. Then: self-test cases for each, `scripts/format.sh --check`, the sweeps of your predecessor (`edg-backend-683/sweep.py`: every tracked test with a trigger, 0 may differ;
the 38 + 73 system headers; every new `source_*`/`pp_*`/`config_read_*` test and the doc examples), freeze `$S/frozen/c3c` (README LAST, after SHA256SUMS), sources `$S/c3c-src/`. No existing test may change. Report 1 on c3c, short.
