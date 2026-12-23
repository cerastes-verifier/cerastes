# Audit G1 (M4.7 session 4): the marked edges by what a contract grants, 40 minutes

You are the soundness-auditor (read-only; never call the `advisor` tool). Rules: `$S/briefings/common.md` (`W=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7`, `S=$W/build/m4.7/s4`; rule 3: every verifier run through `$S/tools/memrun`, yours at most 2 at a time, at most three `static` locals a program). Probes under `$S/audit-g/`, report `$S/auditor-report-6.md` (findings as they land; hand back its path, the verdict, the blocking and should-fix lists).

**What is new.** Record 0076 item 8 ("What such a function or type can call goes by what its contract grants", in `$W`; the rule in short: `$S/briefings/grants.md`, G1 to G5). A refusal (`function_pointer_recursion`) that went by a signature now goes by the contract's atoms. **It accepts programs that were refused: what is at stake is termination** (a program that never returns, reported verified), and nothing else if G5 holds (the `static` locals' atoms do not change). Reports: `$S/edg-backend-c-report-3.md`, the re-read that asked for it `$S/auditor-report-4.md` (S1 and its notes). Item 8's stated limit stays: a pointer handed over in an
earlier call (`set_hook(cb); … fire();`), and a foreign function that calls this unit by name.

**Attack, each with a program that recurses through one call and is accepted:**
1. A cell that the callee can read though no atom of its `requires` shows it: an atom under a guard, `old`, a range, a marker (`must_init`, `ref_to_uninit`, `uninit`), `owning(n)`, `owns_block`, an `owning` member of an owned structure and its nodes (lists; a node's callback), a string beside it, a parameter by value with a pointer to the cell, a `restrict` parameter, a global by name, by address, through a pointer global; an atom reached through two loads; a contract type nested in a contract; an atom that names an object by another type (a structure's first member).
2. What a function can be handed by what it calls (G2): two and three types deep; the K2 that returns a structure or a pointer to one with an `ensures(r, owns(*r))`; a K2 whose `ensures` gives more than its `requires`; the fixed point ends.
3. What it hands back (G3): is the caller's own call through the result always marked itself, also when it stores the result in a cell and calls later, in another function?
4. A declared-only function without any contract, and a plain type: "gives nothing": is it so for one whose parameter is a K itself, a `K **`, a structure by value?
5. The fallback (G4): an atom the reader cannot type: is the old walk really taken?
6. G5: byte-identical Viper where both versions encode (`$S/frozen/p1`, `g1`; the snapshot before is `refs/tmp/m4.7-s4-p2`).
Correct programs: a table of operations with siblings, a visitor over a structure that holds its own visitor, an allocator interface.

**The object:** `git diff refs/tmp/m4.7-s4-p2 refs/tmp/m4.7-s4-g1`; worktree `$S/g1-wt`, frozen binaries `$S/frozen/g1/` (ready when its README exists; `. $S/g1-wt/build/env.sh`).
