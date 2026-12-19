# Audit M0 (M4.6 session 7): the pre-code read of Part M (record 0075 item 17), 40 minutes

You are the soundness-auditor, read-only. **Never call the advisor tool.** Time box: 40 minutes from your start
(`date -u`); report at the box whatever the state. **Machine share: 3 verifier runs** (Silicon on hand-written Viper:
`. /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/env.sh` gives `SILICON_JAR`, `Z3_EXE`,
`CERASTES_JAVA`; run under `setsid timeout 300`; stop every process you start; after a timed-out run kill its process
group and check `ps` for its `z3`/`java`). Write your report to a scratch file of yours and hand back its path, the
verdict (PASS, or BLOCKING with the list) and the blocking list; the orchestrator saves it.

**What a wrong verdict would mean here.** A program reported as verified that is wrong in some real execution is the
worst outcome this project has. Part M makes `main(int argc, char **argv)` the program's entry. Record 0075 item 17
(`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/internal/decisions/0075-chars-and-strings.md`,
about lines 715 to 747) says the entry's trusted `program_start` gives `0 <= argc`, a read share of `argv[0 .. argc]`,
`argv[argc] == NULL`, each `argv[i]` below `argc` non-null and well formed, and introduces an uninterpreted
`ARGV_LIVE(b: Block): Bool` (no axiom), stated of each `argv[k]`'s block by one `program_start` row, and a disjunct
`|| ARGV_LIVE(block_of(t))` in the liveness row of a pointer. The record asks that its soundness argument and the lint
rows that pin `ARGV_LIVE` be read by an auditor **before any code is written**. That is this audit. C23 5.1.2.3.2 (2)
is the source of every fact (the standard's text: `argc` nonnegative; `argv[argc]` a null pointer; if `argc > 0`,
`argv[0] .. argv[argc-1]` point to strings; the parameters and the strings are modifiable by the program; the strings
retain their last-stored values between startup and termination).

**Materials** (W = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, S = `$W/build/m4.6/s7`):
- record 0075 item 17 (above) and item 8 (literal blocks' shares, about line 218: `write / (L + 1)` each);
- S61 (e)'s five fixtures: `$W/internal/pending/m4.6/s1/s61/fixtures/s61_e_*.vpr` (the spike's text of every row;
  `s61_e_main_argvlive.vpr` verifies; the others are twins);
- `$S/design-m-vir.md` (the lowering: `program_start`'s rows, every site of the use row, every consumer of a
  pointer's liveness, every print site of `ARGV_LIVE`, the backstop) and its probes `$S/il-analyst-m/p1`, `p2`, `p3`;
- `$S/design-m-encoder.md` (which `main` declarations are the entry; the refusals; the pins' predicted outcomes);
- `$S/design-m-lint.md` (the lint rules that pin `ARGV_LIVE` and the argument rows);
- `$S/m0-decisions.md` (the orchestrator's choices among the designs' options);
- the code at the branch tip, unedited: `$S/base-wt/` (a detached worktree of `506c145d`: `src/vir/lower.cpp`,
  `src/vir/check.cpp`, `src/backend/encode.cpp`, `scripts/lint_viper.py`). Do not read `$W/scripts/lint_viper.py`:
  another agent is editing it.

**Questions** (attack each; a finding is a concrete program or Viper text, with the run that shows it):
1. Item 17's soundness argument as written, and as the designs build it: can `ARGV_LIVE(block_of(t))` be proved for a
   `t` whose block a real execution could have ended (a freed heap block, a dead local, a block equal to an argument
   string's only in a branch, a pointer stored and reloaded, an offset pointer, `argv` itself), or anywhere but the
   entry's body?
2. The wide disjunct (`m0-decisions.md` 1): every consumer of "this pointer's block is live" (`design-m-vir.md` 3):
   does any rule conclude more than liveness from the use row passing (a read, a store, a `free`, a call that lends or
   takes an atom, a string atom, a comparison)?
3. `program_start`'s rows: anything beyond C23 5.1.2.3.2 (2)? Vacuity: can the rows be contradictory (with globals,
   with literals at `write / (L + 1)` beside `argv`'s group at `write / 2`: `design-m-vir.md` 3.6), so that
   everything after the call verifies? Is the read share (not write) right for the array? Can any program write
   `argv[i]`, free `argv`, or write a string?
4. The synthetic `requires_` clause and the backstop (`m0-decisions.md` 3, `design-m-vir.md` 5): can a user's
   contract reach the entry through it; can the clause be printed as an assumption anywhere?
5. The lint design: does each rule positively identify its rows; can hand-written Viper state `ARGV_LIVE` (another
   method's `ensures`, an axiom in any domain, a second declaration, a loop invariant, a function body, a `requires`),
   or print the disjunct in a program without the entry, or move a row, and pass the designed rules?
6. The entry forms and refusals (`design-m-encoder.md` 1 and 2): is any accepted form not the entry C means (a C++
   `main` in a namespace, a `static`, a K&R definition, a typedef that changes a type)?
Report: the verdict, each blocking item (a wrong verdict possible) with its program or Viper and run, each should-fix
(fail closed but wrong), each note; what you did not get to.
