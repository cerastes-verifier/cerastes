# edg-pin, report 1: EDG 27b2162025 -> 9613577df0 under the libstdc++ switch (snapshot w2, dd1c0e93b8)

## Outcome
- No stop: (a), (b), (c) show no new difference over libstdc++; (d) none. Identical old and new pin.
- ONE THING FOR THE JOIN: on 9613577df0, 11 walker goldens fail (0 on 27b2162025). Not the four libraries.
- The new pin builds with the snapshot's sources as they are (without half B's commit 404ac20508). Nothing in W patched or committed.

## Measured (clang4, cxxlib-s2, /work/pin/{old,new}; g++-15 installed; `--version` equal, the four library rows)
(a) sweep: 468 rows, old = new, all 468 logs equal. libc++ 107 clean + 10 not shipped, libstdc++ and -16 117, -15 111 + 6.
    No warning. Equal to session 1's rows (-16 rows are new here, same as libstdc++).
(b) values: 948 rows per library, clang = g++ over 16 and 15. libc++: front end and `verify` alone on the 34 rows of
    EDG bug 0043 (the same rows and assertions as session 1). libstdc++ 16 and 15: none (R184/185/188 fail in every reader).
(c) shim_fingerprint --all: 1115 forms over rows, 6365 runs, 0 not allowed, 0 stale; logs old = new.
(d) stdlib_macros: 387 headers over rows, 903 runs, 0 not listed, 0 not read, 0 stale; logs old = new.
(e) tests/il, edg-smoke, annotations, vlibc: 2437 runs per pin (default and libc++ passes), every verify run with
    silicon_timeout; exit status, output, .vpr and map compared. 2429 identical; 8 differ, all walker goldens.
    Old: 1455 runs checkable against expect lines, 0 problems. New: the same 8.

## The golden differences (all of one kind)
The walker now lists the contracts written again on later declarations, which the new front end keeps
(EDG 161b5db60e..9613577df0, a_routine::unattached_contract_attributes), as
`attr [[cerastes::requires|ensures|decreases]] on <unknown owner> @ L..` with parameters named `_`. In all 11 files only
lines are added (none removed or changed); src/backend/walker.cpp:1143 prints "<unknown owner>" for an attribute it
never collected.
- tests/annotations/contracts/: class_template_member, decreases_function, decreases_redecl, ensures_named_redecl,
  member_outofclass, redecl_same, specialization_same, template_redecl (.cpp)
- all golden tests (146 runs): 3 more, doc/modules/ROOT/examples/annotations/{members,redeclaration,specialization}.cpp
- Half B: commit 404ac20508 changes no walker file or golden; its drafts/c7*.diff touch encode.cpp only. I saw nothing of
  theirs that handles this. Not decided here: walker takes the list's owner, or leaves it out, or goldens change
  (invariant 1: the owner or orchestrator).

## Not run
No prover result (silicon_timeout); tests outside the four directories, except goldens; libc++ values on another host;
half B's own commit was not applied. cpfe and cerastes-fe each from the tree's own pin.

## Left behind
clang4: /work/pin (two built trees, logs) and g++-15 in cxxlib-s2: remove with the container at the close. None of my
processes runs. Another agent's flips.py on /work/w-new was running there at 19:13Z; not touched.
Commands for the join: S/edg-pin/commands.md (tools and expected files under S/edg-pin/; shellcheck: info notes only).
