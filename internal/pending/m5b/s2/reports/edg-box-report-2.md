# edg-box, report 2 (early): the old computer stopped answering during pass 1; pass 1 is not done

Marks: [R] run or read this session, [I] inferred.

## What happened [R]
- 19:47:51Z: machine idle, one boot ID (`2231c0ea...`, up since 15:09Z). Unit `m5b-s2-tip2` started (16 jobs; nothing else
  of anyone's on it: no container, no java).
- 19:48:21Z: tip2 build done (`edg-tree.stamp` head `67a4eb8498`; the three binaries differ from tip1's), `config` done.
- 19:51:19Z: last answer (load 14.0, `regen` running).
- About 19:55Z to 20:02Z: `ssh` "No route to host", ping 100 % lost, ARP entry FAILED/INCOMPLETE; the gateway answers.
- [I] It reset and did not come back, hung, or lost power: a plain reboot takes about a minute. It has a history of
  resets (12-22/23, cause unknown). This needs someone at the machine; the owner should be told (power supply or board
  first, by the memory note's rule).

## Consequences
- **Pass 1 has no result.** Only the tip2 build finished. `tip2-vpr` is partial: by the rule, the run is discarded and
  repeated from `regen`. Nothing of pass 1 is to be quoted.
- Report 1's outputs (pin, tip1) were copied here in part: lists, logs, rejection summaries, configs
  (`build/m5b/s2/box/`); the full outputs (Viper, raw texts, listings) are only on that machine.
- **edg-fork-m-2 should not plan its suite run on it.**

## Ready and waiting
- `build/m5b/s2/box/apply-probe.py`: the probe rows as one patch for the lane (env `CERASTES_PROBE=P,Pc,A,I`,
  `CERASTES_EVLOG=<dir>` logging every event and IL attribute entry). **Not yet applied or compiled.**
- `build/m5b/s2/box/bundles/fork-tip2.bundle` (088182e8b1..67a4eb8498), already copied to the machine.

## What I would do
1. If the owner can power-cycle it soon: check `journalctl --list-boots` and the trees (`git status`, `git fsck` of the
   lane), rebuild tip2 and rerun from `regen`, at 8 jobs (lower load), then the rows. About 1.5 h of machine time.
2. If not: clang4 after the two full checks end (early morning), with all three builds (pin, tip1, tip) made again
   there, about 1 h more; or before 20:30Z is no longer possible. This workstation is ruled out by the rules (no
   cerastes build).
