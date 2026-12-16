# il-analyst-s61 state (M4.6 session 1, spikes S61)

Updated 2026-12-15 ~18:15 New York (23:15 UTC).

Tools: build/m4.6/s1/s61/run.sh (Silicon, one at a time, logs runs.log, pinned tools of the MAIN checkout; command copied from
src/driver/silicon.cpp), emit.sh (worktree build/cerastes with the silicon_timeout hook: today's emitted Viper, no Silicon).
Generators (python): s61/lib.py gen_a.py gen_a2.py gen_b.py gen_c.py gen_c2.py gen_d.py gen_e.py -> s61/fixtures/*.vpr.
Scratch/diagnostic .vpr under s61/scratch/, emitted samples under s61/emit (old build) and s61/emit2 (today's build).

DONE: (a) all fixtures verify / twins fail as expected (runs.log). (b) chain 13/16/64/256 bytes, overlap, write, table, index.
(c) memcpy, memset, strcpy verify; the helper function and the two lemmas (equal_all, differ) verify (7 s each) only when the
recursive lemma call lends HALF the amounts (amt/2); the iff lemma and the full-amount form hang. memcmp with lemma calls:
> 200 s (a long 590 s run was started: scratch/memcmp_long.log).
IN PROGRESS: (c) memcmp/strcmp: second form with the loop invariant be(0,n) == be(i,n) (gen_c2.py memcmp_inv; strcmp_inv still to write);
then callers of (c) (test() of ports.md, strlen after strcpy, memset c range cases already symbolic).
TODO: run (d) gen_d.py fixtures, (e) gen_e.py fixtures (check the liveness row at the load of argv[i]); highbyte literal (>=128) for (b);
str_fz per field text (str_fz and str_fz_uchar); final timing table (repeat runs); str_fz.vpr alone; report build/m4.6/s1/il-analyst-s61-report-1.md.
Processes: memcmp_long run (pid listed by ps); stop before handing back.

FINAL (2026-12-15): all five spikes done; report written to build/m4.6/s1/il-analyst-s61-report-1.md; fixtures in s61/fixtures (72 .vpr, expect lines patched,
Silicon outputs in s61/out); no process left running. (e) is OUTSIDE THE TABLE (load row): reported. Nothing else pending.
