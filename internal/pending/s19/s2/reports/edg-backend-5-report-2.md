# edg-backend-5, report 2 (S19 session 2): Part C's encoder half, in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/c-wt

## Outcome
- Item 10 (e) and (a) are in c-wt, as counsel's report 4 says: 256 cells for one structure type, no nesting limit, test in `signature_vtype` alone.
  Builds; `cerastes-vir-selftest` 6,239 lowering cases and 2,012 rejection cases, 0 problems (that build holds C6's unfinished lower.cpp).
- Counsel's two checks: **(1) as expected** (`cerastes_owns(*p)` alone crashes at 448 cells and at a chain of 58; 384 and 56 pass), so the
  crash at 384 to 448 is not the by-value one. **(2) no crash** (256 cells each inside 8 single-member structures), so nested members are not counted.
- By-value parameter, result and argument without `owns(*p)` pass at 256 cells in C23 and C++20 (int, nested and pointer members).
- **The way out has a limit of its own:** owning ONE member of a large structure (`cerastes_owns(p->m0)`) crashes between 1,984 and 2,048
  cells (a2 too: not from this change). The message's advice works up to there. It belongs in the same M8 line as the `owns(*p)` crash.

## Lines (c-wt; diff saved as /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/edg-backend-5-part-c.patch)
- `src/backend/encode.cpp` 840-846: in `signature_vtype`, after the 7-element branch, `unsupported_type` with the reason.
- `src/backend/encode.cpp` 26672-26698: `kMaxByValueCells` (256U) and `value_cell_reason` (counts with `vir::value_cells`; an incomplete list is
  over the limit). `reject_array_value` and check.cpp are untouched.
- `src/viper/selftest.cpp` 2013-2022: an output directory starting with `-` is refused, status 2 (tried `-x`, `--help`, `-`; nothing created).
- Format: my two files are clean; `format.sh --check` in c-wt reports lower.cpp (C6's).

## Behaviour (probes: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/probes-c/{gen.py,run.py,new-final.txt,a2.txt}; hook silicon_timeout)
- Refused at 257 (flat and 2 levels) and at 4,095: parameter, result, argument, function type taking or returning it, declaration that nothing
  calls (yes: it binds; a2 accepted all of these, and crashed at 4,095 for parameter, result and argument).
- Accepted as before: 256; 257 cells used through a pointer to one member; `t = (struct S){0}` / `t = S{}` over 257; all of 32, 33, 64 levels.
- **The line** is the function's declaration line (where other signature refusals stand, record 0071's pins), not the parameter's own line.
  **An argument gets no diagnostic of its own**: the callee's signature is refused (counsel's placement), at the callee's declaration.
- A chain past 64 levels by value: now one `unsupported_type` ("cells cannot all be counted") where a2 printed 34 lines of "contains the struct
  itself" (`unsupported_expression`). No test names that text.
- Not fixed, pre-existing (a2 the same): at 4,095 cells a one-member `owns` and a zero literal crash; a 64-level chain crashes with a one-member `owns`.

## Tests (drafts: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/tests-c/memory, `gen.py` writes them; not in tests/)
8 files: `by_value_cells_member.c`, `by_value_cells_16.c` (verified, native-ok); `negative/by_value_cells_{param,result,uncalled,fn_type}.c`
(rejected), `negative/by_value_cells_{member,16}_wrong.c` (error postcondition). `run_tests.py` on c-wt's build: 28 passed, 0 failed (both modes,
native-ok clang 4 and GCC 4).
`cerastes-vir-selftest` builds VIR by hand and never runs the encoder, so it cannot hold these cases: there are no new self-test cases.
256 accepted is not a test (no verdict): recorded in new-final.txt (`c256_*`, `l32c256_*`: accepted).

## Open
- Tests are to be copied into `tests/memory/` (and the `tests/README.md` row) by whoever owns that.
- Nothing proved or regenerated. "As built" for the record: no check.cpp mirror; the limit is on signatures only.
- T-C: 13 of 46 runs done at 14:11 UTC (eb5-tc goes on); not fetched.
- No counsel calls of my own.
