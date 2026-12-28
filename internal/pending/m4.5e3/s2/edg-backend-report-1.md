# edg-backend report 1 (briefing 1): tools, build, box lane, baseline, trial merges, reading

W = the worktree m4.5e3; S = W/build/m4.5e3/s2.

- **Tools** `S/tools/` (README). Differences from session 1: `mkwt.sh`/`mklive.sh` no longer take `build.lock` (separate build trees); `boxcheck-alone.sh` has no `rest`
  step; **the watchdog was wrong and is fixed (see report 2, "Incident")**.
- **W/build** rebuilt at HEAD (`git diff c8a2f7b72d -- src scripts tests third_party` empty), `-Werror` ok.
- **Box** `S/BOX-READY` 12:49Z: lane `~/cerastes-e3/base` at fbbfcbde7d, container `e3-check` (`--init`, 160g), full bootstrap exit 0. Others' containers untouched.
- **Baseline** `S/base/` complete (13:55Z): self-test 5691/1796, 0 problems; lint 5691 and 17908 files clean; 6720 rejection runs, 9534 lines; raw texts in `S/base/rej-out`.
- **Trial merges** of HEAD (and later of f1): main = s15 = 1d95a36f9e is an ancestor; m5b-keep-written, cxx-library, s18 conflict in documents only (handoff, notes,
  questions, status); none of the three touches src/, scripts/, tests/ or include/.
- **The advisor's probe** (base, scalar arrays, `S/edg-backend/probes/a*.c`): under the binder in a contract `&a[i] == &b[i]` is refused
  (`unsupported_expression`, "the address of an element, `&p[e]`, in a `pure` function's body or in the function of a quantifier"), `p + i` as a value likewise
  ("pointer arithmetic, `p + i` in a ... function of a quantifier"); `&p[1].x` is refused by the general "taking an address in a contract" text. A bare pointer
  argument used as a value (`q != NULL`) is accepted.
