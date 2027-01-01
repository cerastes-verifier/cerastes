# S10 session 1 in more detail

## Mythos spawns (`security-evaluator`, `claude-mythos-5-2`; the checks at every hand-back passed: the model ID it names, every assistant message of its transcript, no line of a switch, the frozen build's sums, only its own directories)
| Spawn | Area | Tokens | Messages | Peak context | Resumed |
|---|---|---|---|---|---|
| (smoke test, not counted) | | 13,114 | 7 | 13k | once, for its second half |
| 1 | A1 | 369,101 | 198 | 366k | no |
| 2 | A2 | 286,484 | 180 | 284k | once: it had stopped at 245k of its 300k |
| 3 | A3 | 319,987 | 183 | 317k | no |
| 4 | A4 | 288,325 | 202 | 286k | no |
| 5 | A6 | 349,333 | 248 | 349k | by its own background runs |
| 6 | A5 | 265,368 | 141 | 263k | once: it had stopped at 225k |
| 7 | R1 (reserve) | 369,123 | 200 | 366k | no |
| 8 | R2 (reserve) | 289,182 | 125 | 286k | no |

## The other agents (tokens)
Sonnet: edg-backend 184,065; test-mutator "bench" 205,438 and "corpus" 309,455; il-analyst 304,564 (A1 to A3) and 282,889 (common, A4 to A6). Opus, the confirmations (`soundness-auditor`, `model: opus`): corpus 271,565; A1 158,142; A2 266,520; A3 278,046; A4 248,082; A5 256,158;
A6 316,138; R1 200,282; R2 213,810 and 225,063. Opus, `counsel`: 234,564 (the reserves) and 254,327 (the fix list). No agent made a counsel call of its own. Fable: none.

## Who found what (18 bug files)
The evaluators: 0005, 0007, 0008, 0009, 0011, 0013, 0014, 0015, 0016 (the list), 0017. The corpus lane: 0001, 0003, 0004. The confirming auditors: 0002, 0006, 0010, 0012, 0016 (the structure copy), 0018, and the deployment target in 0007.

## Deviations
1. The session ran on the owner's Mac (macOS 27.2, M4 Max), where he started it, not on the workstation that the plan names. So: no memory-limited slice, no `flock`, no `/proc`: `memrun`, `stopours.sh` and `watchdog.sh` were ported (`tools/`), a run had 6 GB and the session 9 runs. The plan's limits for the time of the full check did not apply: it had ended, green.
2. `main` was merged in place of `m4.8` (the same two commits, documents only; this clone has no `m4.8`).
3. The smoke test's model half ran before the build, its version half after it, in one instance. Dossiers, bench and corpus began beside the build.
4. CH2O was cloned from its public repository at the lane's commit `1afb3f6`; it is not on this Mac. Safe C's `holes/` has 400 files at today's commit, not 605.
5. The bench's control c2 expected `lifetime` for a read after `free`, as the plan says; the tool's `permission` is what the page promises (`error-messages.adoc` 1006). The control was corrected and a seventh added.
6. The frozen build is a second CMake build of a `git archive` with every tool path inside itself (a plain copy would have read the live tree); four smoke programs give the same Viper as bootstrap's build, and A6's auditor ran the macOS findings on both.
7. `scripts/bootstrap.sh` stops on a Mac with `/usr/local/include`; a shim on PATH took that directory out of the scraped lists (`tools/scrape-shim`). It is on the fix list.
8. A4 and A6 were opened before A1 handed back; A2 and A5 were resumed once each to use the context they had left (no new spawn). The confirmations did both steps in one turn, the verdicts written before the causes were opened; the corpus round was resumed as the plan says. R2's seven claims went to two auditors. Several auditors ran 70 to 140 programs where I had asked for 25 to 40.
9. Bugs 0002, 0012, 0016 (its first half) and 0018 were found by an auditor; their second reader is the orchestrator's own run (each has a witness from a run).
10. Bug 0003 has a file although it is a wrong message: one cause with 0001 and 0002.

## Cleanup
This Mac: no container created that is left (the `--msan` runs and an auditor's compilers used `docker run --rm`), no process left; zombies 6 before and 6 after, all older than the session (November and 23 December). `build/s10` 4.9 GB before, 0.45 GB after: kept are the frozen build (425 MB: the macOS bugs need this host) and the session's small text files.
One agent was denied an `rm -rf` of its test binaries; nothing was done in its place: `build/s10/confirm/R1/nat` (7 MB) is left for the owner (`owner-cleanup.sh`). clang4: one `uptime; free` over ssh, nothing started there. The workstation was not reached.
