# edg-backend-e2, report 1: the pin of Commit 1 (items 1 to 4) and the proof tools (item 5)

[R] run or read in this session; [I] inferred. counsel: 0 calls. No Silicon.

## Outcome
The pin is at `9a224d16f2`, `W/build` is built and checked at it, `build/override/` is removed, records 0001 and `il-inventory.md` are written, the proof tools are ready (the full proof not run). Nothing blocks.

## 1. The pin [R]
- `third_party/edg` detached at `9a224d16f21c42126b4be066e73e7b2db9c1780e`, tree clean; `git ls-remote` of `origin` and `fork-local` give it for `refs/heads/cerastes`; `c8a18a5c47` and `6c9d69db9f` are its ancestors. **Not staged** (`git status`: ` M third_party/edg`).
- `edg_tree.py check` will fail until the gitlink is staged (HEAD against the index). Its `guard_pin` with the gitlink replaced by the new commit: no error, pin state `pushed`. `edg_tree.py describe --verify-build`: passes.
- `check_edg_config.sh`, `check_edg_options.sh` (387 options), `check_vlibc_headers.sh` (11 compilations): all pass. Step 0 had not run them (Audit C).
- `git grep c8a18a5`: record 0001 (brought up), `internal/handoff.md` L26 "Pins:" (**yours**), the rest is history or plans.

## 2. W's build [R]
- `scripts/bootstrap.sh` (unit, 20 jobs, under the build lock): rc 0, **62 s** (16:02:02Z to 16:03:04Z). Stamp `build/edg/edg-tree.stamp`: tree `W/third_party/edg`, head `9a224d16f2`, `dirty 0`, config `13e96423c81e...`. `build/env.sh`: kind `upstream`, everything under `build/`.
- `cerastes-vir-selftest`: 5497 lowering cases, 1717 rejection cases, 0 problems. Two tests in both modes through `build/cerastes` with `silicon_timeout`: `.vpr` identical to `frozen/c1a`'s; `own_list_loop_dispose.c`'s is byte for byte the old pin's (plan §6, end to end).
- **No switch needs a case:** our sources compile with `-Werror`. `cerastes-build.log` holds 30 warnings, all in EDG's `macro.c` and `lexical.c` (sign conversions; not compared with the old pin's log).
- `build/override/` (1.3 GB) removed after a check that no process used it. **Stale now:** `S/edg-backend-g/build.sh` (use `flock build/m5b/build.lock ninja -C build/cmake`), `S/edg-backend-g/linecheck.py` (`build/override/cerastes`), and the `CPFE` / `CERASTES_EDG_*` lines of `frozen/c1a/env.sh` (its wrappers `cerastes-c1a`, `fe-c1a` do not use them; the tip's stock `cpfe` is `build/edg/bin/cpfe`).

## 3, 4. Records [R: diff]
- `internal/decisions/0001-toolchain-pins.md`: the table row (its long chain of old pins is in "Pin history" already) and the entry "M5b's pin move". **It holds `@PROOF@`** for the final proof's numbers.
- `internal/il-inventory.md`: one dated paragraph at the end. Untrue at the tip: `#pragma GCC diagnostic` as #1675; "a repeated typedef keeps the first declaration only" (now #3607 when the contracts differ). The probes it cites are below.

## 5. The proof's tools (`S/tools/`, README there)
`proof-c1.sh <frozen build> <checkout> [<probe build>|none]`, `proof_c1.py`, `proof-c1.expected`, `proof-c1-probe.sh <name> <rev>`.
- Order for you: `snap.sh c1`; `mkwt.sh c1-wt <commit> c1`; `proof-c1-probe.sh c1 <commit>`; `JOBS=12 proof-c1.sh $S/frozen/c1 $S/c1-wt $S/frozen/c1-probe`. The checkout must be the build's `CERASTES_ROOT`.
- Step 0's readings sweep needs a driver switch that no real binary has, hence the probe build; with `none` the verdict line says the sweep was NOT RUN. `proof-c1-probe.sh` is not run.
- No Silicon: rejected-kind runs get the `silicon_timeout` hook; an accepted program is recorded as in Step 0's tip record.
- Tested [R]: shellcheck; the comparison of the tip lists with themselves reports nothing; of the pin lists with the tip reproduces Step 0's counts (record 15, texts 71, extra 4, listing 20; vpr: the six `fnptr` runs); six runs through the hook, one of them accepted; the front-end wrapper gives a listing equal to Step 0's. **Not run:** the script end to end.
- Step 0 took about 9 minutes for the same steps at 16 jobs.

## The inventory's probes (old pin: `edg-backend-e/bin/pin-fe`; new: `scripts/cerastes-fe.sh`; `--il_display`)

`td.c` (--c23):
```
typedef int first_fn(int) [[cerastes::requires(true)]];
typedef int (*FP)(int);
typedef first_fn *FP;
```

`xv.cpp` (--c++20):
```
struct S { int a[2]; };
int &f(int &x);
int g(int &&x);
static_assert(__is_same(decltype((S{{1, 2}}.a[1])), int &&));
```

`tmp.cpp` (--c++20):
```
struct C { int v; constexpr C() : v(0) {} constexpr ~C() {} };
int f(C c);
int main() { return f({}); }
```

`bc.cpp` (--c++20):
```
template <class T>
void h(T x) [[cerastes::requires(x)]] { }
void u() { h(1); }
```

`pg.c` (--c23):
```
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused"
#pragma GCC diagnostic pop
int f(int n) {
    int s = 0;
#pragma GCC ivdep
    for (int i = 0; i < n; i++) { s = 1; }
    return s;
}
```

Results [R]: `td.c` old accepted, new #3607 at line 3. `xv.cpp` old "static assertion failed", new accepted. `tmp.cpp` old: no destructor on the temporary; new: `has_temporary_lifetime`, `destructor: ~C`, `olk_expr_temporary`. `bc.cpp`: one `eok_bool_cast` more in the new listing (the instance's contract). `pg.c` old: #1675 at lines 1, 2, 3 and 6, the ivdep entry's `entity` NULL; new: silent, `entity` the loop statement.
