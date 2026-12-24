# edg-backend report 2 (S12 session 1), 2026-12-23
- `internal/encoding.md`: 27 insertions, 5 deletions [R: `git diff --stat internal/`]; source: 0038 "Amended by S12". Not committed.
- Returns (370): a new paragraph on the landing with the shape once. Scope-exit row (405), carry trigger (442), Jumps (463), D7 (2399): pointers.
- Lint's loop rule (2400): the `return`-tail exception gone; 9a (1) to (5) in one sentence group (`lint_return_landings`, `scripts/lint_viper.py:23005` [R]).
- The example at 1541 has no loop and stays true: unchanged.
- Box, `uptime; free -g; docker ps` only, about 16:58Z [R]: load 2.83 (1 min), 45.49 (5), 158.90 (15): a heavy run ended some minutes ago.
- 240 of 251 GB available, swap 4 of 43 GB used. Containers: `m5b-check` (up 2 h, M5b's), `runner`, `cerastes-vlibc-shim`, `-shim-ref`, `fedora`.
- No EDG suite container. Whether `m5b-check` is idle or between stages I did not look [not run]: ask M5b or look again before our check starts.
