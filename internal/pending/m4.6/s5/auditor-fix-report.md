# Audit FIX report (questions 633 and 634; snapshot refs/tmp/m4.6-s5-fix = 0b67873a, binaries frozen/fix)
Saved by the orchestrator from the auditor's hand-back (2026-12-17 ~22:50Z); the auditor's rules forbid it to write files. Its scratch
was /tmp/claude-1000/s/232101199916/scratchpad/afix (p634/, p633/, q/, ctr_inner*.sh), not kept.

**Verdict: PASS (0 blocking). 7 should-fix, 4 notes.** 16 of 60 minutes; 3 containers, all --init --rm; nothing left running.
[R] = run or read this round; [I] = inferred. Every run used --cerastes_verify_selftest=silicon_timeout (no Silicon).

## 1. Question 633: no hole found
- No file read with the relaxations is verified as the program's [R, container, c23 and c++20]: a header in /usr/local/include that the
  program's text includes is read strictly (a_exc #1162 in the header, a_str #1828, a_ok and a_ok_quoted accepted).
- Every route through a system file is still refused by question 628's pass (program_file_read_as_system at the include line) [R]: the
  shim's #include_next <stdlib.h> (b_stdlib); a platform header that includes it (c_sys_ok, c_sys_exc); clang's inttypes.h
  #include_next into a shadow /usr/local/include/inttypes.h; a symbolic link in /usr/include to a file in /usr/local/include; a directory
  link /usr/include/zzdir -> /usr/local/include; #include <../local/include/ul_exc.h>.
- Routes that stay ordinary are read strictly [R]: a symbolic link out of /usr/local/include to a program file (#1162), an absolute quoted
  include, a quoted "../ul_exc.h" from a subdirectory, __has_include.
- #include_next and __has_include_next from a file in /usr/local/include find the /usr/include file, system by path: accepted, as it should be [R].
- Spellings and placement [R]: identical with the user's -I/usr/local/include (alone, or first before another -I), -I/usr/local/include/
  after another -I, -I/usr/local/../local/include first.
- Symbolic links, a missing directory [R]: identical with /usr/local a link and /usr/local/include a link to /opt/ulinc (37 runs per phase,
  0 differences); directory missing: a clean program accepted, a_ok fails on the missing header.
- Order [R]: --cerastes_print_edg_command c23 shows -I/usr/local/include on line 6, between the clang resource directory and
  /usr/include/x86_64-linux-gnu.
- No program text trusted as system [R]: pairs and flag-3 markers inside a system header do not leak onto later program text (after
  <zz_pair.h> and three variants a must-reject attribute in the primary or a quoted header is still rejected, #1162 still fires, a later
  directive in the primary is still refused; 12 programs, both modes).
- system_directories unchanged in behaviour [R, verify_config.cpp:53-67]; driver self-test 302 [R].

## 2. Question 634: every processed directive tried is refused
- Refused, exit 2, no internal error [R, c23]: a no-op #line, same-name linemarkers twice, a header included twice, digraph %:line, #line
  through a macro, a directive on line 1, a flag 2 alone, two-level pops, a header that is only a directive, empty names, # 0, malformed sequences.
- Base accepted and the fix refuses [R]: an exact-name flag-3 linemarker on a header's last line (p31); a last-line #line in a header below
  a resumed header (p23).
- Why the walk is sound [R, preproc.c:2538-2625, 3777-3811, lexical.c:8369-8427]: a file's first assoc_il_file != assoc_actual_il_file can
  only come from a record with a NULL full_name whose parent chain stays in the same physical file; so a closing marker that copies a real
  record, a later same-name marker and a pragma in an already-flagged region each make no record, but always sit behind an opener the walk reports.
- "A system file's directive stays accepted" is decided by path only [R: encode.cpp:43017-43022; e_dir, e_pragma accepted in /usr/include,
  a_marker refused in /usr/local/include].
- No regression seen [R]: the 10 existing pins match their expect: lines (c23); 30 sampled accepted tests and both twins still reach the encoder.
- _Pragma("GCC system_header") refused (preprocessor_state_change); #pragma clang system_header is error #161; the pragma in the primary has no effect [R].

## 3. Issues
1. should fix (test). tests/scalar/negative/reject_primary_pair_last.c:1 in the snapshot expects L8; the frozen binary reports L9 and L14
   in both modes; the binary is right (line 8 blank, the opener on line 9). The worktree's copy has L9 and a reworded header (mtime the
   snapshot's second) but no note that the expect: line was corrected after a run (question 160). The other nine new tests match.
2. should fix (message, position; invariant 7). encode.cpp:43029: a flag-3 linemarker naming the header's own display name is reported as
   system_header_pragma_in_verify, though there is no pragma, and mid-file one line late (h18.h: line 2 `# 2 "<dir>/h18.h" 3`, reported at
   h18.h:3). Base the same. On a last line (p31) the line is right, the tag still the pragma's. Decision 0011 allows this only for a library file.
3. should fix (position). encode.cpp:43044-43045 compares file names only: a directive after a resumed file that then includes a header is
   reported too far down by the lines the include read (m1_prim.c: #line 9 on line 9 reported at 12; hm2.h line 6 at 9; r3_nested.c line
   21; h24.h lines 10-12). Base the same. Place it, report no position when the line resolves to a copied record, or list it.
4. should fix (position). A directive in a header included below a resumed file is refused with no position (p23, h23b.h's last-line
   #line 4; r3). The refusal is new and correct; the record's "cannot be placed" covers it.
5. should fix (early end). A header's own flagged copy ends the run in 628's pass, so the linemarker is never shown (h19.h: `static int
   h19_v;` / `# 1 "x.h" 1` / `# 3 "<dir>/h19.h" 2 3` / an excess initializer): program_file_read_as_system with no position and a message
   naming three causes, none of which holds. Base the same. system_read.cpp:85-94's comment is true only for the primary's continuation.
6. should fix (record text). 0011:75-77 "a platform header's name shadowed in /usr/local/include is refused, not read" holds only when a
   system file reaches it; a name the program includes directly that the shim does not provide is read from there as the program's (f_order,
   accepted): sound, but the sentence overstates. 0011:61-63 "each is refused once, at the directive's own line" does not hold for 2 and 3.
7. should fix (tests and doc in the snapshot): platform_include_options tested only by the self-test; reverting the call in verify_main.cpp
   survives the snapshot's tests (fail closed: back to 628's refusal). The worktree's test_run_tests.py:20751 closes it (skipTest where
   /usr/local/include is absent: confirm in each platform's CI log that it ran). Doc: the snapshot's verifying.adoc:149 still says such a header is refused.
Notes: 8. a directive inside a skipped group is accepted (no effect; the record could say "a directive the front end processes").
9. a cheap net: an internal error when a lookup entry's source_file has a NULL full_name and is not in the found set (no shape needs it).
10. below a resumed program header a system header's declarations are treated as verified (fail closed, behind a refused opener).
11. front-end error positions after a directive are presumed lines (SYS3 S2's listed class).

## 4. Reproduced / not
Reproduced: the design's 2.3 rows (a)-(d) and system-header directives on the freeze, the include order; 1.5's last-line shapes through the
ten tests; the ten existing pins (c23); self-test 302. Not run: the rejection corpus, regeneration, VIR self-test, the harness, Silicon,
macOS, lib_line_use.c (D2), the no-newline header, c++20 for most own probes. Not read: encoding.md's diff, questions.md, the worktree's
verifying.adoc. Not determined: a front end with a compiled-in default list holding /usr/local/include (then 628 refuses [I]); an installed
layout where vlibc's or cerastes's include directory is /usr/local/include (the -I dropped as a duplicate, 628 refuses [I]).
