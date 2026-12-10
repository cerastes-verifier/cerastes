# M4.5f3 planning input: the survey of fold and unfold synthesis, magic wands and buffers of unknown length (2026-12-08)

Asked for by the owner after the advisor meeting (`internal/questions.md`, "The advisor meeting", items 1, 7 and 10),
before M4.5f3's planning. The synthesis is `internal/notes/references.md` §8; these are the full reports behind it,
kept verbatim. Four were written by read-only Sonnet readers, `cerastes-side.md` by the session that ran the survey.
Nothing was built or run: no artifact, no Docker, no Silicon, no front end. Each claim is tagged [read: source] or
[inferred].

| Report | Sources (paths in the report are relative to these) |
|---|---|
| `abduction.md` | N. Klose and P. Müller, OOPSLA 2026 (PACMPL 10, OOPSLA2, Art. 356, DOI 10.1145/3839488), the authors' copy https://pm.inf.ethz.ch/publications/KloseMueller26.pdf (given by the owner); its artifact, Zenodo 10.5281/zenodo.21293386, version "OOPSLA26-R2-AEC-Final", `biabduction-artifact.tgz` (paths relative to `biabduction-artifact/`) |
| `fusion.md` | J. Lee, N. Klose, S. Lee, P. Müller and H. Oh, SPLASH 2026 Companion (DOI 10.1145/3837729.3840481), the copy in the ETH Research Collection (hdl 20.500.11850/808217); its artifact, Zenodo 10.5281/zenodo.20955382, v1.0.1, `fusion.zip` (paths relative to `fusion/`; it bundles Gobra at `9a386be` with Fusion's `tryfold` code) |
| `frontends.md` | shallow clones of Prusti (`viperproject/prusti-dev` @ 682edd06), Nagini (`marcoeilers/nagini` @ c4679cff), VerCors (`utwente-fmt/vercors` @ b3e46a28); Gobra from the Fusion artifact; the Viper tutorial's chapters on magic wands (https://viper.ethz.ch/tutorial/magic-wands.html, `magic-wands-package.html`, `print.html`), fetched 2026-12-08; the pinned Silicon `third_party/silicon` @ 6b540aa4 (Silver f02e7010) |
| `verifast.md` | the local VeriFast clone `~/Documents/verifast`, branch `generic2` @ 0fb63506 |
| `cerastes-side.md` | the pinned Silicon and Silver, `scripts/lint_viper.py`, `internal/encoding.md`, `src/vir/lower.cpp`, and the Silicon surveys of M4.5f4's and M4.5f5's plannings |

The downloaded papers, archives and clones were kept in the survey session's scratch directory only and are not
committed; fetch them again from the sources above.

## Added by the planning of M4.5f3 (2026-12-10)

The plan is `.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md`; the owner's answers are questions 570 to 579
(`internal/questions.md`, "The planning of M4.5f3"). These reports are what the plan cites; the surveys and the
cold reads are the agents' final messages, verbatim.

| Report | What it is | For |
|---|---|---|
| `ports.md` | the VeriFast originals `reverse.c`, `sum_full.c`, `push_all.c` in full, `list.gh`, the string originals and VeriFast's `string.h` contracts, how `stack.c`, `sum.c`, `popn.c` and `cell.c` were ported, every consumer that names M4.5f3 | M4.5f3 (Part P); S14 (`push_all.c`); M4.6 (section 3) |
| `backend.md` | where sequences, lemmas, wands and the measure row land in `src/`: the types, the `pure` path, the M4.5f3 mentions, the registration table, calls and termination, list loops, **the silent traps** (section 7), past rows' sizes | M4.5f3 |
| `edg.md` | the fork: the registration series, how attribute arguments are parsed, the entry points a declaration parser could use, spec-only models, placements, the native check | M4.5f3 (the fork lane) |
| `spike-seq.md`, `spikes/seq/` | sequences as Viper `Seq[Int]` in emitted form: the getter, `reverse.c`'s loop, `sum_full.c`'s contracts, indexing and slices, an inductive fact as a function, the wrapper prelude | M4.5f3 (S60 starts from these files) |
| `syntax.md`, `spikes/syntax/` | the native and EDG probes of every candidate spelling; the header and the ghost forms the plan builds; today's reader on the ports' shapes | M4.5f3 (P91) |
| `cold-read.md`, `cold-read-2.md` | two fresh agents' attacks on the drafts; each has a header that says what was taken, what is binding and what question 579 superseded | M4.5f3; M5b (the merge's findings in `cold-read-2.md`) |
| `spike-wand.md`, `spikes/wand/` | magic wands for a walk that keeps its list or tree, in cerastes's emitted form on the pinned Silicon | S14 |
| `spike-str.md`, `spikes/str/` | four encodings of a zero-terminated string of unknown length, run | M4.6 |

The 2026-12-08 survey above (`abduction.md`, `fusion.md`, `frontends.md`, `verifast.md`, `cerastes-side.md`) is
S14's and S13's background now; `cerastes-side.md`'s spike list was run (`spike-wand.md`).
