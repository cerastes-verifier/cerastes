# T8 report 2: chain pair added, passes on r5; the right one fails on r4 (exit 3, both modes)

`tests/memory/loop_atom_read_chain.c`, `negative/loop_atom_read_chain_freed.c` (permission @L34): d07_glob_ok made smaller, and its freed form.

| program | base (c23, body) | r4 | r5 |
|---|---|---|---|
| `chain` | verified | **exit 3** | verified |
| `chain_freed` | exit 3 | exit 3 | one error at the clause |

r5 here through the harness, both modes: 12 passed; `chain` 111 s for both modes, so normal tier. r4 there: both modes exit 3. base and r4 of `chain_freed`: lane, c23.
`--check-headers` 16737 ok; `git add -N` done; contracts sweep L1, L2: same at -O0 and -O2. list.txt: 109 files. No counsel.
