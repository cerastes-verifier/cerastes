# edg-backend report 1 (S18 session 2, Step 0), written 2026-12-27T21:06:40Z

Outcome: steps 1 and 2 done; the baseline (step 3) is running detached, not finished.

1. Build of 7069d73016 in W: rc 0, 16 ninja steps, 89 s, no line with "warning" [R: edg-backend/step1.log]. Frozen S/frozen/w0 (cerastes, cerastes-fe, cerastes-vir-selftest, SHA256SUMS, env.sh, README).
2. Watchdog: pid 1309920 (nohup setsid, 50400 s, started 20:59:42Z; log S/tools/watchdog.log). A prover is ours when [R: tools/watchdog.sh under_w]:
     case "$args" in *"$W/"*) return 0;; esac
     cwd=$(readlink "/proc/$1/cwd"); case "$cwd" in "$W"|"$W"/*) return 0;; esac
   --list showed every running prover as "other" (cwd /tmp/cerastes-silicon-*, other sessions). No prover of ours was running at either --list: the OURS branch is read, not observed.
3. Baseline (frozen S/base-wt, S/frozen/base):
   - VIR self-test: "5867 lowering cases written to S/base/st, 1841 rejection cases checked, 0 problems" [R: base-logs/st.log]; equals the floors.
   - Regeneration, rejections, raw texts: running as S/edg-backend/base-rest.sh, pid and process group 1490479. Logs S/base-logs/{regen,rejections,rejtexts}.log, step results S/base/steps.txt; finished when it ends with ALL. 1976 regeneration files at 21:06Z; at that rate the regeneration ends about 21:40Z [I]. Rejections not timed.
   - Change of method: load was 45 when tools/baseline.sh reached the regeneration at -j 8, so about 2 min in I stopped my own process group (1316526) and continued with the same three commands at -j 4 (verifier jobs still 2) from base-rest.sh. Partial S/base/vpr removed first; no process of the stopped run remained. Load then 31-34.
Counsel calls: none. Sources changed: none. tools/: no leftover path found in the scripts.
