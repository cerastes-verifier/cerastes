# edg-backend-c state (S14 session 1)

## Done
- Report 1: unwand.py, cmpspike.py, encoding Part K patch. Report 2: undepth.py + undepth_test.py, Part C end to end, encoding-depth.patch.

## Open
- undepth.py over il-analyst-v-c's whole regeneration (not there yet): deeper = il-analyst-l-c/regen-k1.

## Files changed in $W
- none. Processes: none.

## Question 1417 (ghost `w_r_<n>`), done 2026-12-25 02:2xZ
- unwand.py, undepth.py know the flag; encoding-partk.patch (and -partc-on-partk) say it. Tested with a STAND-IN: the planning files of the old form given the flag by `unwand_test.with_flag`; il-analyst-l-c's build and the rows in
  part-k-rows.md did not exist yet.
- **A fresh instance:** run `tools/unwand.py` and `tools/undepth.py` on the encoder's real output with the flag (unwand_test.py takes it as is: with_flag copies a file that has `w_r`); if the guard's or the lines' text differs from
  `var w_r_N: Bool` / `w_r_N := false` / `w_r_N := true` / `if (w_r_N && (perm(...) > none)) {`, the tools will report it. undepth on his whole regeneration (deeper = il-analyst-l-c/regen-k1) is still open.
