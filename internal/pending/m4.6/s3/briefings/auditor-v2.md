# Soundness audit V2: M4.6 Part V, V2 (record 0075 item 15: vlibc's own sources verified, the self-test option), one full round, 90 minutes

You are the soundness-auditor of cerastes M4.6 session 3 (record 0075, `internal/decisions/0075-chars-and-strings.md`;
plan §4 "Part V": the second half of the plan's Audit V, split by commit). You read and probe; you never edit any
repository file or the vlibc clone, and you never call the advisor. **Write your full report to
`build/m4.6/s3/auditor-v2/report.md`** (scratch only under `build/m4.6/s3/auditor-v2/`), and hand back only the
verdict line (PASS, or BLOCKING with the count), the blocking list and the report's path. Machine share: 2 verifier
runs at a time.

**What to read.**
- The diff: `git diff refs/tmp/m4.6-s3-v1d refs/tmp/m4.6-s3-v2 -- src internal` in
  `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6` (`encode.cpp`: `vlibc_source_definition`,
  `check_reserved_library`'s one clause, `lib_trust`'s defined variant, shape (B) for a definition and the byte
  parameter's one conversion in its body, the g02 reordering in `recognize_byte_shape`; `il_query`,
  `verify_config`; `src/driver/verify_main.cpp`, `tool_paths.h.in`, `CMakeLists.txt`, `selftest.cpp`: the option
  `--cerastes_verify_selftest=vlibc_source_fixture` and its compiled-in directory). V1 below it is audited (Audit V1
  and its re-read).
- The rule text: record 0075 item 15 with its block "As designed (session 3, before code)", items 12 to 14;
  `build/m4.6/s3/GO-V2`; the design `build/m4.6/s3/part-v2-encoder.md` (§1.3: the attacks it planned; §3.3: why the
  option cannot weaken a proof); the build report `build/m4.6/s3/edg-backend-v2b-report-1.md`.
- vlibc's sources: `git -C /home/mborland/Documents/cerastes/vlibc show 3e4d20f:src/string.c` (the six bodies with
  their loop annotations) and `3e4d20f:include/vlibc/string.h` (the contracts, unchanged since Audit V1).
- The audit worktree `build/m4.6/s3/audit-v2` at `refs/tmp/m4.6-s3-v2` with the frozen binaries `frozen/v2-vlibc` in
  its `build/` (sha256 of `cerastes` `8e7e4ce1…`; it reads the clone, working tree at `3e4d20f`, as vlibc; its
  compiled-in fixture directory is `.claude/worktrees/m4.6-vlibc/tests/vlibc/negative`, which you may read but not
  write: the builder's scratch twins there were deleted). The include unit `#include <../src/string.c>` verified in
  95 s (the builder's `build/m4.6/s3/edg-backend-v2b/out/inc1.time1.txt`).

**What to decide** (in this order; stop at the time box and say what you did not read):
1. **The path rule** against a user file named like vlibc's: a copy of `src/string.c` in a user tree, a symlink into
   or out of the vlibc tree, a `#line` directive, a macro that expands to a definition, a header of the program's own
   named `string.c`, `CERASTES_VLIBC_SRC` pointing at a user tree (what can a user make the build read as vlibc, and
   what then follows?), a C++ unit, a standard name, `inline`/`static`, a `vlibc_` name with no contract.
2. **The self-test option** against a proof it could weaken: can a user pass it to their own file and gain anything;
   can a twin carry a contract of its own; does a run under it say so; is the directory compiled in and checked by
   canonical path.
3. **A trusted contract stronger than its verified body:** each of the six `vlibc_` bodies is verified against its
   header contract (is it the header's contract, token for token, that the definition is checked against; can the
   definition's own text change what it is checked against); the standard names keep the contract every unit trusts:
   is each standard name's contract exactly its `vlibc_` twin's (0048 item 2), so that what is verified is what is
   trusted?
4. **The bodies' `void *` reads:** one conversion to a pointer to plain `char` per parameter, `const` added allowed,
   a `return` of the parameter or the converted pointer; anything else `byte_range`.
5. **The helpers' bodies and measure** as verified in the include unit (the recursion of `__vlibc_bytes_equal`, its
   `decreases __n - __i`).
6. Anything that changes an existing program's verdict, Viper or map (the builder's regeneration: 11149 identical).
Each blocking item: a program that verifies though wrong, or a rule the record states that the code does not keep.
Should-fix: fail-closed problems and test gaps. Notes: the rest.
