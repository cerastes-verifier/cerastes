# edg-backend-5, report 1: the second fix round of Part H2 (R1, R2, R3 of Re-read H2-R), 2026-12-27

S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1`. [R] = read or run this session; [I] = inferred. Counsel calls: none.

## Outcome

R1, R2 and R3 are built. Frozen: `S/frozen/h2d` (README last). Patch: `S/edg-backend-5/h2-final.patch`, all of Part H2 against `refs/tmp/s18-s1-c1` (`diagnostics.{h,cpp}`, `encode.cpp`, `il_query.{h,cpp}`, `encoding.md`, `il-inventory.md`); [R] `git apply --check` passes on the worktree.

- **R1.** New `header_declarations()`: every routine of the IL that a user header declares (used or not) and every contract type that one declares is judged, contract or not. `signature()` no longer returns for lack of an annotation when a header declares the function.
- **R2.** The same path runs `added_noreturn` with or without a contract.
- **R3.** One text: "this file says that `f` never returns, and the header that declares `f` ("h", line n) does not say so: other files read the header and not this declaration, so write it in the header".
- By-value report for a function whose header declaration has no annotation now says "the declaration of `f`", not "the contract of `f`".

## The other early returns on "no annotation"

| Place | Verdict |
|---|---|
| `signature()`, by-value and `noreturn` | changed (above) |
| `signature()`, `completed_signature` (lengths) | kept annotation-only: without one the header gives no clause that reads a parameter (`noreturn` is `ensures false`). Also, record item 27's "with a contract or without" stands in the by-value and `noreturn` bullets only |
| `marker()`, `cover_atom` (only a header's text) | right: what the `.c` file writes is its own contract (item 29) |
| roots = `private_name_contracts_` (leaves out bodied internal functions and `main`) | their contracts stay out (item 8's kinds); their types are now read by `header_declarations` |
| `enter()` (only `pure` / `predicate`) | right: any other call in a contract is refused |

Meaning without an annotation: `noreturn` (both rules); a library name (the meaning is vlibc's, a protected text; the header's declaration is walked anyway); `main` (walked anyway); `inline` (the body stands in the header and is compiled per file); `ensures false` by name comes only from protected files. [I] C++ `noexcept`: a mismatch is a front-end error (#536) and cerastes reads nothing from it for a caller.

## Newly refused against h2c [R, `S/edg-backend-5/probe/h2r.{h2c,new}.txt`, 221 files]

17 files, none newly accepted: `bn_big/b`, `bn_bool`, `bn_long`, `bnx_cpp`, `bnx_gnu`, `bnx_nest`, `nr_nocontract/b` as asked, and four the audit's list did not ask for:
- **`bo_own/{a,b}`** (the audit lists it as accepted), `bo_wrap/a`, `bv_none/a`: a header declares a function that passes the structure by value, each `.c` file writing its own contract or none. Item 27's "with a contract or without" requires the refusal.
- `nr_static/b`: `static _Noreturn` over a header's `static inline` body (Silicon failed it before).

## Not built: for your decision (not a hole today [I])

A function type that only a header's **global, structure member or plain typedef** holds, reached by no header function or contract type, is not read: item 27 does not list it. [R] `probe/glob`, `probe/member`: the file that defines the global is accepted (`member/a`), the other file is refused by M8 ("a global variable defined in another translation unit"). A pointer value otherwise crosses files only through a parameter or result, which are read, or through a function that the other `.c` file declares itself (item 29). The session that lifts that M8 limit owes this check; `encoding.md` says it is not read.

## Checks [R]

- Audit probes: all of R1's five and `nr_nocontract/b`, `nr_definer/a` refused; his accepted list otherwise still accepted (but `bo_own`, above).
- `drafts.py`: 111 of 111 runs. `corpus.py` (278 runs): as before (question 1730's 2 flips; `system_route_rejected.c` without a baseline text).
- All 214 test and example files with a quoted include (370 runs): every message identical to `frozen/h2c`. No test adds `-I`.
- Grep: no `noreturn` in any of those files or in a header; no verified or `error` test is newly refused. No STOP.
- `--selftest` 1460 passed; `format.sh --check` clean; build without warnings.
- **Not run:** Silicon (the round only adds refusals), regeneration, `run_tests.py`, `check.sh`, lint, costs, mutants.
- Seen, not mine: the untracked doc examples `verifying/structure_in_private_header.c` and `structure_in_c_file_rejected.c` include `tests/memory/headers/own_text_structure_private*.h`; at my run they gave "cannot open source file" (the same on h2c): check the headers are copied in.

No process of mine is left.
