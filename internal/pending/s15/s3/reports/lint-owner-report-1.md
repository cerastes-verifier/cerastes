# lint-owner report 1 (S15 session 3): GL4's F1. Claims [R] unless marked

**F1 is final** (on `fceea164a0`): the four files may go in their own commit. Proof done (below).
- `scripts/lint_viper.py` 440092e4aa415a7f32b5e742c7f0639549871d5d718591c30074128d4eabb9eb: `lint_facts_row_untagged_lengths`, called from `lint_witness_needs` when the file has no read-only tag.
- `scripts/lint_mutate.py` e03ba10eef3c964377d911e8265793821cff726643031a80aa50a58deaf79eca: class `ro-st-facts-entry-lost` (in `RO_ST_CLASSES`, now 31).
- `scripts/test_lint_viper.py` ffe86b45c90299702cfb2fd881eb896b8ee63250b8ec0ac718c495744b495885: `AuditGL4Tests` (3); the append conflict resolved (main's `PureFramingReaderTests` first).
- `scripts/test_lint_mutate.py` fd1d1423cdecb813587a2644e395b3ef56fc064c115f40f809b6b41fb69ea9ba: one test in `RoStClassTests`, the class count.

The rule accepts, in an untagged file with a structure allocation: a global whose facts-row member lengths are not all 1 only if its witness entry names a type with an `alloc_` in the file. Else refused.
Fails without the fix (on `fceea164a0`'s lint): `AuditGL4Tests` 6 failures + 1 error; the mutator test 2 failures. The case: `M.in.b` given 3 elements in every `program_start` row, entry dropped or undeclared: old lint 0 reports, new exactly 1.
The auditor's shape reproduced on the new base (main's changes do not close it).

## Both whole suites, once, on the final files (sha256 unchanged after)
- `test_lint_viper.py`: ended 14:39Z, 48 shards, 260 classes, 3305 tests, every shard `OK`, `DONE all rc 0`; no `FAIL`/`ERROR` line in any log (`lint-owner/tlv/`, e.g. 47.log "Ran 67 tests in 80.631s / OK").
- `test_lint_mutate.py`: ended 15:07Z, 24 shards, 47 classes, 208 tests, every shard `OK`, `DONE all rc 0` (`lint-owner/tlm/`, e.g. 07.log "Ran 8 tests in 169.630s / OK").

## Proof
`lint_viper.py -j 6 base/vpr base/st` (baseline of `fceea164a0`, ended 15:29Z, `lint-owner/proof-base.txt`): 23,600 files (17,909 regenerated + 5,691 self-test), **0 reports on any file**; the one line is the directory notice for `base/st` ("no MANIFEST"), so rc=1. `lint_viper.py` unchanged since (sha above).

Counsel calls: none.
