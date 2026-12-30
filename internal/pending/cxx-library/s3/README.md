# The C++ library row, session 3 (2026-12-29/30): what was kept

- `reports/`: every agent's and advisor's report, and `orchestrator-state.md`, the session's log in time order. Counsel's calls 4 and 5 were handed back in text alone; the log has their findings.
- `briefings/`: what each agent was told.
- `audit-*/`: the auditors' programs, without the thousands of generated ones (`audit-RS/nest`, `fz*`: the generators are there). Verdicts: the report of the same name.
- `edg-layout/`: the front end's two layout bugs, a program each (record 0083 item 7 (f)); our pin's stock `cpfe` shows both; not tried on upstream's main.
- `orch/`: the orchestrator's programs: `a1` (question 2160 in `main`), `c3`, `c4` and `c5` (what counsel's calls 3 to 5 asked to try; `c4/z_*` need `audit-RX4/fx` as a system directory: `audit-RX4/patch.py`).
- `tools/`: `stopours.sh` (**the only way to stop a process**; it finds its worktree from where it lies), `static.sh` (the static stages side by side), `cut2.sh`, `cut3.sh`, `remsg.sh`, `land.sh` (a commit cut from patches and a list of paths, then landed), `mkwt.sh` (a scratch worktree with a frozen build), `scan.py` (every C++ run of the tests against its expectation, without the prover), `proof.sh`, `cmpvpr.py`, `rejtexts.py`, `fetexts.py`, `cmptexts2.py` (the whole-tree proof). Their paths name this session's directory: change `W` and `S`.
- `values/`: what made the rows of `scripts/stdlib_values.txt`.
