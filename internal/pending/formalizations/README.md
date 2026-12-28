# internal/pending/formalizations: the reports behind the lane MF

The research of 2026-12-27 for `internal/notes/formalizations.md`, kept as written. Each report marks every fact
as read that day, from memory, or inferred, and lists what it did not read. Nothing was built; one probe was run
(report 08).

| File | By | Covers |
|---|---|---|
| `research/01-cerastes-claims.md` | Opus agent, local reading only | what cerastes's records and encoder claim, the complete trusted list, what today's validation cannot show |
| `research/02-c-semantics.md` | Sonnet agent, web and shallow clones | CH2O, CompCert, Cerberus, K, VST, RefinedC, seL4 and others against M4's features |
| `research/03-cpp-semantics.md` | Sonnet agent, web and a BRiCk clone | BRiCk, Ramananandro, CoreC++, Norrish, K; templates, concepts, overload resolution |
| `research/04-viper-pipeline.md` | Sonnet agent, web and Zenodo artifacts | mechanized Viper semantics, back-end and front-end proofs, SMT trust, testing of verifiers |
| `research/05-floats-libraries-assembly.md` | Sonnet agent, web and two clones | FloatLib against Flocq, library specifications, x86-64 models, the ABI, constant time |
| `research/06-rocq-or-lean.md` | the main session, GitHub API | Flocq against FloatLib by what cerastes needs; what exists in Lean 4 |
| `research/07-ramananandro-thesis-holes.md` | the main session, the thesis PDF | what the thesis covers and the holes it states |
| `research/08-edg-lowering-probe.md` | the main session, one probe run | EDG's own lowering of C++ to C as an oracle route and a reference |
| `research/edg-lowering-probe/` | | the probe: `probe.cpp`, EDG's `probe.int.c`, `stub.c` |

**What has changed since they were written. Where a report differs from the note, the note holds.**

- They were written in a folder beside the repository, `/home/matt/Documents/cerastes/formalizations/`, and name
  that path and "the README"; the README is now `internal/notes/formalizations.md`, and that folder is the clone
  of the repository `cerastes-verifier/formalizations`.
- Reports 01 to 05 predate every decision of the owner: they speak of a private folder that may hold anything,
  weigh Rocq, and rank work for the wide reading (validating cerastes's own IR and encoder), which is parked.
- Reports 06 and 08 use licence classes [port] and [ideas]. The owner then chose BSL-1.0 or Apache-2.0 WITH
  LLVM-exception for every file, so nothing is ported: both classes are [read] in the note.
- Report 03's coverage matrix has Ramananandro as "Y" for virtual functions and "?" for `new` and for temporaries;
  report 07 read the thesis and corrects both.
