# il-analyst-2 report 1 (part 1: probes on the merged front end)

Outcome: the rows of `internal/notes/m5b.md`, "What upstream changed for cerastes", are completed (not committed).
The merged front end has no new behaviour in the probes that widens what cerastes would accept. ONE NEW FINDING about
TODAY'S pin (F-D, wrong-verify), closed by this merge.

Builds: pin `f6ef17b29e` (built by me from `git archive` into `ila2/pin-src`, `ila2/pin-stock`, one EDG build through
`edgbuild.sh`), base `c7c4769bca` (copy of `m/base`), new `81af5f444b` (copy of `m/stock`); clang mode 210108.

## F-D (soundness hole at the pin) [front end R; cerastes verdict NOT RUN]
An element of an array member of a class prvalue, or of an array prvalue, is an lvalue at the pin and at base
(upstream GH #430/#440, fixed by `dba3b930f3`, in this merge). `ila2/p/p19d_trait.cpp`:

    struct S { int m; int a[2]; };
    bool b = __is_same(decltype((S{1, {2, 3}}.a[1])), int &);

pin IL: `ck_integer` `integer_value: 1` (backing `enk_builtin_operation`); new: 0; clang++-21 and g++-16 binaries
print 0 (`ila2/out/p19d.{pin,base,new}.ild`). Also `sizeof(h(...a[1]))` with `h(int&)`/`h(int&&)` overloads: the
`static_assert(== 2)` fails at pin and base, passes new and both compilers (`p19c`); overload calls pick `int&` at pin
and base, `int&&` at new and natively (`p19`). Member `.m` is right at the pin.
If cerastes accepts the program, `CERASTES_CHECK(b)` verifies and the binary has b false [I]. Probably reachable (no
reference is declared; struct with an array member and a braced temporary are in the subset) but not shown: the encoder
might refuse the builtin's backing expression. What I would do: have a session that holds a cerastes build at the pin run
`build/cerastes verify ila2/p/p19e_cerastes_pin_hole.cpp` (10 s); if it verifies, it is a hole in today's main that only
the pin move closes; the pin move then owes a must-fail test for it (I did not edit "Owed by the pin move").

## Other results for the merged 50 [R unless marked]
- p10 (`cec8742746`): pin and base lose the destructor of `take({})`'s temporary (static constant); new keeps it.
  cerastes refuses a class with a user destructor [I, `encode.cpp` collect_class_features]: fail closed.
- p09/p09b: `__thread` variable template instances are `thread: TRUE` only at new; `thread_local` member templates newly accepted.
- p07b (`286277e217`): warnings #144/#167/#513 at pin and base, errors at new.
- p11: IL positions identical on all three; `gh-681`/`681b` carets move at new (2 and 1 columns); `gh-680` input is an
  internal error at pin and base, accepted at new. Input for part 2.
- p06: same diagnostics on all three.
- Constant values wrong before this merge: `__is_trivially_copyable` (`eba08b849a`), destructor calls in constant
  evaluation (`6def11fe3b`, test crashes `cpfe` at pin/base).
- The 59 new or changed upstream tests (exit code and regexes only, `ila2/sft3.py`): all pass on new except three `cppbe`
  and one `cn` test the script cannot run (they fail the same way on all three builds).
- Not run: any cerastes build or verdict (p05, p12, p13, p15 verdicts still owed at Part E).
