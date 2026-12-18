# Audit C1 report (Part C1, string literals; snapshot refs/tmp/m4.6-s5-c1 = 58af8d93, binaries frozen/c1)
Saved by the orchestrator from the auditor's hand-back (2026-12-18 ~00:10Z). Probes and logs: build/m4.6/s5/auditor-c1/ (p/ d/ e/ g/ h/ k/
sources, out/ logs and Viper, run1.sh). About 50 of 120 minutes; ~300 probe runs, at most 3 at a time, under GNU timeout.

**BLOCKING: 1 in C1 (B1), plus 1 blocking-class finding older than C1 (B2).**

## Blocking
B1 (C1). A literal in a default argument is one block for every call. p/a4c_defarg_range.cpp exits 0, "verified (2 functions)":
  const char *g(const char *p = "abc") CERASTES_REQUIRES(cerastes_reads_range(p, 4))
      CERASTES_ENSURES(r, cerastes_reads_range(p, 4) && r == p) { return p; }
  int main() { const char *a = g(); const char *b = g(); CERASTES_CHECK(a == b); return 0; }
  One LIT_1, both calls f_g__0(LIT_1()). Same with a bodiless g (p/a4b_defarg_decl.cpp) and a non-folded default = id("abc")
  (p/a4f_defarg_call.cpp). C++20 [dcl.fct.default]/9 evaluates the default at each call; [lex.string]/9 leaves it unspecified whether
  successive evaluations give the same object. Cause: encode.cpp:5056 literal_node_of descends the folded address constant's written
  tree (:5080); the two call-site nodes (generated_default_arg: TRUE) hold the same file-scope constant whose expr leads to one string
  node (out/il_defarg.il); edg-backend-c2-report-1.md:24 ("two calls: two nodes") is true of the wrappers only; go-c1 D1's fallback was
  not applied. Fix options: refuse a string literal under a generated_default_arg operand (encode.cpp:24951), M8, with a pin; or key by
  (string node, call node) (keying by the wrapper alone misses id("abc")). Bounds: two functions' defaults distinct (p/a4g:18 fails); a
  default beside a written "abc" distinct (k/q12.cpp). No test covers a default argument.
B2 (older than C1). #embed bytes of a host file reach Viper through a braced array initializer. k/em8.c exits 0 on frozen-c1 and on
  frozen/fix: char s[] = { #embed "/etc/hostname" limit(1) , 0 }; CERASTES_CHECK(s[0] == <first byte of this machine's /etc/hostname>);
  the +1 twin k/em9.c fails; k/em3.c (a local x.bin) verifies. Class: Audit A's B1 (a fact of the verifying machine in a proof). No
  decision, question or test on #embed; the pure form { #embed "f" } is refused with the wrong text "raw string literal" (k/em5.c).
  Fix option: refuse the directive (pp_scan.cpp knows its name), M8.

## Should fix
1. Tool failure (exit 3, "internal check ... cerastes bug", always "insufficient permission to access lvloc(block_of(t)).lv") when a
   literal is lent beside equal-content literals (fail closed): three equal occurrences held, one lent: k/s3.c (three strlen("ab") in one
   function), g/v6.c (#define MSG "hello" in three functions, main calls my_strlen(MSG); C++ too), g/v7.c (read range), k/t4.c (three ""),
   g/v3.c, g/y4.c; two equal occurrences, two ranges lent from one literal in one call: k/u6.c (k/u5.c without the second verifies); a
   callee that keeps the atom called repeatedly: k/t3.c. Inferred cause: the lent amount is min(perm(v), perm(d), perm(lv)) / 2 at the
   argument's first cell (out/b9_lent_and_group.c.vpr:175); perm() sums the groups that may alias, so the amount can exceed the literal's
   own write/(L+1) liveness chunk, which is not quantified; capping the amount by the group share would avoid it. main holds every
   literal, so any program with three equal literals whose main passes one to a string function hits this.
2. A non-entry holder that passes a literal to a callee whose contract keeps the string atom gets exit 3, "Silicon's own check of the
   postcondition of f" (k/t1.c): the holder's ensures group rows (lower.cpp:32763) carry no mapped text. From main it verifies (k/t2.c).
3. Test gaps: a default argument; three equal-content literals with a lend; a lend to a keeping callee from a holder; *"abc" = x and
   *("abc" + 1) = x; #embed.
4. Messages: *"abc" = 'x' and *("abc" + 1) = 'x' are refused with the "as a value at this place" text, which lists an indirection's base
   as accepted (d/w10.c, d/w2.c); record (e) expects "writes to a string literal". __builtin_strlen("abc") in a C file says "that C++
   folds ... or verify the program in C" (k/bf4.c). __func__, __FUNCTION__, __PRETTY_FUNCTION__ refusals name the array "?" (e/m8_*,
   m9_*, m10_*).
5. Rule text against behaviour: encoding.md "a default argument at each call" is false (B1). Record (a) "a template instantiated twice
   is two" cannot be tested (templates refused, p/a5_template.cpp). Question 640's single-cell-atom refusal holds only for a literal
   written as the argument; through a pointer local, g(p + 1) with reads(*p) verifies with r == 98 (h/o10.c): sound (a read share), but
   the pin's reason is not the rule.

## Notes
- EDG hang, older than C1: my_strlen("abc" + 4294967296) as a call argument hangs the front end, stock build/edg/bin/cpfe included
  (k/q8b.c, 20 s timeout); cerastes verify spun 400 s (no wall-clock limit before Silicon). As a local's initializer it is fine
  (k/r1.c). Candidate for internal/edg_bugs/.
- Loop bodies in C++: one block per loop-body literal is also beyond [lex.string]/9, but not observable (k/q14.c fails: no annotation can
  name a literal). Default arguments are the only observable case found.
- Stale test comments: tests/memory/lit_strlen_arg.c ("the same literal twice in one expression (one block)");
  tests/memory/negative/lit_equal_addr_eq.c's "DESIGN QUESTION" text.
- The snapshot still holds the five retired pins (deleted in the working tree).
- k/t5.c (three two-string calls over equal literals) hits the 300 s Silicon limit: fail closed.

## Reproduced
Addresses (p == q and != both fail for two "abc"+1, two &"abc"[1], mixed forms, a macro used twice, C and C++: p/a1, a2, a2b, a3, a6;
two arguments p/a7; DUP("abc") k/q1.c; one-past, negative, relational, difference forms fail p/a8-a12, k/q5.c). Writes: none of 22 store
forms verifies (d/w1-w22: 16 fail permission, one other rows, four refused; w15 a probe error); memcpy, memset, strcpy into a literal,
owns and owns_range callees, owns_string, free (h/l1-l3, p/b7, k/os1, os2, u2, u3) fail; a call of main refused. Shares and vacuity:
check(0) fails in main and in a holder of five literals beside a global (p/b5); a callee holding its own literal plus a lent range proves
nothing from p == mine (p/b9); program_start, holder and call Viper match the design; no inhale, assume or new axiom. Holders: calls in a
loop condition, a for header, a short-circuit operand, dead code, conditional arms, a three-function chain verify and check(0) after them
fails (k/e1-e6). Bytes: escapes, high bytes, \u/\U, raw UTF-8, embedded zeros verify C and C++, twins fail (g/y1-y7). Written-literal
test: 78 attack probes all refused (seven predefined macros at four site kinds, __func__ and its two spellings, __FILE__ at argument,
return, assignment, memcpy, a macro of a macro, stringizing, pastes, adjacency with a predefined macro, <paths.h>, PRId64, u8, raw, a line
splice); Part A's macro path g/z1-z11 and pa/m1, m2, m4 give "second", "two", "live". Other places: 638's four places, casts, unsigned
char and void views, annotations, null tests, comparison operands, *pp = "abc", folded calls refused (d/d01-d40, h/o1-o14); returned and
no-atom pointers know nothing.
## Not reproduced: the builder's default-argument claim (B1).
## Not read or run: scripts/lint_viper.py and tests (Audit CL's); selftest_cases68.inc and the self-test binary; run_tests.py on lit_*;
the predicate-loop refusal; a vlibc-source macro under the self-test option; a library-header string macro (none found); #embed in C++;
lower.cpp's loop-carry and stmt_touches beyond the diff; the lent-amount code; part-c-vir.md in full.
