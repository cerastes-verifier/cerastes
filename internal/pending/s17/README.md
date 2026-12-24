# S17: what is kept here (2026-12-24)

- `step0.md`, `step0/`: what g++ 16.1.0 and 16.0.1 do, before any code; `proto.h` is the prototype, not the header that was built.
- `viper-proof.txt`: the Viper of the suite with the old and the new header, 15,534 files identical.
- `part-c/`: the evidence on the final header: `results.txt` (the numbers of the record and the page) and the scripts of the first round.
- `advisor-report-1.md`, `-2.md`; `audit-report-1.md`, `-2.md` (the audit and its re-read). `audit/`: the programs behind the first report's findings that the record or a test uses. The reports name more (`audit/p/`, `audit/q/`,
  `audit/mix/`): those were scratch and are not kept; the pins among them became tests in `tests/run_contracts/`.
- `expect-corrections.txt`: the new tests whose first `expect:` lines the verifier did not confirm, corrected before they were committed.
- `gcc-client-check-ice.cpp`, `client-check.txt`: a crash of GCC 16 with `-fcontracts-client-check=pre`, and how many of our programs meet it. Not filed.
