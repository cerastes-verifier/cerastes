# edg-backend, M4.7 session 3, step 1: P94 (d), how a contract on a typedef of a function type sits in the IL

Read first: `$S/briefings/common.md`. Role `edg-backend`: reports `$S/edg-backend-report-<k>.md`, state `$S/edg-backend-state.md`, scratch
`$S/p94d/`. Later steps (Part E's guard in `src/backend/register_attributes.cpp`; then, if this session goes on, Part B's reader) come as messages.
In this step you change no file of `$W` but `$W/internal/il-inventory.md` ("M4.7: function pointers"): one new sub-section, P94 (d).

**Why now.** The fork series `cerastes-fntype` (tip `59c521cb6e`, worktree `.claude/worktrees/m4.7-fork`) lets an attribute registered with the flag
`RAF_TYPEDEF_FUNCTION_TYPE` stand on a typedef of a function type. It is merged into the fork's `cerastes` and pinned later in this session. If the
reader that Part B builds needs anything more from the front end, that must be known **before** the merge.

**Read:** record 0076 items 1, 3, 4, 12 and its table "Facts and the branches taken"; the plan's §2 table P94 row (d) and §5 "Part B"; record
0007 item 6 (`$W/internal/decisions/0007-edg-attribute-registration.md`: the table of positions, parameter levels and result names of a function's
contracts); session 1's P94 report `$W/internal/pending/m4.7/s1/edg-backend-report-1.md` and its probes and readers `$W/internal/pending/m4.7/s1/p94/`;
the fork lane's `$W/internal/pending/m4.7/s1/edg-fork-report-2.md` ("where EDG copies, merges or drops the list"); `$W/internal/pending/m4.7/planning/survey-edg-docs.md`
section 9 (`contracts_of`, `encode_contract`, `interpret_param_ref`); `src/backend/annotation_il.h` and `.cpp`.

**Set up** the second cerastes worktree the plan names: `git -C $W worktree add --detach /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7-edg
d38b89dc`, `third_party/*`, `build/edg` and `build/tools` symlinked to `$W`'s as `$S/tools/mkwt.sh` does; in it an uncommitted probe edit of
`src/backend/register_attributes.cpp`: the flag on `requires` and `ensures` (and nothing else); built against the fork worktree with
`CERASTES_EDG_SRC=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7-fork` (`scripts/bootstrap.sh --build-only`, or cmake
directly; out of tree in `build/override/`; read the fork worktree, never write in it: an auditor and the fork lane use it). `nice -n 19`, `-j 4`: M4.6's
final check runs on this machine. (Its `$W/build/tools` is shared: a build step that would rebuild anything there is a stop.)

**The question (the plan's row (d)).** With `scripts/cerastes-fe.sh --il_display` (the override's) and a small reader over the IL where the display does not say
enough, in C23 and C++20, for `requires` and `ensures`, with and without a named result:
1. Where do the attributes sit (which `tk_routine`, which list, which `al_*` location, in source order?), and what are the parameter levels and the
   result name in the expressions? Does record 0007 item 6's table hold as it stands, so that `interpret_param_ref` and the result reader
   work on a routine type's list without change? Parameters by position: is a later declaration's renaming harmless?
2. **From which spellings of the type is the list reached** by following the typedefs of the *unstripped, declared* type: a parameter, a local, a result, a member, a
   global, an element, declared `T *p`, `T p` (a parameter), `U *p` with `typedef T U;`, `PT p` with `typedef T *PT;`, `T **pp`, `const` anywhere, `typeof(T)`,
   `typeof(p)`, `auto` (C23 and C++), `decltype`, a typedef in a namespace, a using-declaration or using-directive, `extern "C"`, `T` from a
   header included twice; in C++ also `T &`. Say for each: the list is reached; the typedef is gone and the type is a plain routine (then: does anything in the IL
   still say so?); ambiguous. **A spelling that loses the contract silently, where cerastes would read a plain type, is what must be found**: the user wrote a
   `requires`, and the conversion would be proved against the empty contract.
3. A typedef written twice with the same list, and once without its contract (the series refuses it: confirm); two typedefs of one name merged by C++ lookup (a
   using-declaration after a typedef; two using-directives): which one do declarations see, and can the reader tell?
4. A function declared through a contract type (`T f;`, then a definition), a prototype beside a definition, a function whose *parameter* is of type `T` in one
   declaration and `T *` or the plain pointer in another: what each declaration's own type shows.
5. The argument expressions: constants folded at parse time, a parameter of the typedef that is also an entity (does it have an `a_variable`? the existing reader for
   functions maps parameter references how?), `cerastes::old` and the C macro forms (`CERASTES_REQUIRES`, `CERASTES_ENSURES`, `CERASTES_OWNS`, … of
   `include/cerastes.h`) on a typedef, a second typedef's name used inside a contract, two contract types with the same parameter names.
6. What today's cerastes does with each accepted form once the flag is set (`build/override/cerastes verify ... --cerastes_verify_selftest=silicon_timeout`): where is
   the written contract silently ignored? That list is Part B's fence: the flag may only be set in the commit whose reader covers or refuses each.

**The outcomes (the plan's table):** record 0007 item 6's table holds and the contract is read from every spelling → the reader of record 0076 item 1; else the reader
follows the probe where positions are unambiguous; a spelling that loses the contract → it must be refused (say how it can be recognised); ambiguous → STOP. Say
explicitly at the top of the report: **does the reader need anything more from the fork? yes or no, and what.** Time box: 90 minutes. The worktree
`m4.7-edg` stays for the next steps.
