# il-analyst-d report 1 (M4.7 s4): S2 and S3 of Audit P1

**Outcome: both done in `s4/side722`; nothing written in $W outside $S.** [R] No change in `src/vir`: D5's lowering passes as it is.
S2 [R]: 17 cases `fnptr_node_*` in `src/viper/selftest_cases81.inc` (plain type, contract type, `owning` payload, `calloc`'d node; twins: untested call, `check false` after the call and after the `unfold`; plus one unwritten callback).
S2 [R]: self-test 4988 lowering / 1515 rejection, 0 problems; the 9942 earlier files byte-identical (34 added); Silicon 17 passed, 0 failed (`il-analyst-d/sil-2.log`); lint 17 files clean; `format.sh --check` 145 files conform.
S2 [R]: text check `sel_node_body_silent` (every `.v_fn_` of a `PL_` body stands inside `acc(loc(..)..)`, and there is one); a temporary mutation made it fire both ways, then was removed.
S2 [R]: `selftest_cases80.inc` also changed: `FnSel::type` split into `shell` and `routines` (and `sel_int_contract` out of `sel_int_type`), because a node predicate must precede K's two functions.
S3 [R]: `internal/il-inventory.md`, last entry: now a table of all forms with `il_def.h` lines, probe lines and the programs' text (`p3.c`/`p4.cpp` taken in), re-run by me (`il-analyst-d/p/`); the earlier statements hold.
For the lint owner: the 17 emitted files (`il-analyst-d/sil/fnptr_node_*.vpr`) can serve as the node fixture that `scripts/testdata` lacks (audit S2); not added by me.
Not run: any test under `tests/`, lint mutants. First Silicon run failed 3 zeroed cases: my program leaked a list tail (the leak row was right); fixed, rerun 17/17. No process of mine is left.
