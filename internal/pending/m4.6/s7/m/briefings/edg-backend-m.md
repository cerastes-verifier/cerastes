# edg-backend-m (M4.6 session 7): Part M in the encoder (record 0075 item 17), design phase

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s7`). Role `edg-backend-m`: report
`$S/edg-backend-m-report-<k>.md`, state `$S/edg-backend-m-state.md`, scratch `$S/edg-backend-m/`. **Machine share: 1
verifier run; builds `-j 6` (code phase).** Your files (the code phase, after the go file): `src/backend/`,
`src/driver/`, `include/cerastes.h`, `src/diagnostics.def` if a text needs a line, `internal/encoding.md`. **Phase 1 is
design only: no edit of `src/` until `$S/go-m.md` exists.** Probes: `$S/frozen/base/cerastes` (the tip's binaries,
ready when `$S/frozen/base/README` exists; until then read code), no-Silicon probes through the regeneration hook.

**Why.** C23 5.1.2.3.2 (2): when `main` is defined with `int argc, char *argv[]`, `argc` is nonnegative, `argv[argc]`
is a null pointer and `argv[0 .. argc)` point to strings that live for the whole program. The owner's answer 581:
`main(int argc, char **argv)` is the program's entry and `argv[0..argc]` is readable as pointers; the argument strings
are not readable (M8); answer 593 (planner): any other parameter list of `main` is refused. Today a `main` with
parameters is an ordinary function (`src/backend/encode.cpp` about 44410: only a parameterless global-namespace `main`
is the entry and calls `program_start`, decision 0041 item 4); no test uses `argc` or `argv`.

**Read:** record 0075 item 17 (`internal/decisions/0075-chars-and-strings.md`, about lines 715 to 747) and item 19;
the plan's §1 ("Not built": `envp`), §2 item 17 and §6 Part M; P93 (d) in the record's facts table (the parameters
are ordinary ones in the IL); `encode.cpp`'s entry recognition and every place that asks whether a function is the
entry (`Program::entry`, the `program_start` comments at about 10459, 18644, 18759, 44410).

**Design** (`$S/design-m-encoder.md`; then report 1 and hand back), each claim [R] with file:line:
1. **Positive identification of the entry form:** exactly which declarations are the entry: `int main(int argc, char
   **argv)` and `int main(int argc, char *argv[])`, in C23 and C++20, at file scope in the global namespace (unnamed
   parameters? a `const` anywhere, `char **const argv`, `const char **`, `signed char **`, `int main(int, char **,
   char **)`, `main(int)`, `main(long, char **)`, a K&R definition in C, a declaration before the definition, a
   `[[noreturn]]` or a `static main` in C++: say which is accepted and which is refused with which text), and that a
   parameterless `main` stays exactly as today (byte-identical Viper and map).
2. **The refusal** of every other parameter list: tag `unsupported_declaration`, the text, at the declaration's line;
   `envp` named (M8); a `requires` on `main` and a call of `main` stay refused as today.
3. **What the VIR receives**: the entry with its two parameters and their types; how `argv[i]`, `argv[i] == NULL`,
   `argc` in a loop condition and `argv[i][j]` reach the VIR (the last must fail `permission` downstream: no encoder
   refusal needed if the VIR holds nothing there; say which). The split with il-analyst-m (who designs the VIR and
   lowering side in `$S/design-m-vir.md` at the same time): read it when it appears and note any mismatch.
4. **The pins the advisor asked for**, each probed on the base and predicted after: `argv` passed to a helper that
   loads `argv[i]`; `argv[i]` stored in a global (or a structure) and reloaded in another function; `argv++` then
   `argv[0]`; and `argv` passed as a string or a range argument (a `reads_range(argv, argc + 1)` callee). Say how each
   falls (verifies, fails at which row with which category, refused with which tag). Nothing wider is built: a form not
   in record 0075 item 17 is refused at its C line, pinned, with home M8, and reported as a deviation.
5. The plan gives you "the backstop"; it lives in `src/vir/check.cpp` (about 1295), which is il-analyst-m's file: say
   what the encoder guarantees so that the backstop is unreachable, and what the backstop should refuse.
