# Spikes of S18's planning (2026-12-25)

Run from the planning session on the owner's word (question 1700: two Silicon runs at a time), with S14's finished build
(`.claude/worktrees/s14/build/cerastes`, sources `813b96edfc`), each through a memory-limited scope
(`systemd-run --user --scope --slice=cerastes-s18plan.slice -p MemoryMax=10G`), `cerastes verify <file> --timeout=240`.
The `.out` files hold each run's output and exit status. The kept Viper and the IL listing were not copied.

| Program | Result | What it shows |
|---|---|---|
| `p1/a.c`, `p1/b.c` (with `h.h`, `g.h`) | both `verified` | question 842's hole: `h.h`'s contract `r == N` reads 3 in `a.c` (`#define N 3`) and 4 in `b.c` |
| `p1/a.c` under `scripts/cerastes-fe.sh --c23 --il_display` | `h.h`'s only child file is `<cerastes.h>` | the front end records no guarded second include (`h.h` includes `g.h`, which `a.c` included before): an include that differs per file cannot be read from the IL's file tree; six macro invocation records are present |
| `p2/root_freed.c` | `verified` | no twin of question 1210 for a node variable that is freed where the flag is false |
| `p2/root_freed_mended.c` | `verified` | its control |
| `p3/p2_unassigned_root.c` | `verified` | the same for a node variable that is assigned only under the flag (the Fable read's probe P2) |
| `p3/p4_written_fold.c` | `verified` | what answer (b) to 1210 costs: a written `CERASTES_FOLD` of the link's node behind a read under a flag relies on today's unconditional opening (the Fable read's probe P4) |
| `p3/p3a_comma.c`, `p3/p3b_decl.c` | one `overflow` error each, at the planner's own `return v + have;` | no `permission` error today for a flag written or declared in the same statement (the Fable read's probe P3; the overflow is a slip of the probe, not of the form) |
