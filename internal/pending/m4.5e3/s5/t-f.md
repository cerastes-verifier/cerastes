# T-F for Part A1 (mutator-tests, session 5; base HEAD 155d4237e9, frozen s4/frozen/m3)

Time of writing: 2026-12-28, phase A. To be run again on the new baseline after J (S15's, M5b's and the C++ library row's new tests).

## Method
- Raw refusals of HEAD's corpus: `W/build/m4.5e3/s4/m3-v0/rej-out` (7,120 files, one per test and mode). Searched for every message
  that A1 lifts or might re-word: "reads memory or names", "reads memory or holds", "question 248", "quantified clause of the callee",
  "trailing argument", "reads no memory", "that reads memory", "M4.5e1e2", "count that reads memory".
- Source scan (so that a row hidden behind an earlier diagnostic, or a positive, is not missed): every `cerastes_forall` in `tests/` and
  `doc/modules/ROOT/examples/` with a trailing argument that is no bare name or literal, or is a file-scope object, split by the kind of
  the parameter it feeds (`mutator-tests/tf_args.py`, output `tf_args.out`).
- Self-test: the expected strings of the refusal cases in `src/viper/selftest*.inc`, by reading. No self-test binary was run.
- `tests/run_contracts` and the doc examples: covered by the source scan; none passes a memory-reading value argument.

## List 1: outcome changes. Exactly F-4, nothing else
| File / case | Today | After |
|---|---|---|
| `tests/memory/negative/forall_reject_argument_reads_memory.c` L15 (`a[0]`) | `rejected cerastes-unsupported_annotation` | retired; new test, expected `permission` L15 |
| `tests/memory/negative/forall_reject_argument_cell_by_name.c` L20 (global `g`, in a `check`) | same | retired; new test, expected `check` L20 |
| self-test `fq_rej_argument_reads_memory` (`selftest_cases31.inc` 1218) | refused "reads memory" | must-fail `permission`, a positive beside it |

The only value arguments in the whole tree that read memory or name `old` are those of the two files above, `forall_reject_old_argument.c`
L16 (`cerastes_old(a[0])`) and `const_stat_struct_reject_quantifier.c` L22 (`P.x`); both stay refused.

## List 2: text only (same tag, same line)
| Row | Why |
|---|---|
| `forall_reject_old_argument.c` L16 | the encoder's shared text is split (approved) |
| `reject_pure_forall_argument_reads_memory.c` L23 | 0062 item 7, stays (approved) |
| `const_stat_struct_reject_quantifier.c` L22 | 1971, stays (approved) |
| `forall_reject_base_loaded.c` L15 (`*pp`, a POINTER argument) | prints the same encoder text; stays refused. It is on the plan's §2 "Stay, text only" list but not in the session's `common.md` list: one list should carry it |

## Watch: rows and cases that A1 must NOT move (each passes through a gate that A1 edits)
The encoder refuses these today under `no_read` / `pointer_argument` and the checker under `in_count_`, the gates a trailing value
argument goes through. If A1 drops a gate wholesale for that argument, they flip.
| Row / case | What |
|---|---|
| `reject_pure_call_in_forall_argument.c` L19 | a `pure` application as the argument |
| `ptr_spec_reject_diff_operands.c` L40 | `q - p` as the argument |
| `ptr_spec_reject_addr_value_positions.c` L24 | `(int)(&p[1] != p)` as the argument |
| `str_reject_strlen_quantifier_count.c` L18 | `2 * cerastes_strlen(s)` as the argument |
| self-test `e2c0_forall_trailing_ptr_diff`, `e2cf_value_subscript_forall_trailing` (`cases43`) | expect "in the count, the offset, the index of an element or a trailing quantifier argument of a contract is not accepted" |
| self-test `fq_rej_old_argument` (`cases31`) | expects "holds `old`": a re-worded checker text for `old` must keep that substring |
| self-test `fql_rej_base_address_taken_pointer` (`cases32`) | expects "reads memory" for a POINTER argument: the checker's text for a pointer argument must keep that substring |

## Shared texts that would become stale (re-word = text changes outside the approved list)
Three encoder texts name "a trailing argument" as a position that reads no memory. After A1 that is no longer true of a trailing argument
in general (the refused form itself stays refused). Re-wording any of them moves raw text of rows outside the text-only list:
- "a call of \"X\" in a position that must read no memory (..., a trailing argument of `cerastes_forall` ...)": 4 files
  (`reject_pure_call_in_{forall_argument,atom_count,element_index}.c`, `ptr_spec_reject_range_forms.c`);
- "a difference of pointers, `p - q` in ... or a trailing argument of a quantifier (a position that reads no memory ...)":
  `ptr_spec_reject_diff_operands.c` (5 rows);
- "the address of an element, `&p[e]`, in ... a trailing argument of a quantifier (...)": `ptr_spec_reject_addr_value_positions.c`.
Recommended: leave all three as they are in A1 (V-0's raw text), or add them to T-F's text list by the orchestrator's decision.

## Not moved by A1
- The stale "`p->a` as the argument ... M4.5e1e2, decision 0063 item 1" (`encode.cpp` about L2627) is printed by NO corpus row and by no
  self-test expectation: re-wording it changes no list. The notes' "a re-wording changes a raw text of the corpus" does not hold at HEAD.
- The 39 rows naming "M4.5e1e2 (continuation) Part E" are about declarations of arrays of structures, not about quantifiers.
- "with a count that reads memory" (range atoms, 1 file, 2 modes) and "an index that reads memory in a contract": atoms and indexes, unchanged.
