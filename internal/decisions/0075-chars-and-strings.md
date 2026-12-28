# 0075 — Chars and strings (M4.6)

- **Status:** **accepted** (2026-12-20, M4.6 session 8, with its As built section below; the full check of `1e4a48da`
  green); **filed** (2026-12-16, M4.6 session 1, after P93 and S61 and after the orchestrator's advisor
  checkpoint, before code: invariant 6), written from the plan's §2 (`.claude/plans/m4-6-chars-and-strings.md`,
  approved by the owner on 2026-12-15); to be revised only by the decision tables of P93 and S61 (below, "Facts and
  the branches taken"; S61's fixtures are kept in `internal/pending/m4.6/s1/s61/` and enter
  `tests/viper-smoke/memory/s61_*.vpr` with the part that builds each form) and by the audits (A; B, BL; V; C, CL; P;
  H; M; D). From its filing on, this record wins over the plan. **Part M is built** (session 7, Commit 9: item 17 as
  amended before its code; Audits M0, M, re-reads M2, M3; the lint rows' Audit ML and re-reads ML2, ML3) **and question
  657's fix** (item 9's amendment; Audits L1, L1L). **Part A is built** (session 2, Commit 1): items 1 and 2 as amended by Audit A
  (`internal/pending/m4.6/s2/auditor-report-1.md`, blocking B1 fixed and re-read: `auditor-report-2.md`). Two S61 outcomes fell outside the plan's tables;
  the owner answered both at the filing (2026-12-16): **596** (item 17: the load of `argv[i]` through `ARGV_LIVE`)
  and **597** (item 14: a `cerastes_forall` under `!` in a read `pure` function's `ensures`, built in Part V). Owner
  decisions
  (`internal/questions.md`, the block "The planning of M4.6"; every option of every question was fail closed):
  - **2026-12-14 (M4.5f3 session 4):** a string of unknown length is a range with a length the encoder supplies
    (`internal/pending/m4.5f3/planning/spike-str.md`, S2a+); no magic wand (S14 stays after this row); a string
    inside a structure stays refused.
  - **580:** `const` arrays are built here on the literal's storage (item 11); the rest of question 78 is the flat
    row S15 (`internal/notes/s15.md`).
  - **581:** `main(int argc, char **argv)` is the entry and `argv[0..argc]` is readable as pointers; the argument
    strings are not readable (M8) (item 17).
  - **582:** heap `char` buffers: `malloc(n)`, `malloc(n * sizeof(char))`, `calloc(n, 1)` (item 16).
  - **583:** a second atom `cerastes_owns_string(s)`: the function may write the characters and gives back a string
    of the same length; a length that changes is M8 (items 3, 5).
  - **584:** six functions get contracts and verified bodies: `strlen`, `memcpy`, `memcmp`, `strcmp`, `strcpy`,
    `memset` (items 14, 15).
  - Settled by the planner, for the owner's review (585 to 595): the ports renamed `vf_<name>`; content clauses
    through reserved-name `pure` helpers in vlibc's header; a `void *` byte range read as plain `char`; `restrict`
    accepted on a trusted library declaration whose `restrict` parameters all have atoms; the length bound a row of
    the atom (no block-length fact, no axiom); vlibc's sources verified by cerastes's own check (a departure from
    record 0048's "in vlibc's CI"); the atoms on parameters only; `sizeof("abc")`, `static const` scalars and wide
    literals to S15 or M8; any other `main` parameter list refused; the must-fail twins of vlibc's bodies through a
    test-only option of the driver; the vlibc repository's half as a side session.
- **Amends** 0061 items 1 and 3 (a value-preserving conversion of a later class's read in a loop invariant, item 1;
  a `cerastes_forall` under `!` in a read `pure` function's `ensures`, item 14, question 597); 0059 item 1 and 0063
  items 1 and 12 (an array
  initialized from a string literal, item 2); 0060 item 3
  (`cerastes_strlen` as a count, item 4); 0041 items 4 and 12 (read-only blocks in `program_start`, the implicit read
  atom, items 8, 9, 11; the entry's parameters, item 17); 0028 item 5 (`main(argc, argv)`, item 17); 0047 item 2 (a
  third contract shape (B), item 12); 0064 item 19 and question 332 (`restrict` on a trusted library declaration,
  item 13); 0046 item 10 (`_FORTIFY_SOURCE`, item 14); 0048 item 5 (vlibc's own sources, item 15); 0065 items 16 to
  19 (a counted block of characters, item 16); 0067 items 1 and 17 (the lint, item 18). New tags `string` and
  `byte_range`; no new category.

## Context

C strings could not be verified: a function that takes a `const char *` and reads to the terminator has no length
parameter, and every range rule of records 0060 to 0065 needs one. Literals were refused wherever they were a value,
`const` arrays in every storage, a counted allocation of characters, and `main`'s parameters were an ordinary
function's. vlibc had no `<string.h>`, and a vlibc routine whose signature mentions `void *` could only be an
allocation or a deallocation. The planning's spike (`internal/pending/m4.5f3/planning/spike-str.md`) compared a
recursive predicate with a magic wand (S1), a quantified range with a ghost length (S2a), the same with the ghost
supplied by the encoder from a first-zero function (S2a+), a range over the rest of the block (S2b) and a wand over
a range (S3); the owner chose S2a+ on 2026-12-14. This record gives cerastes **string atoms** over a range whose
length the encoder supplies at each call, **string literals** and `const` arrays as read-only static storage,
**vlibc's `<string.h>`** with six contracts and verified bodies, heap character buffers and the entry's arguments.

## Decision

**Characters (Part A)**

1. **Character cells.** `char`, `signed char` and `unsigned char` as the element of an array (local, global,
   `static`, member), of a range atom, of pointer arithmetic and of a quantifier's reads are records 0059 to 0065's
   rules unchanged; plain `char` is signed on every supported target and shares `signed char`'s cell. A `size_t` or
   other unsigned count of a range, a quantifier or a measure is 0060 item 3's rule unchanged. Part A pins each with
   a twin and encodes nothing new, with one exception P93 (f) found (F1): **in a loop invariant or a `check`, a
   value-preserving integer conversion of a later read class's element** (one whose target type's range contains
   the operand type's: C's integer promotion of a character or `short` element to `int` is the case met) **is not
   a computation** for 0061 item 3's rule (question 261; this amends the clause of 0061 item 1's table that lists
   "a `char` element compared through C's promotion" as refused). That rule exists because the obligations of a
   computation
   are rows of the first class's binder (`check.cpp`, `forall_multi_class`); such a conversion has no obligation
   (no `conversion` row) and lowers to the plain read, so the quantifier is the one 0061 item 3 builds for an `int`
   element (`tests/memory/forall_copy_loop.c`). The conversion must stand directly over the plain element read: a
   conversion of a conversion stays refused (session 2), on both sides; the predicate is `vir::dec::value_preserving`
   (`src/vir/dec.h`), the lowering's own test for "no `conversion` row", shared by `encode.cpp`'s
   `forall_widened_read`, `check.cpp`'s twin and `lower.cpp`'s `convert` (an enumeration target counts when its range
   contains the operand's, as in the lowering). Every other conversion, and every arithmetic or unary operator over
   a later class's read, stays refused there (question 261), in `encode.cpp`'s rule
   (`forall_later_class_arithmetic`) and in `check.cpp`'s twin alike. A plain `char` index stays refused
   (`char_subscripts`).
2. **An array initialized from a string literal:** `char s[] = "abc";` and `char s[N] = "abc";` for a local, a
   global and a `static` local of the three character types are the braced list of the literal's bytes, the
   terminator when it fits (C) and zeros after it (0059 item 4, 0063's initializers). The bytes come from the
   constant's `ck_string` value and length (P93 (a): the length counts an embedded zero; adjacent literals are one
   constant), read as the element type's values: EDG holds them unsigned, so for plain `char` and `signed char` a
   byte of 128 or more is that value minus 256. In C, `char s[3] = "abc"` (no room for the terminator) is accepted
   (no compiler warns below `-Wextra`) and has no terminator; a literal **longer** than the array (`char s[2] =
   "abc"`: EDG cuts it with warning #1828, gcc warns with no option, C++ refuses it) is refused at its line (record
   0020 item 5's union rule: the driver makes #1828 an error). Wide, UTF-16/32 and C++ `u8` literals stay refused
   (M8); so do, by the consumer rule (session 2, listed deviations), a C23 `u8` literal and a C++ raw string literal
   initializing a character array: only an ordinary, non-raw literal (`literal_kind` exactly the ordinary kind,
   `character_kind` `chk_char`) is read. **Only a literal written in the source** (Audit A, session 2, blocking B1): the
   predefined macros `__DATE__`, `__TIME__`, `__TIMESTAMP__`, `__FILE__`, `__BASE_FILE__`, `__FILE_NAME__` and
   `__VERSION__` give EDG's ordinary literals whose bytes are facts of cerastes's own translation (the clock, the path
   as invoked, EDG's emulated compiler) and differ from the compiled program's, so a program verified facts false
   under gcc and clang. EDG's IL does not tell a predefined macro from a user macro (P93 (a) after the fact:
   `internal/pending/m4.6/s2/edg-backend-report-4.md`), so the encoder accepts a string initializer only when the source
   text of the variable's `initializer_range`, read from the file, is exactly written quoted literals: `= "…" "…"`
   (adjacent literals, whitespace between), `= {"…"}` (the standard's optional braces), and in C++ the
   direct-initializations `("…")` and `{"…"}`; every literal a macro produces (predefined or user), a parenthesized
   `= ("…")`, a comment, a line splice or an unreadable file is refused at the variable's line
   (`unsupported_declaration`, M8; a listed deviation; a comment, a form feed or a vertical tab between the
   tokens is a false refusal). A typedef of a character
   type is the character type. The bytes of a written literal are read as the element type's values, a byte of 128 or
   more into plain `char` or `signed char` as that value minus 256: the array's object representation on a target
   whose plain `char` is signed (C23 6.4.5, 6.7.10), the native value. This departs deliberately from record 0024 item
   5, which makes a character **constant** `'\xff'` a `conversion` error (its value is C's conversion of the code
   into `char`, which cerastes checks: record 0022); both readings give the native value, and neither is unsound
   (question 605, for the owner's review).

**The string atoms (Part B)**

3. **`cerastes_string(s)`** (`<cerastes.h>`; `cerastes::string(s)` in C++) is an atom of a function's `requires`,
   over a pointer parameter `s` to a character type that the function never assigns; in the `ensures` it stands only
   to give the same parameter's atom back. It says: there is a length `n`, **the function's ghost length of `s`**,
   with `0 <= n`, `n + 1 <= SIZE_MAX`, the function reads `s[0..n]` (exactly `cerastes_reads_range(s, n + 1)`: a
   read share, the flags, the block's liveness), `s[n] == 0`, and no `s[k]` below `n` is 0.
   **`cerastes_owns_string(s)`** (question 583; `s` not a pointer to `const`) is the same with
   `cerastes_owns_range(s, n + 1)`, and its `ensures` form **restates both value rows for the same `n`**: the
   function proves the terminator is where it was and that it stored no zero before it. One atom per parameter, and
   no other atom on that parameter.
4. **`cerastes_strlen(s)`** is an annotation term of type `size_t`: the ghost length of a parameter whose string atom
   the function's `requires` holds. It stands after that atom in the `requires`, in the `ensures` (the entry's value,
   which item 3 keeps), a loop invariant, a `check`, a measure, ghost code, and as a range's or a quantifier's count
   alone or with a constant or parameter added or subtracted (amends 0060 item 3). It carries `size_t`'s range by the
   atom's bound row. Any other operand is refused (tag `string`).
5. **In Viper** each string parameter adds one ghost formal `sl_<p>: Int`; the atom is the rows of `spike-str.md`
   "S2a" with the bound row in place of the spike's block-length `requires` (question 589: no block-length fact, no
   axiom). Inside the function the atom **is** the range `(s, sl + 1)` for every rule of records 0060, 0061 and 0065:
   element reads and writes, loop places, quantifiers (0065 item 14's `cerastes_old` form included), a range lent to
   a callee. The read atom's `ensures` gives back the permissions and the liveness and does not restate the two value
   rows (sound: it is weaker, and the caller keeps a share of every cell; `spike-str.md`, cross-cutting finding 2);
   the owned atom's restates them, and they are all its caller learns about the characters.
6. **At a call**, for each string parameter the encoder supplies the ghost from the shape of the argument `e`
   (array-to-pointer and qualification conversions peeled); the user writes nothing:
   (i) a string literal, or a pointer into one at a constant offset: the constant length from there;
   (ii) the caller's own string parameter `p`: `sl_p`; `p + i` or `&p[i]`: `sl_p - i` with the row
   `0 <= i && i <= sl_p`;
   (iii) a named array, a range parameter of the caller's contract, a read-only block (items 8 and 11) or the owner
   of a counted heap block, with or without an offset: `str_fz(B, off(e), end) - off(e)`, `end` that object's end.
   The row "some element of `e[0 .. end)` is 0" is `str_fz`'s own precondition, checked at its application on the
   line that binds the ghost (no separate `assert` and no `exists` outside the block, item 18; map id
   `application.precondition`, category `out-of-bounds`: "the buffer passed as a string is not shown to hold a
   terminator"). Silicon proves it only when the proof holds a ground term of the zero cell (a store, a read or a
   `check` that names it): a local array filled by stores, a `calloc` block's zero line and a range parameter with
   `buf[m - 1] == 0` do; a zero known only through a quantified fact (after `strcpy` or `memset`) needs the user's
   `CERASTES_CHECK(dst[k] == 0)` (S61 (a), (c), (d)). Part V decides whether `strcpy`'s `ensures` restates
   `dst[cerastes_strlen(src)] == 0` as a ground row so that its callers need no `check`;
   (iv) a pointer local that record 0065 item 13 ties to one of these, or one initialized from one of them and never
   assigned: its root's rule at the local's offset.
   Any other argument is refused at the call (`string`: "cerastes cannot tell which buffer holds this string"), M8.
   The share lent is the range call's (0060 item 6); the owned atom needs `write`.
7. **`str_fz(B, i, hi)`**, a prelude function with a fixed text, one block per cell field: `str_fz_schar` over
   `v_schar` (plain `char` and `signed char`) and `str_fz_uchar` over `v_uchar`, each printed only in a program with a
   case (iii) call on its field: the least index at or after `i` below `hi` whose cell is 0; it requires a wildcard
   read of `[i, hi)` and that such a cell exists (`spike-str.md`, "S2a+"; S61 (a), the texts in
   `internal/pending/m4.6/s1/s61/str_fz.vpr` and `str_fz_uchar.vpr`, to be renamed). No axiom and no `inhale`.
   **As built (session 2, Part B; the design `internal/pending/m4.6/s2/part-b-vir.md` and `part-b-encoder.md`, the
   orchestrator's decisions, Audits B and BL).** Items 3 to 7 hold with these readings and narrowings, each fail
   closed:
   - *Placement (item 3).* An atom is a top-level, unguarded conjunct of a `requires` (and, to give it back, of an
     `ensures`); a guarded or nested atom, an atom beside any other atom or marker on its parameter (`must_init`,
     `restrict`, `owns_block`), an atom in a loop invariant or a `check`, a predicate, a lemma or a `pure` function, and
     an atom over a parameter the function assigns or whose address it takes are refused (tag `string`; M8). A
     `requires` atom with no `ensures` partner is accepted, as a range atom is (the caller does not get it back). The
     character type is decided on EDG's type, through typedefs: plain `char`, `signed char`, `unsigned char` (so
     `uint8_t`); `char8_t`, `wchar_t`, `char16_t`, `char32_t`, `bool` and enumerations are refused (Audit B: a test by
     the VIR type's name depended on declaration order; Part A's string initializer uses the same test).
   - *The term (item 4).* `cerastes_strlen(p)` is an ordinary `size_t`-valued term wherever an annotation expression
     may stand in item 4's clauses: an operand of a comparison or arithmetic, an element index, an argument of a `pure`
     application. Item 4's "any other operand" is the term's own argument, which must be a parameter whose string atom
     the function's `requires` holds. As a range's or quantifier's count it stands alone or with a constant or a
     parameter added or subtracted (a parameter whose type does not widen into `size_t`, a signed `int`, is refused);
     as a range atom's offset or in `owning(n)`'s count it is refused (M8). EDG keeps a constant beside the term as an
     implicit conversion to `size_t` (`internal/il-inventory.md`, "M4.6: the string atoms"); the encoder folds such a
     conversion of a non-negative constant that fits into the constant (`fold_constant_conversion`; it cannot change a
     value).
   - *In Viper (item 5).* The ghost formal `sl_<p>` follows every ordinary formal and precedes the ghost amounts; the
     bound row `0 <= sl && sl + 1 <= SIZE_MAX` is a `requires` row of the method and of its `__wf` method (NEW-L1),
     asserted at each call (NEW-B), never assumed by a caller.
   - *At a call (item 6).* The encoder hands the lowering only the argument's shape and root, never an index, offset or
     length; the lowering binds the argument once and derives the ghost from the bound pointer, the caller's formals and
     the heap at the call (one state), and exhales every row of the callee's atom with that ghost, so a mis-identified
     root can only make a correct program fail (Audit B decision point 1). Case (ii)'s ghost is `(offset_of(p) + sl_p)
     - offset_of(t)` under the row that `t` lies in `p[0 .. sl_p]` (NEW-Q, `out-of-bounds`): the same number and fact
     as `sl_p - i` with `0 <= i && i <= sl_p`. Case (iii) adds a marked wildcard read row of the object before the
     `str_fz_<field>` application (NEW-P, `permission`), so that an object handed away fails with a mapped error.
     The rows NEW-T and NEW-N restate the callee's terminator and nothing-below rows at the call. Case (iv) holds for a
     pointer local whose initializer chain of locals reaches a root through locals never written; the local named at
     the call may step (`q++`, `q--`, `q += i`, `q -= i`, `q = q + k`: the walking copy of record 0065 item 13); any
     other write anywhere in the chain is refused at the call. A range parameter used as a root, directly or as a
     local's initializer, may step but not be assigned otherwise or have its address taken (re-read B2's should-fix:
     an assigned copy is refused at the call, not left to fail in the rows). Not built here, refused at the call naming their part:
     a string literal (Part C), a read-only block and a `const` array (Part C), a counted character block (Part H); for
     good (M8): a member array (a string inside a structure), a compound literal, `p - i`, a guarded or offset range
     root, a local with no declared root, an element type that is not the callee's.
   - *The lint (item 18).* Rules B1 to B7 of `internal/pending/m4.6/s2/lint-owner-report-1.md`, with two widenings at
     the proof (the permission row's end in the printer's parentheses; a user's `check` of the terminator over a
     declared local and a ghost formal of the method, a plain `assert`) and Audit BL's fixes
     (`internal/pending/m4.6/s2/auditor-report-4.md`): every string row the lint recognises is exactly one top-level
     implication (a regrouped nonzero row on a bodyless callee had let a must-fail test verify), the ghost passed at a
     call is the temporary bound immediately above it in the same block, an own ghost belongs to the same parameter as
     the pointer passed, no `sl_` formal is assigned, every string call carries its rows (NEW-B, NEW-T, NEW-N; NEW-Q;
     NEW-P; NEW-B and NEW-Q compared as written, re-read BL2), and a plain `assert` that names no ghost is an ordinary
     `check`. Not yet: a string call that shares a full expression with another call (`my_strlen(b) + two()`) is
     refused by the lint though it verifies (fail closed for the project's tests only; no test has the shape); Part V,
     whose `strcmp` callers write it, owns the fix (`internal/pending/m4.6/s2/auditor-report-6.md`, should-fix 2). `kw exists` enters the token table with
     the first program that prints a `str_fz` block.
   - *A performance limit (pinned, fail closed).* A caller with two or three calls whose arguments are two strings over
     the same arrays can take minutes in Silicon (one call on one array is about 10 to 20 s); the variants that finish
     are those without `str_fz`'s quantified read precondition (`internal/pending/m4.6/s2/il-analyst-b3-report-2.md`).
     A verified prelude method in place of the function cut two calls from 496 s to 54 s but not to linear
     (`il-analyst-b3-report-3.md`); it changes item 7, the map id and the lint, so it is not built in Part B. The tests
     split such callers; the home of the fix is Part V's Step 0 (`strcmp`'s callers are its consumer; handoff §8).

**Read-only static storage (Part C)**

8. **A string literal read as a value is an object** of static storage that no program may write. Only a literal at
   one of item 10's places makes a block; a literal in an `assert`'s expansion (record 0015), a `static_assert`
   message, an attribute's argument or an unevaluated operand makes none, and a program with only those keeps its
   Viper. Each distinct byte content is one **literal block**: a pointer constant `LIT_<k>` at an unknown offset of
   an unknown static block, long enough for its bytes and terminator (C23 6.4.5: two literals may share or overlap
   storage, so nothing about their addresses is provable beyond what their contents force). `program_start` hands
   the program the share `write / (L + 1)` of each of its cells and of its liveness, `L` the number of literal
   blocks, and nothing ever hands out more: any overlap stays consistent, and a write through any pointer into a
   literal is `permission` ("writes to a string literal"). The block's pure facts travel as 0041 item 4's global
   facts do (hypotheses the caller discharges, never axioms).
9. **Who holds it** (0041 item 12's implicit atom, as a read). A function whose body or annotations name a read-only
   block holds an implicit read atom on it in its `requires` and `ensures`, and so does every function that reaches
   one through the encoder's call edges; `main` holds them from `program_start`. The atom carries the block's
   **bytes** (value rows, their form by S61 (b)), so every holder knows what the literal says. A missed edge is
   `permission` at the call, never a proof. A `pure` function, a predicate or a lemma that names a read-only block is
   refused (M8).
   **Amended in session 7 (question 657, the owner's answer (a)): a held group beside a loop's place.** A loop that
   carries a held group (a literal's or a read-only global's, item 11) and a place of a parameter or of the entry's
   `argv` (record 0065's loop places, item 17) ended in an internal check (exit 3, fail closed): decision 0038 item 3's
   automatic invariant re-asserts the place's liveness cell at the snapshot `kl = perm(lvloc(block_of(p)).lv)` taken
   before the loop, while the group's invariant asks for the group's own share of its block's liveness cell; nothing
   says the two blocks differ (two literals may share storage, item 8), so in a model where they are one block `kl`
   already counts the group's share and the loop asks for it twice. A `main(int argc, char **argv)` that loops over
   `argv` in a program with any literal, and a function with a range or `owns` place, a literal or a `static const`
   array, and a loop over the place, met it. **Fix:** for such a loop the snapshot is the place's share alone,
   `perm(lvloc(block_of(p)).lv) - ((lvloc(block_of(p)) == lvloc(G)) ? S : none)`, one subtracted term per carried group
   (`G` the group's block, `S` its share), in the order the groups' rows are printed; and the same for the value and
   flag snapshots of a parameter's cell place over the field of a carried group's cells (`reads(*p)` on a `char` beside
   a literal). The invariants' text is unchanged. **Sound:** the snapshot is what decision 0038 item 3 frames through
   the loop; with the term subtracted the place's invariant and the group's together ask for exactly what was held
   before the loop, in every model, so the loop holds no more than it held (a negative amount, which would need the
   group's share to exceed what is held, makes the row ill-formed: fail closed). Local, heap and global places, which
   never met the double count, are unchanged. The snapshot's text changes for every such loop of a function that holds a
   group and carries a formal's place, including a correct program whose loop runs only where the formal is null and so
   never met the double count (Audit L1, `k37_null_path.c`: verified before and after); no verdict changes but the
   internal error's, and no program of the suite has the new text (the regeneration is byte-identical).
   **Listed limits (fail closed; Audit L1):** a place reached through a loaded pointer (`reads(*pp) && reads(**pp)`) or
   through a global pointer, beside a held group in a loop, still ends in the same internal check (the fix covers
   formal and entry places only). (A parameter's place lent to a callee beside a literal was the second listed limit:
   question 668's amendment below.)
   **Amended in session 9 (question 668, the owner's answer (a)): a parameter's place lent to a callee beside a held
   group.** A function that holds a group (a literal's or a read-only global's) and lends a place of its own parameter
   to a callee (`owns(*p)`, an `owns_range`, or a `reads` cell of the group's field; a row `m[0]` into `strcpy`, an
   element `p + 1`, a member `&s->a`) ended in an internal check (exit 3, fail closed; Audit D2's
   `cell_beside_lit.c`, Audit A2's `rows.c`; read-only globals alike): the amount the call lends takes
   `perm(lvloc(block_of(p)).lv)` (and, for a `reads` cell, `perm(p.v_f)` and `perm(p.d_f)`); `perm` of a field sums
   every chunk whose receiver may be the same term (item 8: nothing says a parameter's block is not a literal's or a
   read-only global's), so in the model where they are one block it already counts the group's share, which the
   exhale of the callee's precondition cannot draw (it consumes from the chunk whose receiver it can prove equal: the
   place's own). **Fix:** where the call's argument is, as written, an unassigned parameter's own place (the
   parameter's copy; a pointer local whose one initializer is such a place, which is never assigned and whose address
   is never taken, one level only (a local copied from such a local does not qualify), `int *r = p; set(r);`, on the
   owner's answer to question 670, read positively from the initializer as the encoder's string-root chain is, so a
   pointer local tied to a literal, whose block is the group's, never qualifies; or an element, row or member address
   over either), the amount takes the place's own amount: the same
   `perm(..)` less one term `((lvloc(block_of(p)) == lvloc(G)) ? S : none)` per held group of the function, in the
   order of the groups' rows, and for a `reads` cell of a held group's field the cell's value and flag amounts less
   `((block_of(p) == B && first <= offset_of(p) && offset_of(p) < first + count) ? S : none)` (the terms of the
   loop's snapshots). It applies to `owns` and `owns_range` sites, to a `reads` cell when a held group has the cell's
   field or the caller holds the parameter's place by `owns`, and to a `reads_range` site that no read amount of the
   caller bounds; elsewhere the text is as it was. **Sound:** a group's chunk contributes at most its share `S` to
   `perm`, so `perm` less the terms is at most what the non-group chunks hold, in every model; the lent amount is a
   monotone function of it, so it is never more than it was (where the blocks differ every term is `none` and the
   value is today's), the callee gives back what it was lent, and a non-positive amount fails the call's own
   `none < amount` row (fail closed); nothing is created. **Byte identity:** every program of the suite keeps its
   Viper (the regeneration: 12,376 files identical, the only differences question 663's two rewritten tests), among
   them every lend that verified before (`reads_range` bounded by a caller's read amount, a string or literal-rooted
   argument, `argv`, a local, heap or global place; question 657's tests and the `mb_beside_*` self-test cases).
   Outside the suite the new text also reaches some lends that verified before and still verify (a program that
   declares a predicate, which Silicon checks in its other exhale mode; a call whose alias the caller can prove), and
   a wrong program of those shapes whose callee keeps the cell can now end in the internal check instead of its
   `permission` error (fail closed; Audit Q's S1, probes `w8k_provable_alias_keep.c`, `p3_pred_reads_keep.c`; the
   narrowing that would restore the old text there, by Silicon's exhale mode, is not built). The lint reads an accepted own
   amount in its plain form (`lint_held_lends`, decision 0038 item 9's family). **Listed limits (fail closed, M8):**
   a place that is not the parameter's own as written (a pointer local that is assigned, whose address is taken,
   copied from another local, or initialized from anything but such a place; a place reached through a loaded or
   global pointer; a structure with an array member lent whole) keeps its text and its internal check; so do an owned
   range lent to a `reads_range` callee where the function holds another read site of the same field (Audit Q's S2),
   and a `cerastes_live(p)` site of the callee (S3); a callee that keeps the lent cell of a `reads` place of the
   group's field is wrong and fails, and beside its own `permission` error, or without it, prints an internal check
   (exit 3), as the store limit below. Two places lent in one call with no held group (a fresh local
   cell and a parameter's range, `internal/pending/m4.6/s9/663/rw/plain_b.c`) is a different limit of the same
   mechanism (nothing separates the two blocks): fail closed, M8.
   **Listed limit (fail closed):** a program that stores through a `reads` place of the same field as a carried
   group's cells (a `char` store through `reads(*p)` or a `char` `reads_range` beside a literal; an `int` store beside a
   `const int` array) is wrong and fails, but beside its own error it also prints an internal check (exit 3): the failed
   store row leaves the aliased model alive and the automatic value invariant fails in it too (it was exit 3 before the
   fix as well; correct programs are unaffected).
   **Amended in S16 (2026-12-22, before code; question 671, the owner's answer (b), answer 780; questions 787, 788): two lends
   that keep the text of before question 668.** Both texts are sound (the session-9 paragraph above), so the choice below
   changes the category of a verdict (the user's `permission` instead of an internal check), never whether a wrong program
   verifies.
   *Both apply only under three conditions of their own; every other lend keeps the own amount* (question 790; the first
   was filed in Commit R-C, the other two after the first build and before the second):
   - **The promise.** The function's `requires` has at least one `reads` cell atom on the lent parameter's place, as written,
     and each such atom is unguarded and has an unguarded partner of its own on the same place in the `ensures`. Then a
     callee that keeps the cell is wrong on every path that returns. Without the promise a keeping callee can be right, and
     with the older text such a correct program fails (`permission`: "does not give back the share of the string literal";
     measured beside a literal and a read-only array in a program with a predicate, and under `if (p == q)`, all verified on
     the base).
   - **(T) Nothing runs after it.** No call (written, ghost, lemma or implicit) and no loop (its entry or its back edge) can
     run between the lending call and the function's return, on any path; the lending call is not inside another call's
     argument. Decided before the body is lowered, by a walk of the function's statements from the end: a `return` ends a
     path, so a call followed by `return` inside a loop qualifies and the end of a loop body does not; a function with a
     label, a `goto` or a `switch` qualifies nowhere; any doubt is the own amount.
   - **(H) The callee holds no group.**
   *Why (T) and (H) are exact enough.* The two texts differ only in the model where the place is the group's block, where the
   older one lends up to half of the group's share. After a callee that gives the cell back the state is as it was. After one
   that keeps it, only a holder's call, a loop's snapshot, a later own-amount lend and the return read the missing share: a
   correct program that goes on to such a call and then ends in `abort()` verifies today and failed with the older text
   (probes `n1`, `n6`, `n7`, `n8`). Under (T) the return comes next on every path, where the promise makes both texts fail. A
   callee that holds a group takes that group's share in the same call, on top of the lent half: a correct program again
   (`f` returns `get(p)`, and `get` reads a literal). *Why the test is not "no `noreturn` callee":* `abort` and `exit` are
   `ensures(false)` in vlibc's contracts and the encoder clears the flag for them (decision 0046 item 5), and a path can also
   end in a callee whose `ensures` contradicts what the caller knows.
   Both apply to the bare parameter, or its bare local copy (question 670), as the argument, with a pointee that is not a
   structure (the other argument forms gain nothing or cannot take the older text: `il-analyst-c2-report-1.md` §3).
   *C1, by the exhale mode.* In a program whose Viper declares a predicate, which the driver gives to Silicon with
   `--exhaleMode=2` (decision 0071 item 13), a lend of a `reads` cell of a held group's field **where the function's own
   contract has a `reads` cell atom on that parameter's place, as written, and no `owns` or `owns_range` atom on it**
   keeps `perm(..)` without the groups' terms: there the program whose callee gives the share back verifies with both
   texts, and its twin whose callee keeps the cell reports `permission` alone (one error at the return, the give-back
   row's; the row "returns without the permission to read `*p`" is not printed, so the message names the group: listed,
   M8) where the own amount ends in the internal check. Every other own-amount site keeps the own amount in such a program
   too: `owns`, `owns_range`, a `reads` cell the function holds by `owns`, an unbounded `reads_range` (the twins report
   one error with it and two with the older text), a `reads` cell held by `reads_range` (one error with either text) and a
   `reads` cell with no group of its field. The same for a literal's group and a read-only global's. Measured with the
   parameter itself as the argument, a `char` cell beside one and two literals and an `int` cell beside a read-only array,
   both modes. The lowering's test is exact: the program's predicates are declared before any function is lowered, and a
   declared one is always printed (`!out_.predicates.empty()` against the driver's line test; self-test cases
   `s16c_pred_after_holder`, `s16c_nopred_own`). (Table T-C1 of S16's plan:
   `internal/pending/s16/s1/test-mutator-c-report-1.md`, `il-analyst-c-report-1.md`.)
   *C2, where the function has tested the alias.* A lend of parameter `k` in a call that stands in the then-branch, at any
   depth, of an `if` whose condition is, or has as an `&&` conjunct, `a == b` keeps the older text where `a` is the
   parameter itself or the pointer local of question 670, with no element, row or member step, and `b` is **rooted in a
   group**: a string literal, a read-only array's address, or a pointer local that is never assigned, whose address is never
   taken and whose one initializer is rooted in a group, recursively, with no element step but an array's decay. The branch
   must hold no label. Neither side is ever assigned and neither has an index, so the equality still holds at the call. It
   applies to a `reads` cell site whose argument is `a`'s place; a wider form is added only with its correct probe. There the
   group's own chunk is the lent block's, so the callee's precondition is met and a callee that keeps the cell is reported
   alone. **It must stay this narrow:** with the older text the correct programs of `if (p == q || c)` and of a call after the
   `if` end in the internal check (probes `b_or`, `f_join`), and verify today; a test pins each. Not identified (they keep the
   own amount): the `else` of `!=`, an early return, `while (p == q)`, `?:`, a `CERASTES_CHECK(p == q)` (left out: it would
   change only the category of a wrong program's verdict), an alias learned from a callee's postcondition.
   *What stays listed (fail closed, M8):* the keeping callee of a `reads` cell in a program without a predicate and without
   such a test; one whose lend is followed by a call or a loop, or that holds a group itself; one lent through an element, a
   row, a member or a structure pointer.
   **As built (S16, session 1).** (T) is a walk of the statement tree (`calls_run_last`, computed before the body is lowered)
   that is narrower than its words in these points, each toward the own amount: the lending call is the **only** call of its
   statement; an application of a `pure` function counts as a call; an array fill or copy, a ghost call, `break` and
   `continue` count as "something may run"; `do { } while (0)` is straight-line code (it has no snapshot and no back edge);
   the allocation of a cell is not a barrier (it touches the fresh block only). `p == K` with a read-only array `K` is
   rejected as written (item 11), so C2 reaches an array through a local (`const int *k = K;`). **V-C held empty:** every
   program of the suite and every self-test case keeps its Viper and its map (12,882 files regenerated); 26 new tests and 23
   self-test cases. Two builds were replaced before any commit, each because it sent correct programs that verify today to
   an error (`internal/pending/s16/s1/test-mutator-c-report-2.md`, `il-analyst-c2-report-1.md` §4). Audit C passed: 48
   correct shapes under the older text verify, 28 shapes that C2 must not reach keep their Viper, no wrong program verified,
   and the chosen text is byte for byte the one of before question 668 (`auditor-report-C.md`).
10. **Where a literal may stand:** as an argument for a string parameter (item 6 (i)) or a read range (the literal's
    extent); as the initializer or assigned value of a pointer local to a character type; subscripted, with the
    bound row (the front end folds no subscript of a literal, `"abc"[1]` included: P93 (a)); compared with a null
    constant. A value site is positively identified (P93 (a)): an `enk_constant` whose constant is a `ck_string` of
    an ordinary literal, or a `ck_address` of kind `abk_constant` that points at one, in an expression tree the
    encoder walks; the non-value sites never reach that walk (an `assert`'s expansion is matched whole by the
    system-assert matcher, a `static_assert` message is a field of its entity, an attribute's argument is an
    `aak_constant`). As any other pointer value it is a constant `Ref` whose holder knows
    nothing more (a literal read back from memory or returned by a callee is not readable there: `permission`, fail
    closed; M8).
    - **Amended before C1's code** (M4.6 session 5, 2026-12-17; the designs `internal/pending/m4.6/s5/part-c-encoder.md`
      and `part-c-vir.md`; the owner's answers 635 to 637). This paragraph wins over items 8 to 10 where they differ.
      (a) **One literal block per occurrence**, not per byte content: each literal the encoder reads at a value site (one
      node of the front end's tree: a literal in a loop body is one block, a macro used twice is two, a template
      instantiated twice is two) is its own block `LIT_<k>`, and `L` counts them. With one block per content two equal
      literals would be one pointer and `p == q` would verify (the design's probe `c1_same_oneblock_eq.vpr`), which
      C23 6.4.5p7 leaves unspecified; per occurrence neither `p == q` nor `p != q` is provable, and two literals'
      addresses are related only by what their contents force (cells they share must hold equal bytes). (b) **The
      holders are computed from the VIR**: the literals a function's body names, with those of every function it calls
      (least fixed point over the VIR's call nodes, dead code included); the entry holds all of them from
      `program_start`; a function with no body, a `pure` function, a predicate and a lemma hold none. No encoder edge
      can be missed. A holder's **group** for each literal it holds is the fixed share `write / (L + 1)` of each cell and
      of the liveness, the flags and one value row per byte (plain `char`'s cell value: a byte `b >= 128` is `b - 256`),
      in its `requires` and its `ensures`, after the pure facts row (its first `requires`); a group is not an atom (no
      `Perm` formal: no sequencing or separation rule reads it; nothing can write read-only storage). (c) **The value
      sites, exactly**: the argument for a string parameter (item 6 (i): the ghost is the constant distance from the
      offset to the first zero byte at or after it, an embedded zero included); for a read range (the literal's extent);
      for a byte-range routine's `void *` parameter (`memcpy(d, "abc", 4)`, item 12); the initializer or assigned value
      of a pointer local or parameter copy to plain `char` (`const` or not); the base of a subscript, an indirection or a
      pointer addition (`"abc"[i]`, `*("abc" + i)`, `&"abc"[n]` and `"abc" + n`, both a pointer into the literal at
      offset `n`); `return` in a function whose result is a pointer to a character type; the argument for a pointer
      parameter that holds no atom. The last two are item 10's "as any other pointer value ... a constant `Ref` whose
      holder knows nothing more"; no other place of that sentence is built: a conditional's arm, a cast of a literal, the
      initializer of a member, an array element, a global or a `static` pointer, a comparison with anything but a null
      constant through a pointer local, and a literal in a contract, a loop clause, a `check`, ghost code, a quantifier, a
      `pure` function, a predicate or a lemma are refused (M8). A literal tested directly (`if ("x")`, `"x" == NULL`) is
      `array_address_null_test`, as an array is. The pointer's type must be a pointer to plain `char`, `const` or not
      (an `unsigned char` view, which C allows with a warning, is refused). C++ folds `strlen("literal")` to a constant:
      refused as today, M8 (the encoder reads what was written). (d) **The written-literal test at every value site and
      at item 2's array initializers** (the owner, 637): the literal's original range lies in one file the program
      verifies (not a system or library file, not one of vlibc's sources, not `<cerastes.h>`), and its text there is
      exactly one or more ordinary quoted literals with white space between (no comment, line splice, trigraph, prefix
      or identifier) whose decoded bytes (C's escapes; `\u` and `\U` as UTF-8) equal the front end's bytes. So a program's
      own `#define MSG "abc"` is accepted; `__FILE__`, `__DATE__`, `__TIME__`, `__VERSION__`, a `-D` macro (none has a
      written position), a macro of a system or library header, stringizing and concatenation across macros are
      refused. (e) A literal returned by a callee or read back from memory fails the liveness row (`lifetime`), as every
      pointer no atom covers does, not `permission`; "writes to a string literal" is the text of a store whose address
      root is the literal itself, and a store into a literal through any other pointer fails that store's permission row
      with its own text. (f) No size limit: a long literal costs Silicon time per holder, and a timeout is fail closed.
      The owner's answers 635 and 636 retire the three pins that refused item 6 (i) and a literal `memcpy` source
      "until Part C".
    - **Amended after Audit C1** (session 5, `internal/pending/m4.6/s5/auditor-c1-report.md`). (g) **A literal in a default
      argument is refused** (M8): the front end gives every call that uses the default the same node (and the same tree
      for a call such as `= id("abc")`), so it would be one block for every call, while C++ evaluates the default at each
      call and leaves it unspecified whether successive evaluations of a literal give one object ([dcl.fct.default]/9,
      [lex.string]/9): `g() == g()` verified (B1). The refusal holds on every route that encodes an argument, a byte-range
      routine's `void *` parameter included (the scope opens wherever a default's tree is encoded: re-read C1b's blocking
      1, a redeclared `memcmp` with a default literal). Elsewhere one occurrence is one block whether it is evaluated once or in
      a loop: no annotation can name a literal, so no proof can compare two evaluations of one occurrence. (h) **`#embed`
      in a verified file is refused** (M8; older than this row, B2): its bytes are a file's of the translation
      environment, which a proof must not state (Audit A's B1), and a braced initializer around it reached Viper. So are
      the conditions on which files exist where cerastes runs, written as tokens in a verified file: `__has_embed`,
      `__has_include` and `__has_include_next` (the owner's answer 642; system and library files keep theirs). A form a
      macro builds by pasting tokens (`#define H(x) __has_##x`) is not covered: the front end evaluates it before any
      token reaches cerastes, and its fix is a hook in the EDG fork where the operator is evaluated (listed; a later
      session; re-read C1b's blocking 2). **Closed by (l)**, without the hook. (i) In a
      function that holds a literal, every amount a call lends is capped at the group share, `min(m, write / (L + 1)) /
      (n + 1)` (the lowering cannot tell which pointer is a literal's, so the cap is on every lend there; a function that
      holds none keeps its text), and for an argument written as a literal the dividend is that literal's liveness
      permission: equal literals held beside it can no longer push the amount past what the holder holds of that
      literal's liveness (Silicon's own precondition check failed, exit 3). A holder asserts its groups at every `return`
      and at the end of its body, a mapped `permission` row ("does not give back the share of the string literal it
      holds"), before its `ensures` rows, which stay.
      (j) A store whose address is a literal's indirection (`*"abc" = c`, `*("abc" + 1) = c`) is refused with the text
      "writes to a string literal". (k) Question 640's single-cell-atom refusal is of a literal **written** as the
      argument; a pointer local tied to a literal passed to such a parameter is an ordinary pointer argument (a read share
      of one cell: sound). Record (a)'s "a template instantiated twice is two" is moot while templates are refused.
    - **Amended by the side session of 2026-12-18** (the owner's "a" to handoff §8 question 2 after session 5; question
      647). (l) **Every evaluation of `__has_embed`, `__has_include` or `__has_include_next` that the program steers is
      refused, however the operator was formed** (M8, tag `unsupported_expression`). (h)'s scan of written tokens stays
      (it also covers a skipped group). Beside it the back end reads the front end's macro invocation records
      (`MACRO_INVOCATION_TREE_IN_IL`, on since record 0011 item 4): the front end records each evaluation of one of the
      three operators as an invocation of that predefined macro, with the original position of its name and the
      invocation in whose expansion it occurred, and it makes that record after it has read the operand. The records of
      an evaluation are: for an operator that no expansion holds (its own root), the run of records just before its own
      whose roots lie at or after its name (the invocations made while the operand was read; a root with no position is
      taken and steers); for an operator nested in an outermost invocation (its root), every record from the root to the
      operator, whatever its root (an operand read from the text after the root's expansion is a root of its own,
      recorded in between); in both cases then the rest of the root's expansion. An evaluation is accepted only when it
      is a system file's own: its root has a position, every one of its records has a position in a system file or none
      (a name in the replacement list of a predefined macro, decided by its invocation), and none is an invocation of a
      macro of the program (record 0011 item 4's test: the command line's, one with no position, one of a verified file
      that is not a library file). An operand written as text has no record, so the operator record's `end` (the original
      position of its `)`; for `__has_embed`, of the token after it) is read too: an end in a verified file steers, and an
      operator that is its own root keeps its operand only when its end is known, after its name and in the same file
      (an operand finished across a file's end, the auditor's re-read 2: a system header that ends with the bare operator
      name, the operand in the includer's text). Every other evaluation is refused: an operator a macro forms by pasting (`#define
      H(x) __has_##x`, `CAT(__has_, include)`); one in a command-line macro (`-DHAVE=__has_include(<x.h>)`, which nothing
      refused before); one in a system macro that the program's own text invokes; one a macro of the program forms
      inside a system header's `#if` line (record 0011 item 4 exempts that line); a macro of the program in the operand
      of a system header's operator, written there, through a system macro's parameter, after a system macro that names
      the operator (`#define ALIAS __has_include`, `#if ALIAS(PROGHDR)`), or with a `)` of its own (`#define PROGHDR
      "x") || (0`). It is reported once per place: at the root if the root lies in a verified file (the program's line
      that evaluates it: an `#if`, an `#elif` or code), else at the first record in a verified file, else at the end of
      the operand in a verified file, else at the `#define` of the program's macro, else at the operator in the system
      file, naming the command-line macro that steers it.
      An operator whose name lies on a line where (h) refused a written operator is not reported again (the program is
      refused on that line already; a second operator of that line shows once the first is gone). An operator in a
      skipped group, or in an `#elif` after a taken group, is not evaluated and has no record. A library file's operator
      is refused, written ((h)'s scan reads library files: `own_source_file`) or not ((l): a library file is verified
      text), so (h)'s "system and library files keep theirs" holds for system files only. The hook in the EDG fork that
      (h) planned was not needed and was not made: (h)'s "the front end evaluates it before any token reaches cerastes"
      missed these records. **The system fixture** (a test-only option, settled with the advisor): `cerastes verify
      --cerastes_verify_selftest=system_fixture` makes the one compiled-in directory `scripts/testdata/system_fixture/
      include` a system directory, last on the front end's system include path and in the back end's system
      directories, so that the repository's tests can hold system headers of the shapes above (no header cerastes reads
      has them). It gives system trust to that fixed directory of cerastes's own tree and to no path a user can supply,
      is additive (it combines with the regeneration hook `silicon_timeout`), is refused when the directory is missing,
      and is named on the success line. **Facts** (the side session's probes on `cfe85aa1`'s front end, C23 and C++20,
      kept in `internal/pending/side-has-include/`): every route above has its record; a root operator's `end` is the
      original position of the `)` and lies in a macro's `#define` when a macro supplies it (Audit 1, issue 1: so it is
      no bound); the front end removes a record only on its Microsoft preprocessor's paths (`macro.c`, the two calls of
      `revert_macro_invocation_record`), which `cerastes verify` never takes (it refuses every option it does not know
      and runs the front end in clang mode). Audit 1 (`internal/pending/side-has-include/auditor-report-1.md`) found the
      two operand routes of an earlier cut open (the `end` bound; a scan of the root's subtree only); both are refused
      and pinned. Its re-read 2 (`auditor-report-2.md`) found the operand written as text across a file's end; refused
      and pinned (`lit_reject_has_include_sys_tail.c`), and noted a front-end hang that is not this item's
      (`__has_embed(... limit(M))` with `M` a macro: listed, not chased).
    - **Amended in session 6** ((m), written (l) in commit `47b187d3` and in the headers of its pins; question 649;
      the re-read FIX5's issue 1, `internal/pending/m4.6/s5/auditor-fix5-report.md`;
      the design `internal/pending/m4.6/s6/649/design-640.md`, whose widening was not taken). (m) An **element atom**
      (`reads(p[k])`, `owns(p[k])`, `reads(*(p + k))`, `owns(*(p + k))`, `k` a constant or an index expression, `p[0]`
      included) is record 0065 item 9's range of one element, the same VIR atom as the written
      `reads_range(p + k, 1)`, so a literal written as its argument is (c)'s read-range site and is accepted: a read atom lends a read share of that cell of the literal,
      bounded by the literal's extent (a cell past it fails `permission` at the call), and an owned one fails
      `permission` at the call (a literal is never owned). Only `*p` written as a cell atom (`reads(*p)`, `owns(*p)`) is
      the single-cell kind question 640 refuses: the two spellings of the first cell differ, fail closed either way. A
      lend of a literal to a range atom at a nonzero offset had no test before this amendment (Part C1's tests lend at
      offset 0); session 6 pins both spellings, and Audit 649 (`internal/pending/m4.6/s6/649/auditor-649-report.md`) found
      no wrong verdict in 110 probes. Listed (fail closed): a lend past the extent to a callee that itself holds a
      literal is the mapped `permission` plus an internal error (exit 3), and with three literals held it can time out.
11. **`const` arrays** (question 580). An array whose elements are `const` integers or characters, with an
    initializer: (a) **a local** is an ordinary local array, as a `const` scalar local is an ordinary cell today (a
    write is the front end's error; a laundering conversion is refused by 0040 item 2); (b) **a global or a `static`
    local** is a read-only block: a `GB_` block as 0063's (unique: a declared object is distinct from every other),
    its cells held at `write / 2` from `program_start`, with item 9's implicit atom and value rows; its initializer
    is a braced constant list or a string literal. It is subscripted, measured by `sizeof` and decays to a pointer to
    `const` for a read range or a string parameter. Everything else `const`: S15.
    - **Amended before C2's code** (M4.6 session 5; the designs `internal/pending/m4.6/s5/part-c2-encoder.md` and
      `part-c2-vir.md`). (a) **The elements** are integers or characters; a `bool` or enumeration element, a structure, a
      pointer, a row, and a `volatile` or `_Atomic` element are refused (S15); a C++ `constexpr` array is a `const` one.
      (b) **A read-only global** (`Global::read_only`) is a `GB_` block whose `program_start` rows are 0063's array rows
      (the two quantified permissions, the flags, one value row per listed element, the zero rest, the liveness) at
      `write / 2`; the holders are C1's fixed point generalized to read-only blocks, over the body, the contract and the
      loop clauses (the entry holds them all); a holder's group is those rows byte for byte, in its `requires` and its
      `ensures`, with no ghost amount and no atom; a loop carries the groups its function holds. A contract or loop
      clause may read `K[i]` (the contract read's framing takes the group), but not under `old`, in a quantifier, as a
      `pure` argument or in a measure (M8); a `pure` function, a predicate, a lemma, a bodyless contract and `main`'s
      contract that name K are refused (M8, item 9). (c) **The places of K's address**: a read `K[e]`; the decay as the
      argument of a read range or a string parameter (item 6 (iii): `str_fz` over the held share, half of it lent); a
      pointer local's initializer (item 6 (iv)'s tie). `&K`, an `owns` or `reads` atom on K (item 9's implicit group is
      its only atom; S15), a store, `return K`, `K == p`, a pointer to K stored in memory or returned are refused; a call
      whose callee holds K and receives a pointer rooted at K is refused by a mapped failing row (`permission`: the
      held share cannot be both lent and held; M8). (d) **A folded read**: the C front end folds `K[c]` at a constant
      in-range index to the initializer's value; the encoder reads that as the cell's own value (one source,
      `Global::elems`, for `program_start`, every group and this), with no memory read and no holder; a pointer form
      under a folded constant (`*(K + 1)`) is refused. (e) **Aliasing**: two read-only blocks are distinct `unique`
      constants; a literal's block is unconstrained, and a cell both held at `write / 2` and held through a literal sums
      to at most `write` only when `L = 1` and never provably at a receiver, so no store into either verifies **on a
      reachable path**: a branch that assumes a literal's pointer equals K's (`if (p == q)` over two pointer locals) can
      make the sum `write` there and pass a store's permission row (Audit C2 issue 4), and it is sound only because a
      named object is distinct from every literal's array in C and C++, so no conforming execution reaches that branch;
      a test pins the dead branch. A constant index that rule (d) reads must be written as one integer constant (a
      literal, an enumerator, a macro naming one); `K[N - 1]` and other constant expressions are refused (listed, M8:
      the front end folds the read and the encoder cannot name the cell positively). (f) A
      local `const` array is an ordinary local array, its folded reads included (d); a `static const` scalar stays S15.
      (g) Not built: a `const` array as `memcpy`'s source (refused today for any global array: `byte_range`), a loop that
      carries only the blocks it reaches, a size limit.

**The library (Part V)**

12. **A byte-range routine** (amends 0047 item 2: shape (B) beside (A) and (D)). A routine trusted from vlibc whose
    signature mentions `void *` and whose contract names every `void *` parameter in exactly one range atom is read
    with each such parameter as a pointer to plain `char`, in its atoms, its quantifier and helper arguments and in
    `__r == __p` for a `void *` result. At a call each such argument is an expression of type pointer to plain `char`
    before its conversion to `void *`; any other pointee is refused at the call (tag `byte_range`), M8. The call is
    then an ordinary call (no typed view); a `void *` result is discarded or converted back to a pointer to plain
    `char`. In such a contract a helper's argument may also be the **explicit cast** of a `void *` parameter to a
    pointer to plain `char` with the parameter's own qualifiers (`(const char *)__s1`): C++ needs it (EDG error
    #167 on `const void *` to `const char *`; P93 (f), F3) and C accepts it; it reads as that parameter, and no other
    cast is accepted there. Any other contract on such a routine stays the internal error.
13. **`restrict` on a trusted library declaration** (settles question 332 for this case; amends 0064 item 19), in
    C's spelling and in the C++ headers' `__restrict`. A `restrict`-qualified pointer parameter of a routine trusted
    from vlibc is accepted when every such parameter is named by an atom of the contract. What `restrict` demands of
    the caller then follows from the atoms: the routine modifies only memory an owning atom gives it, and no other
    atom of the same call can cover memory that one atom owns. A user's declaration or definition with `restrict`
    stays refused (M8).
14. **vlibc's `<string.h>`** (the shim `include/vlibc/string.h`, built as `stdlib.h` is). Contracts, each with its
    tag: `memcpy(dest, src, n)`: `owns_range(dest, n)` with `must_init`, `reads_range(src, n)`; the same back,
    `cerastes_forall(__vlibc_byte_same, dest, src, (size_t)0, n)` and `__r == dest`. `memset(s, c, n)`: `owns_range(s, n)`
    with
    `must_init` and `c` in the range a character can take back (S61 (c)); it back, `cerastes_forall(__vlibc_byte_is,
    s, c, n)` and `__r == s`. `memcmp(s1, s2, n)`: both read; both back and `(__r == 0) == __vlibc_bytes_equal(s1, s2,
    0, n)`. `strlen(s)`: `cerastes_string(s)`; it back and `__r == cerastes_strlen(s)`. `strcmp(s1, s2)`: both
    strings; both back and `(__r == 0) == (cerastes_strlen(s1) == cerastes_strlen(s2) && __vlibc_bytes_equal(s1, s2,
    0, cerastes_strlen(s1)))`. `strcpy(dst, src)`: `cerastes_string(src)`, `owns_range(dst, cerastes_strlen(src) +
    1)` with `must_init`; both back, `cerastes_forall(__vlibc_byte_same, dst, src, (size_t)0, cerastes_strlen(src) +
    1)`, the ground row `dst[cerastes_strlen(src)] == 0` (question 616: entailed by the other clauses, so it adds no
    trust; a caller's `strlen(dst)` after the copy needs it) and `__r == dst`. The quantifier's lower bound is
    written `(size_t)0`: `cerastes_forall`'s arguments take the parameter's type exactly (0061 item 3), so a literal
    `0` is `forall_argument_mismatch` (question 619); `__vlibc_bytes_equal`'s applications keep `0`. The helpers are `CERASTES_PURE` functions with bodies in the shim under reserved names
    (`__vlibc_byte_same(k, a, b, i, n)`: `k` in `[i, n)` implies `a[k] == b[k]`, one helper for the
    contracts, which pass `i = 0`, and for `__vlibc_bytes_equal`'s own `ensures`; `__vlibc_byte_is(k, s, c, n)`;
    `__vlibc_bytes_equal(a, b, i, n)`, recursive
    from the front, measure `n - i`), verified like user code (0046 item 3; P93 (e): accepted and silent in both
    modes; `inline`, which `CERASTES_PURE` gives an ordinary compiler, is enough for the header because no native
    program calls a helper). The six `vlibc_<name>` repeat the contracts (0048 item 2). **Spelling and
    fortification** (P93 (b)): glibc declares none of the six with an asm label or a redirect; the shim declares
    `memcpy`, `memset` and `strcpy` (and `strncpy`, since M5b's pin move) with their names in parentheses (`void *(memcpy)(…)`), which macOS's
    `<secure/_string.h>` needs when it makes them function-like macros, and `vlibc_contracts.py` admits exactly that
    spelling for exactly those names. The driver refuses `-D_FORTIFY_SOURCE` and `-D__OPTIMIZE__` (reserved
    identifiers), and on Linux a unit that defines both itself and includes `<string.h>` is refused at the shim's
    lines whether or not it calls anything (`annotation_reserved_library`: a contract in a library file beside
    another source of contract or a body; fail closed; pinned by `string_reject_fortified.c`; Audit V1 S4: P93's
    earlier sentence, `call_without_contract`, predates the contracts). macOS is first seen in CI after Part V.
    **macOS (amended in session 8, before the code: CI run 50435915072 and nightly 50490091122).** P93 (b) ran on
    Linux only, and its "no driver change" does not hold on macOS: Apple's `<_types.h>` defines `_FORTIFY_SOURCE` as 2
    when nothing has defined it, and at its end `<_string.h>` includes `<secure/_string.h>` when `__GNUC__` is defined,
    `_FORTIFY_SOURCE > 0` and the language is C (not C++); that header makes `memcpy`, `memset` and `strcpy` (and
    `memmove`, `strcat`, `strncpy` and the others it lists) function-like macros that expand a call to
    `__builtin___memcpy_chk(d, s, n, __builtin_object_size(d, 0))` and its kin, a builtin with no contract
    (`call_without_contract` at every C23 call; the shim's parenthesized declarations are untouched, the calls are
    not). So **on macOS the driver passes `-D_FORTIFY_SOURCE=0` to EDG**, after `-D__CERASTES__=1` and before the
    user's options, in the function that builds the verifier's EDG command (`build_edg_command`: `cerastes verify`,
    the regeneration hook and the command probe); `cerastes-fe` (`src/driver/main.cpp`), which only prints the IL and
    never verifies, keeps the system's default, and since it refuses a `-D` of a reserved identifier,
    `check_vlibc_headers.sh` drops the probe's `-D_FORTIFY_SOURCE=` word as it drops `-D__CERASTES__=` (Audit A1's B1),
    so on macOS the header check reads the SDK's default, fortified headers, where the parenthesized names are what it
    exercises; on Linux it passes nothing (glibc fortifies only when a program
    defines `_FORTIFY_SOURCE` itself, the case above). A C23 call of the six then resolves to the shim's declaration
    on both platforms. **What is verified differs from the default native build on macOS (and on Linux whenever the
    native build defines `_FORTIFY_SOURCE`, as GCC at `-O2` does on Ubuntu: Audit A1's N2), and for the three calls (four, with `strncpy`)
    that is sound:** an ordinary compiler fortifies the same call, and `__builtin___memcpy_chk(d, s, n, os)` behaves
    as `memcpy(d, s, n)` whenever `n <= os` and aborts otherwise (`__builtin___memset_chk` and
    `__builtin___strcpy_chk`, with `strlen(s) + 1` in place of `n`, alike; a checking version that also aborts when
    source and destination overlap aborts only where the contracts, which own the destination and read the source,
    exclude; `__builtin___strncpy_chk`, since M5b's pin move (2026-12-26, question 1029): Apple's published `secure/strncpy_chk.c` aborts when the object has fewer than `n` bytes from `d` on, which `owns_range(dest, n)` excludes, or when `dest[0..m)` and `src[0..m)` overlap, `m = min(strlen(src) + 1, n)`, which the string atom beside the owned range excludes); `os` is the compiler's bound on the bytes from `d` to the end of
    an object it points into, or `SIZE_MAX` when unknown: for `memcpy` and `memset` the whole object
    (`__darwin_obsz0`, `__builtin_object_size(d, 0)`), for `strcpy` at the default level 2 the innermost subobject
    (`__darwin_obsz`, `__builtin_object_size(d, 1)`: a member array, a matrix's row) (Apple's Libc,
    `include/secure/_common.h` and `_string.h`, read in session 8). The contracts the verified call proves
    (`owns_range(dest, n)`, `owns_range(s, n)`, `owns_range(dst, cerastes_strlen(src) + 1)`) hold only if those bytes
    lie from `d` on inside the array `d` points into, which in cerastes's model is never wider than the innermost
    array that holds `d`'s element: every range atom carries `offset_of(p) + n <= len(block_of(p))` (record 0060),
    each row of a matrix and each member array is a block of its own (record 0064), and a byte-range argument is a
    pointer to plain `char` (item 12); Audit A1 probed it (a `strcpy` or `memset` into a matrix row, a member array,
    an element's member array, a member through an owned pointer, an offset into a heap block, a row of a
    three-dimensional array: each over-size call fails `permission`, each fitting one verifies), and five pairs of
    pins keep four of those shapes (`tests/vlibc/string_subobject_*.c` and `tests/vlibc/negative/string_subobject_*.c`:
    a matrix row by `strcpy` and by `memcpy` through a pointer local, a member array, an element's member array, a
    member through an owned pointer; the offset into a heap block and the row of a three-dimensional array were probed,
    not pinned; Audit A2 probed a rows parameter too: its over-size calls fail `permission`). So `n <= os` on every execution the proof covers, and the fortified program
    does what the verified one does. **Residuals, stated (Audit A1):** (S2) a program's own text that reads
    `_FORTIFY_SOURCE` (`#if _FORTIFY_SOURCE > 0`, `#ifdef _FORTIFY_SOURCE`) reads it as cerastes defines it (0 on
    macOS, undefined on Linux) and not as the native build does (on macOS undefined before any SDK header and 2 after
    one; on Linux 3 under GCC at `-O2`), so what is verified is not what is compiled; it is the class of every configuration macro the two builds define
    differently (`__EDG__`, `__OPTIMIZE__`, GCC's own `_FORTIFY_SOURCE 3` on Linux), older than this row; **closed in
    session 10 for the listed names** (questions 667 and 672): record 0011 item 4's rule "No configuration macro read
    in a verified file" refuses a program's own text that reads `_FORTIFY_SOURCE` (`config_macro_read`, on both
    platforms), and `__OPTIMIZE__`, `__EDG__`, `__GNUC__` and the rest of its closed list; a configuration macro the
    list does not hold (the feature-test and instruction-set macros, left to M8) stays a residual of that item; (S3) the macro channel rule (record 0011 item 4) treats
    the driver's define as a command-line macro, not exempt as `__CERASTES__` is: if a system header expanded it
    outside an `#if` or `#elif` line the unit would be refused (`program_macro_in_system_file`), fail closed; the
    uses read are all `#if` lines. Every other name than these four that `<secure/_string.h>` and `<secure/_stdio.h>` fortify has no contract
    on either platform (`call_without_contract`, as before). A macOS program that turns fortification back on (a
    `#define _FORTIFY_SOURCE` of its own, or an `#undef` after which `<_types.h>` defines it as 2 again) reaches the
    builtins and is refused at the call (fail closed, by reading: not run, macOS is seen only in CI).
    `vlibc_contracts.py`, `check_vlibc_headers.sh` and `tests/vlibc/trusted_contracts.txt` follow.
    **The helper's own contract (question 597; S61 (c)).** The six bodies verify, and `strcmp`'s guarded clause is
    well formed (the helper takes one length), but `memcmp`'s and `strcmp`'s bodies verify (13.5 s, 17.2 s) only when
    `__vlibc_bytes_equal` carries two `ensures` of its own, proved by its own recursion: `!r ||
    cerastes_forall(__vlibc_byte_same, a, b, i, n)` (the result implies every byte of `[i, n)` is the same; accepted
    today and verified in 4.9 s, `internal/pending/m4.6/s1/edg-backend-report-5.md`) and its converse `r ||
    !cerastes_forall(__vlibc_byte_same, a, b, i, n)` (`__vlibc_byte_same`'s lower bound `i` is for these two
    clauses). 0074 item 16's
    lemma route did not finish in 590 s and the loop-invariant route in 110 s (the plan's 120 s rule); no lemma is
    written. The owner's answer (597): **a `cerastes_forall` under `!`, as the right operand of `||`, is accepted in a
    read `pure` function's `ensures` and nowhere else** (amends 0061 item 1's M4.8 row, question 249, for that one
    position; every other position stays refused with its pin, `r == cerastes_forall(...)` included). Part V builds it
    before the helper, with its own record text (the lowering of the negated quantifier, its well-formedness rows, its
    class rows under 0061 item 6), a must-verify and a must-fail test per row, pins for the positions still refused,
    and its own audit round. A recursive lemma over ranges lends half its amounts in its recursive call (S61: with
    the full amounts the cell values are lost).
    **The negated quantifier, as designed (session 3, before code;** `internal/pending/m4.6/s3/part-q-encoder.md` and
    `part-q-vir.md`, from the probes and hand-made Viper measured there**).**
    - *The position, positively identified.* In the `ensures` of a `pure` function that is neither a predicate, a
      lemma nor a getter (a `pure` function whose `requires` holds an instance), a clause that is **exactly** `L ||
      !cerastes_forall(f, …)` is accepted: the whole `ensures` clause is the `||` (C's left-to-right grouping makes `r
      || c || !F` the `||` of `(r || c)` and `!F`); its right operand is one `!` whose operand is the `cerastes_forall`
      call, with only compiler-generated conversions between them (none in either mode: the `!` is `int` in C23 and
      `bool` in C++20, its operand the call itself; `internal/il-inventory.md`); `L` holds no quantifier. Not accepted,
      each with today's message (no message changes; `forall_reject_not.c` keeps its line): the same `||` as a `&&`
      conjunct of a clause (the consumer writes two `ensures`; narrowest), nested in another `||` on the right
      (`c || (r || !F)`) or in a `?:` arm; `!!F`, `!(F && g)`, `!(bool)F`; `!F` alone; `r == F`; `!F || r` (the left
      operand keeps its own message); the shape in a `requires`, an ordinary function's `ensures`, a predicate, a lemma,
      a getter, a loop invariant, a `check`, a `decreases`, under `old`. The encoder marks the position
      (`mark_forall_positions` at the clause root, `negated_forall_context`) and tests the context again where it reads
      the quantifier; `check.cpp` identifies the same single position from the VIR (`Binary(LOr, L, Unary(Not,
      Forall))` as the clause itself of a `pure`, non-predicate, non-getter function's `ensures`, through C's
      `ToBool(BoolToInt(·))` round trip only), sharing one predicate with the lowering; any other `Not` over a `Forall`
      is a refusal in `check.cpp` and an internal error in the lowering. No new VIR node: the quantifier is the same
      `Forall` with the same arguments, read once outside the binder with their obligations (0061 item 3).
    - *The lowering.* The clause is the lowering's own `||` rule for a quantified right operand: `(!L) ==> (!(forall
      q0[, q1] :: { … } D ==> E))` in the Viper function's postcondition. **`D`**, the pieces that say which values
      the quantifier ranges over (the bound variable's type range; for several read classes the equalities that bind
      each slot binder to `i`, 0061 item 6), stays **inside** the negation, so the clause claims a witness `i` of the
      bound variable's type, in the function's state, for which `E(i)` is false. Everything that is a separate
      obligation or fact stays **outside**, unchanged: every obligation of `E` (framing of each read, 0010 item 11's)
      is a row of the `__wf` method of the form `prior && guard ==> forall q :: range(i) && path(q) ==> obligation(q)`,
      asked for every `q` on `E`'s own path whatever `E`'s value, so the negated clause owes the framing of every read
      for every index in range, exactly as the positive clause does (never only for a witness, never only where `E`
      holds); the trailing arguments' obligations are rows at the site; the `__wf` method's assumed facts (0061 item
      7's (a) to (d)) are unchanged. The guard on every row of the quantifier is `!L`, `||`'s short circuit: C
      evaluates `!F` only where `L` is false, which is exactly where the clause claims anything. A read the heap does
      not frame has a default value in the `ite` chain; a negated quantifier could take such a default as a witness
      only where a framing row fails, and that row is reported. The patterns stay on the quantifier (inert where it
      occurs negatively: Z3 skolemizes it). **`__wf`'s `prior` does not take a clause that holds a negated
      quantifier** (dropping a hypothesis can only make a later row harder to prove: fail closed), so `!(forall` is
      printed on one kind of line only, a `pure` function's `ensures`, which the lint pins (item 18).
    - *What a caller learns.* A caller learns the clause from the Viper function's postcondition axiom, as every
      `pure` function's `ensures` (0046 item 3): where the application's result is false, Z3 skolemizes the negated
      quantifier into a witness. Callers' `__wf` methods assume no callee clause that holds a quantifier (unchanged).
    - *Measured* (hand-made Viper, Silicon one at a time): the helper with both `ensures` 5.7 s (the positive one
      alone 4.9 s); item 14's `memcmp` and `strcmp` bodies as the encoder emits them about 37 s (S61's hand-written
      fixtures 13.5 s and 17.2 s); a loop caller that learns `r == bytes_equal(a, b, 0, n)` 13.9 s, and over 300 s
      without the converse; vacuity twins and a helper whose converse is false fail at their rows.
    - *As built (session 3; Audit Q PASS, `internal/pending/m4.6/s3/auditor-q-report.md`, its should-fix items taken).*
      As designed, narrowed: the function kind is one shared predicate, `negated_forall_function` (`pure`, not a
      predicate, not a lemma, not a getter: `src/vir/vir.h`), used by `check.cpp` and by the lowering, and the
      lowering takes the negated path only for the `||` at the clause's root (`neg_clause_`); the self-test isolates
      each context term (a `pure` function's `requires` clause alone, a getter's `ensures`). A getter's clause is
      pinned by a source test after all (`forall_not_reject_getter.c`; `GO-Q`'s "no must-fail test possible" was
      wrong), and the `prior` rule by `forall_not_prior_needs_neg.c`. **Listed limits** (fail closed): the negated
      clause is never a hypothesis for a later clause's well-formedness (Audit Q N1), and the rows under `!L` are asked
      with the result free, so `r || !F` over a read the `requires` does not frame fails `permission` even where the
      body makes `r` true (N2; stricter than C's short circuit). The lint admits `!(forall` only as a guarded `ensures`
      of a `pf_` function (`negated_ensures_problem`) and refuses it on every other line; its guard is held to the
      printer's `(!L)`, the quantifier's antecedent to the exact type range and ties, its body to one top-level
      implication, and the `__wf` framing row of the clause is required, its consequent exactly the printed range
      framing (one place or an `||` of places, each tied to its own row's prior; re-reads QL to QL5:
      `internal/pending/m4.6/s3/auditor-ql-report.md` to `auditor-ql5-report.md`). With them, older rows were tightened
      too: a positive quantifier line's guard is one parenthesis, and no antecedent, prior, guard on a `__wf` path or
      `__wf` assert row has a `?` outside every parenthesis at any `&&` level. **Listed limits of the lint** (no wrong
      program verifies today; each needs a lowering bug): the antecedent of a guarded `assert` or `invariant` row, and a
      framing row, can still be weakened by a conjunct such as `&& false` (pinning it needs a second walk of the
      lowering's paths); the framing row's places are not checked against the function's `requires`; six readers that
      fall back on a `ValueError` now read a mixed `&&`/`?:` text as one part, not determined against the base lint
      (re-read QL4, should-fix 3). A
      listed limit of the lint (fail closed, for the project's own tests and examples only: the lint is not run on a
      user's program): an `L` that reads memory or applies a `pure` function is accepted by the encoder but its Viper is
      refused by the lint, so no test or example of the project may use one (no consumer writes one; M4.8 with the rest of
      question 249).
    **Items 12 to 14 as built (session 3, V1; the design `internal/pending/m4.6/s3/part-v1-encoder.md`; Audit V1
    `internal/pending/m4.6/s3/auditor-v1-report.md`, its blocking item and should-fix items taken; its re-read V1b,
    `auditor-v1b-report.md`).**
    - *Shape (B)* is the third shape of `recognize_heap_shape`, disjoint from (A) and (D): a routine trusted from vlibc
      whose contract names each `void *` parameter in exactly one range atom. Its `[const] void *` parameters and
      `void *` result are read as pointers to plain `char`; a cast in its contract is accepted only as item 12 says. At
      a call each such argument is the conversion to `void *` of an expression whose type is a pointer to plain `char`
      (by the front end's type: never `signed char`, `unsigned char`, another integer or a `void *` variable) with no
      qualifier discarded, else `byte_range` at the call; a `void *` result is discarded or converted to a pointer to
      plain `char`, else `byte_range`. The encoder's test of a shape (B) contract is stricter than
      `vlibc_contracts.py`'s and never looser.
    - *`restrict` (item 13)* counts only from a declaration the program did not write (a system header or a library
      file): a program's own redeclaration of a vlibc routine that adds `restrict`, in any spelling, is refused at the
      program's line (C `unsupported_annotation`, C++ `unsupported_type`; Audit V1 B1, question 620), as the item's
      last sentence says. Every `restrict` parameter needs a `requires` atom with no guard and no offset (`owns`,
      `reads`, `owns_range`, `reads_range`, `string`), else `unsupported_annotation`. glibc writes `__restrict` on
      `memcpy` and `strcpy` only.
    - *Identity of the routines a library contract names:* every routine that a contract, a helper's body or a
      quantifier's function written in a library file names is declared in `<cerastes.h>`'s file or in a library file,
      else `annotation_reserved_library` names it (Audit V1 S1, question 620): a program's own overload declared before
      the include is refused rather than read into a trusted contract. Like every rule that reads a declaration's
      position as its author, this rests on the text at a library position being the library's own; a program
      macro that rewrites that text is question 624's channel, closed by its own item.
    - *A unit that only includes `<string.h>`* (directly, or through a C++ standard header: libc++'s `<array>`
      includes `<cstring>`) carries the routines whose contract holds a quantifier (`memcpy`, `strcpy`, `memset`, their
      `vlibc_` twins) with their well-formedness methods, and the helper `__vlibc_bytes_equal` with its body, verified
      there; nothing is trusted that a call does not use. Two existing programs' Viper changed for it
      (`tests/vlibc/array_shim.cpp` and its twin: Silicon 2.2 s before, 6.7 s after; the owner accepted it, question
      623); emitting a library routine only when a unit names it is a later performance item.
    - *Measured* (`frozen/v1-vlibc`, one run at a time, load 6 to 12): callers of `memcpy`, `memset`, `memcmp`,
      `strlen`, `strcpy` 20 to 60 s; `strcmp` of two string parameters 42 to 65 s, of two range parameters 105 to
      145 s, of two local arrays 215 to 435 s; a caller of `strcmp` and `strlen` in one expression over two string
      parameters 102 to 226 s, over three 276 s to past 300 s, over local arrays past 1500 s.
      The cost is Silicon's quantified-permission machinery (question 617; the verified prelude method of question
      615 does not remove it). **Listed limit** (fail closed; the owner, question 617): `strcmp` over arrays is slow;
      the tests that come near or past the driver's 300 s under load (over local arrays, over range parameters,
      and the caller of both functions over two string parameters) are in `tests/long/vlibc/`, the forms over three
      parameters and over arrays of that caller are left out, and
      the tutorial calls `strcmp` from a function that takes the strings as parameters. **The design spike (session 4,
      question 617; `internal/pending/m4.6/s4/il-analyst-spike-report-2.md`): no-go**, the limit stays, home M8. On the
      two-local-array caller (`tests/long/vlibc/string_strcmp_equal.c`, 165 s clean) the whole excess is the application
      of `__vlibc_bytes_equal` in `strcmp`'s `ensures` and the proof that uses it (19.7 s without that conjunct); the
      helper applied in the pre-call heap (`old(...)`) took about 20 % off, a ghost argument made it slower, and no
      Silicon or Z3 option tried (`--exhaleModeQP`, `--stateConsolidationMode`, `smt.qi.eager_threshold`) gave a
      repeatable gain; nothing came within a factor of 2 of the 60 s bar.
    - `tests/vlibc/trusted_contracts.txt` lists the twelve declarations and the three helpers (a changed helper body
      changes what the contracts claim; question 619).
15. **vlibc's own sources** (settles 0048 item 5). A file under `<vlibc>/src/` is a **vlibc source file**: it is
    verified like user code (C23 only: libvlibc is compiled as C), and in it, and nowhere else, the definition of a
    reserved `vlibc_<name>` is accepted and verified against the contract of its declaration in vlibc's header. The
    definition of a byte-range routine reads its `void *` parameters as item 12 does, and there a `void *` parameter
    converts once to a pointer to plain `char` and to nothing else. `src/string.c` defines the six functions in index
    form over plain `char`; `memcmp` and `strcmp` order by the unsigned value, written arithmetically (record 0022
    item 7). They are verified by cerastes's own check (tests under `tests/vlibc/` that include the source), at the
    pinned commit (question 590). **Must-fail twins** (invariant 2): a copy of each body with one seeded fault under
    `tests/vlibc/negative/`, run through a self-test option of the driver that reads the test's own directory as a
    vlibc source directory (as `silicon_timeout` is one); the option cannot weaken a proof (a definition is still
    checked against the header's contract, and every other unit trusts only that contract).
    **As designed (session 3, before code;** `internal/pending/m4.6/s3/part-v2-encoder.md`**).**
    - *A vlibc source file* is one whose physical canonical path (the `realpath` of the file the front end read, never a
      name a `#line` directive gives) lies under the canonical `<vlibc>/src`, `<vlibc>` the vlibc tree of the build (the
      pinned `third_party/vlibc`, or `CERASTES_VLIBC_SRC`'s). It is decided per definition: the body's position and the
      declaration's position must both be in such a file. A user file named like vlibc's, a copy, a `#line` directive and
      a macro that expands to a definition in a user file are not.
    - *The definition accepted* there and nowhere else is that of a `vlibc_<name>` whose generated names entry pairs it
      with a standard name, with external linkage, not `inline`, not `static`, in a C unit; the one refusal it lifts is
      the reserved-name rule's "cannot define it" clause. A C++ unit that reaches a vlibc source file keeps the refusal
      (its text gains "a vlibc source file is verified only as C"); a standard name (`strlen`) is never definable; a
      `vlibc_` allocation or deallocation routine (shapes (A), (D)) is refused (`unsupported_declaration`: not built).
    - *Verified against the header's contract:* the definition is checked with the same integrity rules as a bodiless
      trusted declaration (its tag, its class, the contract text intact); a definition repeats no marker, and repeats the
      contract only token for token (the front end drops an identical repeat; a different one is its error #3607); a
      definition with no contract from the header is refused.
    - *A byte-range definition* (shape (B), item 12) reads its `void *` parameters and result as pointers to plain
      `char`; in its body each `void *` parameter is read only as the operand of **one** conversion to a pointer to
      plain `char` (the parameter's qualifiers, `const` added allowed) or as a `return` operand; anything else is
      `byte_range`.
    - *How a test includes the source:* `#include <../src/string.c>`, resolved through the driver's existing
      `--sys_include=<vlibc>/include` (it follows `CERASTES_VLIBC_SRC`); the front end then treats the file as a system
      file and relaxes its own warnings there, so `scripts/check_vlibc_headers.sh` also compiles `src/string.c` in the
      cerastes configuration as an ordinary file and requires no diagnostic. One such unit verifies the six bodies and
      the three helpers together (the file cannot be included in part); a unit over 120 s is a question to the owner
      (the plan's stop rule; `tests/long/` recommended).
    - *The self-test option* `--cerastes_verify_selftest=vlibc_source_fixture` is additive (it combines with the
      regeneration's `silicon_timeout`), reads one compiled-in directory, cerastes's `tests/vlibc/negative`, and refuses
      a file anywhere else (exit 2); a run under it says so in its success line. It cannot weaken a proof: it lifts only
      the "cannot define it" clause for a twin's `vlibc_` definition, whose contract is still the header's (a contract
      written in the twin is refused); no other unit reads a definition's body (every caller, in any unit, uses the
      header's contract); and no path outside cerastes's own tree can be given the status.

    **As built (sessions 3 and 4, V2; Audit V2 `internal/pending/m4.6/s3/auditor-v2-report.md`, its blocking item closed by
    Commit M and its should-fix items taken; re-read M2 `internal/pending/m4.6/s3/auditor-m2-report.md` S1; re-read V2d
    `internal/pending/m4.6/s4/auditor-v2d-report.md`, PASS).** As designed, with these additions and limits:
    - *A program macro* (Audit V2 B1 and S2): a vlibc source file is a protected file of decision 0011 item 4, so a macro
      the program defines that is invoked from a vlibc source's text or from vlibc's header is
      `program_macro_in_system_file`: a program can neither rewrite a helper's body nor put a definition into a vlibc
      source by a macro. A macro that a vlibc source defines and expands in a vlibc source is its own use (exempt).
    - *Unevaluated operands* (Audit V2 S1, re-read M2 S1, re-read V2d): a `void *` parameter of a byte-range definition
      is `byte_range` where it is named in the operand of `sizeof`, `alignof` or `__datasizeof`, in a `typeof
      (expression)` or `decltype` type, in the type of any expression of the body, or in the type or initializer of an
      automatic local declaration. The type search answers "free" only for `void`, the arithmetic types (an
      enumeration with a written underlying type excepted), the complex and imaginary types and `nullptr_t`; it follows
      pointers and type aliases, walks a function type through its result and every parameter and an array through its
      element and its bound (the IL keeps a bound's expression; a variable-length bound, the only evaluated expression a
      C type holds, is refused), and answers "not shown free" for every other kind (a structure, a union, an enumeration
      with a written underlying type, a dependent bound, a template parameter) and for a folded constant whose recorded
      expression cannot be fetched. Forms another rule refuses first keep that rule's message (`char b[sizeof(__s)];`
      is `unsupported_expression`, `typeof(__s) q;` `unsupported_type`). **Listed limits** (re-read V2d S1 to S5; each
      an unevaluated mention, through which nothing is read, so no value of the program depends on it; two build rounds
      were spent and the record states the positions instead): not searched are a `static` local's type and
      initializer, a `typedef` that nothing uses, the definition's own parameter types, a scalar compound literal's
      type, and the attributes of a type (`sizeof(char __attribute__((aligned(sizeof(__s)))))` is accepted).
    - *System-file relaxation* (Audit V2 S3): a test reaches a vlibc source through vlibc's system include directory,
      where the front end relaxes its own errors; `scripts/check_vlibc_headers.sh` compiles every `*.c` under
      `<vlibc>/src` as an ordinary file with no diagnostic allowed and prints the files it compiled (Audit V2 S5: a
      tree that has `src/string.c` and does not compile it fails; one without it says so). The same relaxation for a
      file of the program's own is refused by decision 0011 item 4's sub-item "No program file read as a system file"
      (question 628), which exempts exactly this class.
    - *Tests:* `tests/vlibc/string_src.c` verifies the six bodies and `__vlibc_bytes_equal` in one unit (42.97 s on this workstation, clean and alone, 4.4 GB; at the factor 6.7 seen on macOS for another test, about 288 s there: it stays in the ordinary tier, on the handoff's macOS list); the
      twins under `tests/vlibc/negative/` (one seeded fault per body, the accepted forms each beside a seeded fault,
      the path rule's, the definition rule's and the byte parameters' refusals, the macro channel's).
    - *Listed* (fail closed): a false claim about `memcmp` or `strcmp` is not refuted by Silicon within 300 to 500 s
      (Audit V2 N2), so their twins seed a fault in the measure; `return (void *)__dest;` is `byte_range`, stricter than
      the parameter itself (N3); a function-like macro of the program over the header's declarator is
      `annotation_macro_changed` or an internal error, never a verification (N4); a `*.h` under `<vlibc>/src` that no
      `.c` includes is compiled by nothing (none exists).

**The heap (Part H), the entry (Part M)**

16. **A counted block of characters** (lifts 0065's `char` row; amends its items 16 to 19 as narrowed). `malloc(n)`,
    `malloc(n * sizeof(T))`, `calloc(n, 1)` and `calloc(n, sizeof(T))`, `T` a character type, whose result
    initializes or is assigned to a pointer to `T`: the n-slot block of 0065 with a character element; `calloc` adds
    the zero line (every element initialized to 0, one quantified row). `free`, loops and borrows as for an `int`
    block; the block is a range for calls (item 6 (iii)). `malloc(n)` for any other target: M8.
    - **Amended before H's code** (M4.6 session 6; the designs `internal/pending/m4.6/s6/h/part-h-encoder.md` and
      `part-h-vir.md`; the owner's answers 651 and 652). (a) **The character types** are `char`, `signed char` and
      `unsigned char`, through typedefs (`uint8_t`, and C23's `char8_t`, a typedef of `unsigned char`); C++'s `char8_t`, `wchar_t`,
      `char16_t`, `char32_t`, `bool` and an enumeration stay refused (M8). `char` and `signed char` are one VIR integer type (VIR interns by width and
      signedness) and `unsigned char` another; the views' texts name them by `signed char`/`unsigned char` whichever
      spelling made the type first. (b) **The spellings, in `counted_size`'s order:** `calloc(n, K)` with `K` an integer
      constant of value 1 (`calloc(n, 1)`, `calloc(n, sizeof(T))`, `calloc(n, sizeof *p)`: the front end folds each to
      `1UL`); then a constant size (the one-object path for `malloc(sizeof(T))`, `malloc(1)`, `calloc(1, 1)`); then the
      multiply `n * sizeof(T)`, whose H1 refusals all fire first (a count after `sizeof`, `sizeof` of an expression,
      another type's size, a product count), the character types now reaching `Counted`; then **the bare byte count**
      `malloc(n)`, for a character target only: an integer expression that is not a product (through every cast), a
      call, an effect or a `volatile` read (0065 item 16's predicates of the multiply path, reused); `malloc(n + 1)` is
      accepted, `malloc(w * h)` and `malloc(strlen(s) + 1)` are refused (the user names the count first).
      **Literal counts** (answer 652): `malloc(K)`, `calloc(K, 1)`, `malloc(K * sizeof(T))` with `K` an integer constant
      `>= 2` and a character target are a counted block of `K` slots (`K` is the front end's folded constant, so
      `(char *)malloc(sizeof(int))` is a block of `sizeof(int)` characters: the exact byte count); `K == 1` keeps the
      one-object path; `K == 0` and
      every other target keep today's refusal ("a constant allocation size other than sizeof(T)", M8). Refused (M8):
      `calloc(n, K)` with `K != 1`, `calloc(n, m)`, `calloc(1, n)`, `calloc(sizeof(char), n)`, a `vlibc_` allocator of a
      count, `realloc`. (c) **The count's rows:** the count is encoded through the ordinary expression path before the
      view, so a negative signed count is record 0022's `conversion` at its conversion to `size_t` and a count that
      overflows in its own type draws its own `overflow` row; `n * sizeof(char)` is `n * 1` and cannot overflow; a
      count of 0 gives an empty block (`p[0]` is `out-of-bounds`, `free` accepted). (d) **`calloc`'s zero line** rides the
      counted atom (`counted_block_atom(.., zero_line)`): the lowering adds one quantified row, under `res != null`, that
      every cell of the block holds a value and the value 0 (C23 7.24.3.2 with 6.2.6.2: all bits zero is the value 0 of
      a character type, which has no padding); a zero-line view carries no uninitialized-result marker (the checker
      refuses both together). The same row for a wider element stays M8. (e) **A string root** (item 6 (iii)):
      `StrRoot::HeapBlock`, the counted view's call, for a pointer local **declared** with the allocation as its
      initializer; its `end` is the block's length; a pointer assigned the allocation after its declaration is not a
      root (the string call is refused, the range calls are not), and the callee's character type must be the block's
      (an `unsigned char` block is not a string for `strlen(const char *)`). A `malloc` block holds no values, so a
      string call over it fails `str_fz`'s row unless the proof holds a zero cell (a store, or `calloc`'s line). (f) **A
      counted block stored into an owner** (a structure's `CERASTES_OWNING char *` member) fails the owner rows'
      `permission` ("an owner of an array: M8"), as an `int` block does; answer 651 re-expects
      `own_payload_reject_string.c` from its first run. A unit with a counted character block beside a one-object `char`
      owner verifies both (the one-object view keeps its length 1). (g) Nothing changes for an existing program; the
      self-test case `h1a_check_char_element` flips to a lowering case (F4).
17. **`main(int argc, char **argv)`** (and `char *argv[]`; amends 0041 item 4 and 0028 item 5). It is the entry.
    `program_start` takes both and ensures, after the globals' rows: `0 <= argc`; a read share of `argv[0 .. argc]`
    with its flags and liveness (C does not say the array may be written); `argv[argc] == NULL`; each `argv[i]` below
    `argc` is a well-formed non-null pointer. Nothing is said or held about what `argv[i]` points to: `argv[i][j]` is
    `permission` ("the argument strings are not modelled"). A `main` with any other parameter list is refused
    (`unsupported_declaration`). A `requires` on `main` and a call of it stay refused.
    **The load of `argv[i]` (question 596; S61 (e)).** Without more, a load of `argv[i]` into a pointer fails the
    load row of a loaded pointer, `(t != null) ==> perm(lvloc(block_of(t)).lv) > none` (`permission`): nothing holds
    the liveness of the block `argv[i]` points to, against question 581's answer. The owner's answer (596): an
    uninterpreted **`function ARGV_LIVE(b: Block): Bool`** in `domain Block` (no axiom; printed only in a program with
    this entry); one more `ensures` row of `program_start`, `forall k :: offset_of(argv) <= k < offset_of(argv) + argc
    ==> ARGV_LIVE(block_of(argv[k]))`, a value row of the array carried like its others; and the disjunct `||
    ARGV_LIVE(block_of(t))` in the load row of a loaded pointer, in a program with this entry only (every other
    program's Viper stays byte-identical). It grants no permission: `argv[i][j]` stays `permission` (S61
    `s61_e_main_argvlive`, 2.9 s, and its twins). Not usable: a quantified liveness share per `argv[i]` (Silicon:
    "might not be injective"). **Soundness argument.** The load row exists so that a program never holds a pointer
    into storage whose lifetime has ended (C23 6.2.4 (2): such a pointer's value is indeterminate). The disjunct
    weakens it only for blocks of which `ARGV_LIVE` holds. `ARGV_LIVE` has no axiom and no body, so the only source of
    the fact is `program_start`'s `ensures`, which the lint pins row by row and no other method may state; it holds
    exactly of the blocks of the strings `argv[0 .. argc)` point to at startup. Those strings "retain their
    last-stored values between program startup and program termination" (C23 5.1.2.3.2 (2); C17 5.1.2.2.1 (2)), so
    their storage lives
    in every state of the program; no program can end it, because a `free` needs the whole block's permission and
    nothing grants any. The fact is stateless and therefore true in every later state, which a liveness fact about
    any other block would not be. Because `ARGV_LIVE` is uninterpreted, the disjunct is proved only when it holds in
    every reading of it, the one where it is true of the argument blocks alone among them, which is the reading every
    real execution gives; so it is never proved of a heap, local or freed block a real execution could load. A
    pointer equal to `argv[i]` plus an offset stays inside that block (the place rows
    are unchanged). The argument is read by the auditor before Part M's code (session 7), with the lint rows that pin
    `ARGV_LIVE` to `program_start` and the load row.
    **Amended before Part M's code (session 7, after the pre-code read Audit M0, `internal/pending/m4.6/s7/`,
    verdict PASS with seven should-fix items, all taken).** (a) **The row and its category.** The row the disjunct
    weakens is the lowering's **use row of a pointer value** (`ptr_use`, `struct_ptr_uses`: the two places that already
    carry a global block's disjunct, decision 0041 item 6), category `lifetime` (not `permission` as written above):
    the disjunct is printed in every use row **of the entry's body**, after the globals' disjuncts, and in no other
    method, so `char *s = argv[i]; s != NULL` passes in `main` and a callee given `argv` fails its own first use of
    `argv[i]` (`lifetime`, fail closed). (b) **The argument's premises.** The sentence "so it is never proved of a
    heap, local or freed block a real execution could load" holds only with three premises, each true in the code and
    each pinned: (i) every `==` and `!=` of pointers in code carries the pointer-comparison row (decision 0028 item 3,
    0037 item 12), which is unprovable for `argv[i]` against any pointer not provably in its block, because
    `program_start`'s well-formedness row for `argv[i]` gives `offset <= len` and nothing more (that row stays `<=`):
    without it a branch on `argv[0] == q`, `q` a block that later ends, would prove `ARGV_LIVE(block_of(q))`, and a
    real execution can take that branch (C23 6.5.9 (6): `argv[0]` may equal a pointer one past the end of another
    object); (ii) an equality stated by a contract is the model's identity with no row and reaches code only from a
    verified callee or a `pure` function, where it is proved (a trusted contract that states a pointer identity is an
    obligation of trusted contracts already, before Part M: listed in `internal/notes/m8.md`); (iii) `program_start` is
    called exactly once, by the entry, with the entry's own formals (a second call would hold `write` on `argv`'s
    cells): the lint pins the one call and its actuals. Must-fail tests put the disjunct against a freed heap block, a
    local array after its scope and a comparison of `argv[0]` with another block's pointer. (c) **The entry form.** The
    global-namespace, non-`static` `main` returning `int` whose parameters are exactly an `int` (top-level `const`
    allowed) and a `char **` (or `char *argv[]`, `char **const`, a typedef of these), named or unnamed; refused
    `unsupported_declaration`, home M8, beyond the list above: an array bound on `argv`, a default argument, a cerastes
    marker on a parameter (`CERASTES_OWNING char **argv` would be a write share), a C `static main` with parameters, a
    non-`int` result, a bodiless `main` with another list; and refused `unsupported_annotation` at the clause's line,
    home M8: an `ensures` of `main` that holds an atom or names `argv` (an `ensures` over `argc` and the result stays). `argc < INT_MAX` is not given (C does not exclude `argc == INT_MAX`): `argc + 1`
    in a program overflows as any `int` sum may. (d) **How the entry holds `argv[0 .. argc]`.** One synthetic clause
    `reads_range(argv, argc + 1)` in the entry's `requires` list of the VIR (`Builder::give_entry_args`, called once by
    the encoder after its own checks of `main`'s contract), never printed (the entry has no `requires` row; the rows
    are `program_start`'s); the checker admits exactly that clause, field by field, and refuses every `ensures` atom of
    the entry; the entry's place amount is a `Perm` local `amt_0`, assigned once, `write / 2`, right after the call.
    No loop invariant states `ARGV_LIVE` (Silicon keeps the fact about the values the invariants preserve). (e) **The
    lint** (item 18): `ARGV_LIVE` declared once, the first function after `lvloc`, only in a program whose
    `program_start` has the two formals, beside a closed list of `domain Block`'s functions; the 13 argument rows the
    last rows of `program_start`, compared as written, only the 13th naming `ARGV_LIVE`; the one call
    `program_start(argc, argv)` with the entry's formals, and `amt_0`; the disjunct only in the two use-row shapes of
    the entry; every other line that names `ARGV_LIVE` refused (an axiom, another method's contract, an invariant).
    (f) **As the code reports it** (Audit M, session 7): `argv[i][j]`, read or written, fails `out-of-bounds` (nothing
    is known of the string's length) and `permission` (nothing is held of its cells) at its line, not `permission`
    alone as the first paragraph says; a measure on this entry is refused at its line by the encoder. **Listed limit
    (fail closed):** an `ensures` of this entry whose expression tree is deeper than the encoder's limit (200 levels in
    the VIR: 64 nested `!` in C) is refused as if it named `argv`, whatever it names (re-read M3; pinned by
    `tests/memory/negative/main_args_reject_ensures_argc_deep.c`; a true text or no limit is owed).

**The lint, categories, tags**

18. **The lint** (record 0067). The `str_fz` blocks (item 7: one per cell field) are fixed prelude blocks and the
    only place an `exists` is admitted (item 6 (iii)'s row is their precondition);
    `LIT_<k>` constants, the read-only facts and `program_start`'s new rows (literal blocks, read-only `GB_` rows at
    their share, the entry's argument rows) are pinned row by row as its global rows are; a string parameter's ghost
    formal and rows, a shape (B) method and a vlibc helper are an ordinary formal's, method's and function's. Every
    new rule is positive identification with its mutation battery.
19. **Categories:** none new (`out-of-bounds` and `permission` gain texts). **Tags:** `string`, `byte_range` (each
    with its `diagnostics.def` line and a rejected test). **Facts:** P93, S61.

**Not built** (each refused at its C line and pinned; the plan's §1):
- **M8 (with the string in a structure):** a string behind a pointer in memory (a member, `CERASTES_OWNING char
  *name`; an element of an array of pointers; `argv[i]`'s characters); a string atom on anything but a parameter (a
  local, a global, a result: `strdup`); an atom in an `ensures` that the `requires` does not hold; a string whose
  length changes; an atom in a `pure` function, a predicate or a lemma; a string argument whose buffer the encoder
  cannot name (item 6).
- **M8:** every `<string.h>` function but the six; a byte-range argument that does not point to plain `char`; access
  to another object through a character type (0028 item 1: M7); `restrict` anywhere else; wide and UTF literals and
  their element types; the sign of `memcmp`'s and `strcmp`'s non-zero result; `malloc(n)` for a non-character
  target; `envp`. Found in session 1, not in the plan's §1 (listed deviations, refused and pinned): an array
  compound literal initialized from a string literal (Commit R); `__func__` and `__PRETTY_FUNCTION__` read as a
  value by the program's own code (P93 (a), F6: an implicit `static const char[]` local with no written initializer,
  not item 11's `const` array). `assert`'s expansion, which names one of them, stays the non-value site P93 (a)
  tells apart, accepted as today. Found in session 2 (Part A): by the consumer
  rule, a C23 `u8` literal and a C++ raw string literal initializing a character array; by Audit A's B1, a string
  initializer that a predefined, command-line, system-header or library-header macro produces, or that is parenthesized
  (`= ("abc")`) (a program's own macro is accepted since question 637). Found in session 5 (Part C1): a literal in a
  default argument; `#embed`, and `__has_embed`, `__has_include` and `__has_include_next` written in a verified file
  (question 642) or evaluated where the program steers them (item 10 (l), question 647); a literal as any pointer value item 10 does not list (question 638).
- **S15:** `const` structure objects and members, `const` array members and compound literals, a `const` array of
  structures, pointers or rows (ruling 352), `&K` of a `const` global, `static const` scalars, `owns`/`owning` of a
  `const` place, `free` of or an allocation cast to a pointer to `const`, pointer conversions that change
  qualifiers and a result that points into an argument (`strchr`, `memchr`, `strstr`), `sizeof("abc")`.

## Facts and the branches taken

**P93** (edg-backend, 2026-12-15, `internal/pending/m4.6/s1/edg-backend-report-3.md`; `--il_display` and today's
`cerastes
verify` at `b646f329`, C23 and C++20, Linux; the drafts were the vlibc side session's header and `src/string.c` at
`m4.6-string` `c0b172f`, now vlibc's `main`, read only).

| Probe | Found | Branch taken |
|---|---|---|
| (a) literals | every value site identifiable (`ck_string`: `length` with the terminator and any embedded zero, unsigned `value` bytes, `literal_kind`, `character_kind`; an argument or a pointer initializer is a `ck_address` `abk_constant` to it); each non-value site told apart by IL position; `"abc"[1]` not folded; C cuts a too-long initializer with warning #1828 | items 2, 8, 10 as written, with item 2's byte mapping and too-long refusal and item 10's identification text |
| (b) `<string.h>`, `<cstring>` | the six plain, no asm label or redirect; fortified bodies only when a program defines `_FORTIFY_SOURCE` and `__OPTIMIZE__` itself (the driver refuses both as `-D`), then `call_without_contract`; macOS needs `(memcpy)`, `(memset)`, `(strcpy)` (the side session's finding) | item 14 as written, no driver change, the parenthesized spelling admitted; **amended in session 8 for macOS** (P93 ran on Linux only; macOS's `<_types.h>` defaults `_FORTIFY_SOURCE` to 2): the driver passes `-D_FORTIFY_SOURCE=0` on macOS (item 14) |
| (c) conversions | each of `char *`↔`void *` (C implicit and cast, C++ implicit, cast and `static_cast`) is an `eok_cast` naming both types | items 12 and 15 as written |
| (d) `main` | `(int, char **)`, `(int, char *[])`, a third parameter and `(int)` are ordinary methods today, none the entry | item 17 as written |
| (e) helpers in the shim | accepted, encoded (`pf___vlibc_bytes_equal__0` and its `__wf`; `byte_same`, `byte_is` inlined by `cerastes_forall`) and verified silently, C23 and C++20; native: `inline` enough unless a native program calls a helper | item 14's helpers as written |
| (f) the draft through today's driver | refusals: `recognize_heap_shape`'s internal error for `void *` routines, `void *` types, `restrict`, the reserved-name definitions (items 12, 13, 15) and `vlibc_contracts.py` (item 14); plus F1 (a two-class character `forall` in a loop invariant: item 1's exception) and F3 (C++ needs a cast in the helper argument: item 12's cast); `size_t` counts, the measure `n - i`, the unsigned comparison and plain `char` arithmetic all accepted | items 12 to 15 as written, with items 1 and 12 amended |

**S61** (the second il-analyst, 2026-12-15, `internal/pending/m4.6/s1/il-analyst-s61-report-1.md`; Silicon at the
pins, one run at a time; 72 fixtures in `internal/pending/m4.6/s1/s61/fixtures/`, each with its `// expect:` line).
The fixtures are **hand-emitted** in the style of today's output (the encoder cannot print the atoms yet), without
0061 item 6's class rows, with no position map and not linted: the times are measurements, not guarantees.

| Spike | Found | Branch taken |
|---|---|---|
| (a) atoms | `strlen` 2.9 s (spike 3.0), five callers 5.5 s (3.9 to 4.4), `upcase` under the owned atom 3.0 s (2.7), the `unsigned char` variants verify; every twin fails at its row (a stored zero, a moved terminator, no terminator, a wrong length or ghost, an offset past the length, vacuity); the case (iii) row needs a ground term of the zero cell; `str_fz`'s text depends on the cell field | items 3 to 7 as written, the owned atom built (583's first option); item 6 (iii)'s ground-term note; item 7 one block per field |
| (b) read-only storage | `main` → `f` → `g` over a 13-byte literal 4.1 s; 16, 64, 256 bytes 4.1, 5.2, 16.6 s with one value row per byte; `"abc"` beside `"bc"`: `p + 1 == q` and `!=` both fail; a write fails `permission`; a `const` table read at a variable index 2.5 s; `"Hello, world!"[i]` verifies; a byte `b >= 128` of plain `char` is the cell value `b - 256` | items 8 to 11 as written; no quantified fallback, no per-block method, no listed limit; `LIT_<k>` a `function LIT_k(): Ref` in `domain Block` with no axiom, its facts the first `ensures` of `program_start` and the first `requires` of each holder, its read atom at `write / (L + 1)` |
| (c) the library | `memcpy` 4.5 s (its invariant needs 0042's flag row), `memset` 3.6 s for every `c` in -128 .. 255, `strcpy` 5.9 s, `memcmp` 13.5 s, `strcmp` 17.2 s, `ports.md`'s `test()` 7.0 s, `strlen` after `strcpy` 16.8 s with the user's `check` (46 s and a failure without it); `strcmp`'s guarded clause well formed; `memcmp` and `strcmp` only with the helper's two-way `ensures` (lemmas > 590 s, invariant > 110 s) | item 14 with question 597's form (Part V); no lemma in `src/string.c` |
| (d) the heap | a `calloc(n, 1)` block with the zero row, `strlen` of it (0), `free`: 3.7 s; without the zero line it fails | item 16 as written (582's first option) |
| (e) the entry | item 17's rows verify but for the load of `argv[i]` (the load row); with `ARGV_LIVE` the loop verifies (2.9 s) and `argv[0][0]` fails `permission`; a quantified liveness share is not injective | item 17 with question 596's `ARGV_LIVE` |

Two failing twins are slow (`s61_c_strcmp_vacuity_fail` 97 s, `s61_c_strcpy_strlen_nohint_fail` 46 s): the
test-mutator gives them a timeout line or leaves them out when the fixtures enter the tests. Both are left out
(session 3): the vacuity twin failed at its `assert false` in 333 s alone against the 600 s limit of a `.vpr` test,
so the full check's load would time it out; the `strcmp` twins that fail after the call cover the same claim (a
vacuous contract would make them verify); `nohint_fail` is moot after question 616's ground row.

## As built (sessions 1 to 8: Step 0, Commits R and 1 to 10, the row's close)

- **Status line.** Items 1 to 19 are built as stated above, with the amendments each item records in its own
  paragraphs: item 2 by Audit A; items 3 to 7 as built in Part B (the `str_fz` blocks per cell field, the call's
  ghost and rows); items 8 to 10 amended before C1's code ((a) to (f): one block per occurrence, holders from the VIR,
  the value sites exactly, the written-literal test) and after Audit C1 ((g) to (m)); item 9 amended in session 7
  (question 657: a held group beside a loop's place); item 11 (C2); items 12 to 15 (Part V, with question 597's
  negated `cerastes_forall` and question 616's ground row of `strcpy`); item 14 amended in session 8 for macOS (the
  driver's `-D_FORTIFY_SOURCE=0`, its soundness argument and residuals, Audits A1 and A2); item 16 (Part H); item 17
  amended before Part M's code ((a) to (f)). Every form of the plan's §1 "Not built" is refused at its C line and
  pinned with its home (M8 or S15). No wrong program that verifies is known in what this row built after the audits
  of its eight sessions (A; B, BL and their re-reads; V1, V2, Q and their re-reads; C1, C2, CL and FIX5; P; H, HL; M0,
  M, ML and re-reads M2, M3, ML2, ML3; G; L1, L1L; A1, A2, B and D of session 8), each gap they found closed fail
  closed or pinned with a home, but for the residual named below. **One unsound gap older than this row** was found by Audit M0 and is not closed at the
  close: a pointer `==`/`!=` in a trusted (bodiless) contract is the model's identity, which C's comparison is not
  (question 662; decision 0037 item 12; the owner's answer (a), redesigned in session 8 as rule P, its designs and
  probes in `internal/pending/m4.6/s8/662/`; question 663 to the owner). **And one wrong verification this row's own amendment made reachable**, of a class older
  than the row: since item 14's macOS define, a program whose own text reads `_FORTIFY_SOURCE` (`#if _FORTIFY_SOURCE >
  0`) is verified for the value 0 while the native macOS build sees 2 (residual S2; the same class as `#ifdef
  __EDG__`, which verifies a branch the native build never compiles, at the tip already): question 667 to the owner. (Closed in session 10 for the listed names: record 0011 item 4, "No configuration macro read in a verified file",
  questions 667 and 672; the names off its list stay a residual of that item.)
  Reports:
  `internal/pending/m4.6/s1/` to `s8/`.
- **Commits** (branch `m4.6`): `0b93ce06` (this record filed, Step 0), `d27523d1` Commit R (the homes in messages and
  comments), `7f1b1e35` Commit 1 (Part A), `f6d265da` Commit 2 (Part B), `e49cf210` Commit Q (question 597),
  `3d170ba3` Commit M (question 624: a program macro inside a trusted file), `91cc5de9` Commit 3 (Part V, V1),
  `d6e205af` Commit 4 (Part V, V2), `ef290f69` (question 628), `e51c70e7` Commit 5 (Part C1), `96cf3b3e` (questions
  633, 634), `5d548ed7` Commit 6 (Part C2), `47b187d3` (question 649's pins), `ae5359e0` Commit 7 (Part P), `b6950935`
  Commit 8 (Part H), `0ef16977` Commit 9 (Part M), `f7524d0b` (question 657), and in session 8 `f546079c` (the VIR
  self-test cases the Linux nightly refused), `9a298425` (the macOS fix: item 14's amendment; answers 660, 661, 656),
  `8099ef4c` (the owner's defaults 3 and 4: CI timeouts to the long tier, ubuntu-24.04 exclusions), `1e4a48da` Commit 10
  (Part D: the pages and the tutorial chapter "Strings"), and the close; the CI and lint commits between them are in
  `git log --grep 'M4.6'`.
- **Question 657's listed limit is wider than item 9's parenthesis** (Audit D2, session 8, probes
  `internal/pending/m4.6/s8/audits/d2/`): a function that reads a literal (or calls one that does) and lends an
  `owns(*p)` place of its own parameter to a callee that gives it back ends in an internal check (exit 3), with no loop,
  for an `int` cell and a `const char *` cell; and a rows parameter lent to `strcpy` beside a literal (Audit A2). Fail
  closed; stated on `memory.adoc`; a fix is the next session's to weigh (handoff).
- **Session 9** (2026-12-20/21, the owner's answers to questions 663, 668, 669 and 670): `d73ea998` (question 663:
  decision 0037 item 12 amended, rule P, outside this record) and `3ed5d389` (question 668: item 9's amendment
  "Amended in session 9", with question 670's pointer-local copy; decision 0038 item 9's lint line).
- **Sessions:** nine, against the plan's "eight, likely nine" and the row's 1 (2); ten accepted (question 627).
- **Listed limits** (each fail closed, pinned as it behaves): `internal/notes/m8.md` "Added by the planning of M4.6",
  "Added by M4.6 session 4", "session 5", "From M4.6 session 7" and "From M4.6 session 8"; `internal/notes/s15.md`;
  `internal/notes/m4.8.md` (the lint's).

## Consequences

- A C string is verifiable where it is a parameter: `cerastes_string` and `cerastes_owns_string` over a range whose
  length the encoder supplies at every call, with no magic wand (S14 stays after this row) and no axiom; a string
  behind a pointer in memory (a member, `argv[i]`'s characters, an array of pointers) needs the length stored beside
  the pointer or a predicate with a wand: M8.
- Read-only static storage (literals, `const` arrays of integers and characters) is a block held at a fixed share
  from `program_start` with its bytes as value rows in every holder; S15 builds the rest of `const` on it.
- vlibc's `<string.h>` has six contracts whose `vlibc_` bodies cerastes verifies in its own check (a departure from
  record 0048's "in vlibc's CI", question 590); a routine whose signature has `void *` is read as a byte range of
  plain `char` (shape (B)); `restrict` is accepted only on a trusted library declaration whose `restrict` parameters
  all have atoms.
- `main(int argc, char **argv)` is the entry with its pointer array readable; the argument strings are not modelled.
- On macOS the verifier reads the unfortified `<string.h>` that the native build fortifies; the divergence is sound for
  the contracted calls and is a residual for a program's own text that reads `_FORTIFY_SOURCE` (with `__EDG__`,
  `__OPTIMIZE__` and GCC's own `_FORTIFY_SOURCE` on Linux: refused since session 10 for a closed list of names
  (record 0011 item 4, `config_macro_read`; the feature-test and instruction-set macros stay a residual).
- Process: a VIR self-test case's description is its `.vpr`'s first line and the harness reads header keys there (the
  self-test now refuses such a description); a case's expectation is checked against every error Silicon reports, not
  the first only; the nightly in parts is the first check to run the VIR stage of every Linux profile.

*2026-12-25, amended by 0078 item 2 (S15, Part L): item 11 (a) and (f) — a local `const` array is no ordinary local array any more: its cells are held at `write / 2` from the end of its initialization to its scope exit. Reads, folded reads and lends are unchanged.*

*2026-12-25, amended by 0078 item 3 (S15, Part C): items 3 and 11 (c) — `cerastes_owns_string(s)` over a pointer to `const` is accepted and asks `write`; the address of a `const` array or of a literal behind a written cast that only drops `const` is its address, at the same places.*

*2026-12-26, amended by 0078 items 4 and 6 (S15, Part G1): items 9 and 11 (b) and (c) — a read-only block may be one cell: a `const` integer, `bool`, enumeration or function pointer of static storage whose address code takes. Its group is the two permissions at `write / 2`, the flag, the value and the liveness at `write / 2`, once per block; its places are those of item 11 (c), a read through `&K` and a null test. `&K` of an array stays refused.*

*2026-12-26, amended by 0078 items 5 and 6 (S15, Part G2): items 9 and 11 (b) to (d) — a read-only block may be a structure: a group per leaf and one liveness row for the block. A contract of a function that holds it may read a member or an element of a member array, with (b)'s exceptions; the contract's own well-formedness knows a scalar member's value (not an element's).*

*2026-12-28, amended by 0078 item 11 (S15, Part P): items 9 and 11 (c) — naming a pointer global whose initial value is a read-only block's address makes a function a holder of the block; `gp == K` is accepted between that pointer and its own block, in code, a contract and a loop clause.*
