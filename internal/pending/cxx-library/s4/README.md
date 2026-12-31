# The C++ library row, session 4 (2026-12-30): what was kept

- `reports/`: every agent's report, the audits', counsel's two, and `orchestrator-state.md`, the session's log in time order.
- `briefings/`: what each agent was told. `edg-backend-B-2.md` point 1 is wrong in one sentence (a line in a skipped group stays refused).
- `audit-C/`, `audit-C2/`: `--compiler=`; stand-in compilers and the programs behind them (`fw`, `fwplain`, `last`: framework directories). `audit-C2/gen.py` with `cases.tsv` makes the 12,921 cases; they are not kept.
- `audit-B/`, `audit-B2/`: the build's check. `audit-B/w`, `g`, `audit-B2/r`, `w2`: programs that verified while the build that the line should stop compiled; `audit-B/b/e4.cpp`, `e8.cpp`: the template case that M5 owes (`internal/notes/m5.md`); `fuzz*.py`: the generators (what they made is not kept). `audit-B2/t/nul_byte.cpp` was called `nul.cpp`, a reserved name on Windows; `t.b2.txt` has the old name.
- `counsel-2/`: the macOS switch of `std::random_device`, tried on Linux (`p/rdapple.cpp`), and `max_size()` (14 ways that do not reach a verified value).
- `il-analyst-1/`: how the list of switches was measured: `cand.py`, `screen.py`, `measure.py`, `line.py`; `switches.tsv` (379 rows, a name and library), `options.tsv` (compiler options). The next library version is measured by these.
- `edg-backend-B/`: the 47 programs that try to use the exemption for something else (all refused), and those of rule (ii).
- `tools/`: as in `../s3/tools`, and `landwt.sh` (a reusable tree for a candidate's checks), `cutc.sh`, `cutb.sh` (a commit cut from a list of paths through an index of its own), `checkc.sh`, `checkb.sh` (a commit's checks side by side, 200 s without the self-test pool). They name this session's directory: change `S` first.
