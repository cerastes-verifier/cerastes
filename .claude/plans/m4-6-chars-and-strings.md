# M4.6 Chars and strings (eight sessions, likely nine): plan

Planned 2026-12-15, approved by the owner the same day.

## Context

M4.5f3 is closed (record 0074). This row (`plan.md`, "The order of what is left", row 1) makes C strings
verifiable: **string atoms** over a zero-terminated buffer of unknown length, **string literals** and `const`
arrays as read-only static storage, **vlibc's `<string.h>`** (six contracts and their verified implementations),
heap `char` buffers, `main(argc, argv)` as the entry, the ports of VeriFast's `strlen.c`, `memcpy.c` and
`memcmp.c`, and the tutorial chapter on strings.

**What the planning found** (two read-only surveys of the tree at `ba090a85`; no spike was run, the encoding's
spike is `internal/pending/m4.5f3/planning/spike-str.md`):
- **Character storage is mostly accepted today and unpinned:** arrays, ranges and pointer arithmetic take any
  integer element (`array_vtype`, `range_pointee_ok`, `pointer_pointee_ok`); plain `char` shares `signed
  char`'s cell field (`v_schar`), `unsigned char` has `v_uchar` (`cell_suffix`, `lower.cpp`). Refused: a counted
  allocation of characters, an array initialized from a string, every literal, every `const` array.
- **`memcpy` and `memcmp` cannot get a contract today:** a routine trusted from vlibc whose signature mentions
  `void *` must be an allocation or a deallocation, else an internal error (`recognize_heap_shape`); glibc
  declares `memcpy` with `__restrict`, and every `restrict` parameter is refused (question 332).
- vlibc's contract text uses only reserved identifiers and `vlibc_<name>` repeats `<name>`'s contract token for
  token; a quantifier as an operand of `==` is refused (record 0061, M4.8): a content clause needs helper
  functions inside vlibc's header. `vlibc_contracts.py` refuses any `#undef` in a shim although records 0030
  and 0046 planned `#undef`s for `_FORTIFY_SOURCE`. vlibc's CI builds no verifier; to its ordinary compilers
  every contract macro expands to nothing, so vlibc's native half needs nothing from this row's sessions.
- A `main` with parameters is an ordinary function today (no `program_start`). There is no wrapping cast
  (record 0022 item 7), so "compare as `unsigned char`" is written arithmetically.

**Settled with the owner** (`internal/questions.md`, "The planning of M4.6"; every option was fail closed):
- **2026-12-14 (M4.5f3 session 4):** a string of unknown length is **a range with a length the encoder supplies**
  (`spike-str.md`, S2a+). No magic wand: S14 stays after this row. A string inside a structure stays refused.
- **580** `const` **arrays** are built here on the literal's storage; the rest of question 78 is a new flat row
  **S15 `const` objects** (`internal/notes/s15.md`).
- **581** `main(int argc, char **argv)` is the entry and `argv[0..argc]` is readable as pointers; the argument
  strings are not readable (M8).
- **582** heap `char` buffers are built: `malloc(n)`, `malloc(n * sizeof(char))`, `calloc(n, 1)`.
- **583** a second atom `cerastes_owns_string(s)`: the function may write the characters and gives back a string
  of the same length. A length that changes is M8.
- **584** six functions get contracts and verified bodies: the row's four, `strcpy` and `memset`.
- **After the approval (the owner, 2026-12-15): the vlibc repository's half is a side session,**
  `.claude/plans/m4-6-vlibc-string.md`: the six bodies, their run tests and the header with draft contracts, on
  the branch `m4.6-string` of the vlibc clone, outside these sessions. Part V takes that branch over (§0, §4).

**Settled by the planner, for the owner's review** (585 to 594, each fail closed, logged the same place): the
ports are renamed (585); content clauses use reserved-name `pure` helpers with bodies in vlibc's header (586); a
`void *` byte range is read as plain `char` (587); `restrict` is accepted on a trusted library declaration whose
`restrict` parameters all have atoms (588); the length bound is a row of the atom, no block-length fact and no
axiom (589); vlibc's sources are verified by cerastes's own check, not by vlibc's CI, a departure from record
0048 (590; corrected the same day: no push order follows from it); the atoms stand on parameters only (591);
`sizeof("abc")`, `static const` scalars and wide literals go to S15 or M8 (592); a `main` with any other
parameter list is refused (593); the must-fail twins of vlibc's bodies run through a test-only option of the
driver (594).

Record **0075 (Chars and strings)**, or the next free number, is filed by session 1 from §2 before code
(invariant 6); from then on the record wins over this plan.

**Size:** seven sessions are laid out in §3 to §6; Parts B and V are each planned larger than one session's ten
hours since answers 583 and 584, so the row is **eight sessions, likely nine**, against the row's 1 (2) (the owner
chose the scope knowing the core alone is five). This plan is about 48 KB against the 40 KB budget because §2
carries a record with five subjects (M4.5f3's plan was 48 KB for three).

## 0. Start (session 1)

- **The owner's commands:** merge and push (`git -C /home/mborland/Documents/cerastes/cerastes merge --ff-only
  m4.5f3`, push `main`), then `git -C /home/mborland/Documents/cerastes/cerastes worktree add
  .claude/worktrees/m4.6 -b m4.6 main`, then `cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
  && claude --agent orchestrator --model opus --effort xhigh`, first message `M4.6, session 1, from Step 0
  (.claude/plans/m4-6-chars-and-strings.md)`. Later sessions: the same worktree, `M4.6, session <n>, from Part
  <X>` as the handoff says.
- **CI first** (handoff §3): read the run the owner's push started before anything else.
- **Worktree** `.claude/worktrees/m4.6`, branch `m4.6`; no submodules and no build yet (Step 0). Session
  directory `build/m4.6/s<n>`. **EDG:** no fork work; the pin stays `f6ef17b29e`; an EDG change is a stop.
- **vlibc.** Its working clone is `/home/mborland/Documents/cerastes/vlibc` (the submodule's `local` remote:
  `scripts/vlibc_tree.py`). **Until Part V** the side session owns its branch `m4.6-string`
  (`.claude/plans/m4-6-vlibc-string.md`; its report: the clone's `build/m4.6-string-report.md`) and no agent of
  these sessions writes in the clone. **From Part V on** the vlibc-owner alone does: it takes the branch as it
  stands (finished or not; absent: it does that file's work itself), and `main` gets the result by fast-forward.
  cerastes builds against an unpinned vlibc with `CERASTES_VLIBC_SRC` in a second cerastes worktree
  `.claude/worktrees/m4.6-vlibc` (its own `build/`). Commits there are local, without attribution.
- **The push order** (the owner pushes; the handoff states the step that is due): vlibc's `main` first, then
  cerastes with the new pin (CI fetches the submodule from `origin`). vlibc's `CERASTES_COMMIT` moves only if a
  vlibc file uses a macro newer than the commit it names (`CERASTES_LEMMA`), and then to a commit already on
  cerastes's pushed `main`. A box lane gets bundles for what is not pushed.
- **Read at start (about 111 KB, measured; later sessions read record 0075 in place of the records below):**
  this plan; `internal/handoff.md`; `internal/notes/m4.6.md`; `spike-str.md` sections "S2a", "S2a+" and "Cross-cutting
  findings"; record 0041 items 4 and 12; record 0046 items 3, 4, 6 and 8; record 0047 item 2; record 0048 items
  2 and 5; record 0060 items 3, 6 and 12. Record 0061 item 3, record 0065 items 13, 14 and 16 to 19, record 0064
  item 19, record 0022 item 7 and `ports.md` section 3 go to the briefings of the agents that need them.
- **Tests** on this workstation; the full check the fastest way (handoff §4). **Builds:** `flock
  build/m4.6/build.lock cmake --build build/cmake`.
- **Machine limit (handoff §4): 12 concurrent verifier runs in all.** Shares: test-mutator 5, il-analyst 3, the
  second il-analyst 1, edg-backend 1, lint-owner 1, vlibc-owner 1; the auditor 4, only while no `run_tests.py`
  or `viper_mutate.py` run is active.
- **Advisor checkpoints:** before record 0075 is filed; before Commits 2, 3, 5 and 9; before each close.
  **Audits early. A part not started by hour 10 opens the next session.**

## 1. Scope, with each form's consumer

**The consumers:** **(P)** the owed ports `tutorial_solutions/strlen.c`, `memcpy.c`, `memcmp.c` (VeriFast at
`0fb63506`; quoted in `ports.md` section 3); **(V)** vlibc's `<string.h>` and its implementations (record 0048,
this row's scope sentence); **(O)** the owner's answers 580 to 584 and of 2026-12-14; **(T)** the tutorial
chapter (record 0049 item 4).

| Form built | Consumer |
|---|---|
| Character arrays, ranges, pointer arithmetic and quantifiers, pinned; `size_t` counts pinned; an array initialized from a string literal | P (`char buffer1[7] = "Hello!"`), V |
| The atoms `cerastes_string(s)` and `cerastes_owns_string(s)` on a parameter, the term `cerastes_strlen(s)`, the encoder-supplied length at a call | P (`strlen.c`), V (`strlen`, `strcmp`, `strcpy`), O (583), T |
| A string literal as an argument, as a pointer local's value, subscripted; its read-only storage and implicit atom | P (`strlen("Hello, world!")`), T |
| `const` arrays of integers and characters: local, global, `static` local | O (580) |
| A byte-range library routine (`void *`), `restrict` on a trusted library declaration | V (`memcpy`, `memcmp`, `memset`, `strcpy`) |
| vlibc's `<string.h>`: six contracts, three helper functions, the six `vlibc_` twins and their bodies; the rule for vlibc's own sources | V, O (584) |
| A counted heap block of characters, `calloc`'s zero line for it | O (582), T |
| `main(int argc, char **argv)` as the entry with its pointer array | O (581) |
| The three ports as tests; the pages; the chapter "Strings" | P; invariant 8; T |

**Not built: each refused at its C line and pinned, with this home.**
- **M8 (with the string in a structure; the owner, 2026-12-14):** a string behind a pointer in memory (a member,
  `CERASTES_OWNING char *name`: pin `own_payload_reject_string.c`; an element of an array of pointers; `argv[i]`'s
  characters); a string atom on anything but a parameter (a local, a global, a result: `strdup`); an atom in an
  `ensures` that the `requires` does not hold; a string whose length changes (583); an atom in a `pure`
  function, a predicate or a lemma; a string argument whose buffer the encoder cannot name (item 6).
- **M8:** every `<string.h>` function but the six (a call stays `call_without_contract`; `memmove`, `strcat`,
  `strncpy`, `strncmp`); a byte-range argument that does not point to plain `char`; access to another object
  through a character type (0028 item 1: now M7); `restrict` anywhere else; wide and UTF literals and their
  element types; the sign of `memcmp`'s and `strcmp`'s non-zero result; `malloc(n)` for a non-character target;
  `envp`.
- **S15 `const` objects:** `const` structure objects and members, `const` array members and compound literals, a
  `const` array of structures, pointers or rows (ruling 352), `&K` of a `const` global, `static const` scalars,
  `owns`/`owning` of a `const` place, `free` of or an allocation cast to a pointer to `const`, pointer
  conversions that change qualifiers and a result that points into an argument (`strchr`, `memchr`, `strstr`),
  `sizeof("abc")`.
- **Inside the row:** a form a later part builds is refused until its part lands, with a message naming it.

**Flips (pre-approved; any other `expect:` line that would change is a stop).** The test-mutator lists each
group's files by rule in Step 0; a pin the rule misses is a stop.
- **F1 (Commit R, string-only):** every message, comment and page sentence that names M4.6 for a form this row
  does not build names its home above (`grep -n 'M4\.6' src/ tests/ doc/`: `encode.cpp`'s sites, `check.cpp:1270`
  and `:3703`, the test comments, `memory.adoc:2672`). Proof: `rejections.py --base` and
  `internal/pending/m4.5f5/s4/tools/rejtexts.py`.
- **F2 (Part A):** `array_reject_string_array.c` and the global and `static` twins of its rule are retired for
  positives.
- **F3 (Part C):** `reject_string_literal_pointer.c`; the pins of a `const` array that is local, global or a
  `static` local (`array_reject_const_array.c`, the `const` line of `global_array_reject_qualifiers.c`, the array
  case of the `static const` pins). `reject_string_constant.c` (`(long)"abc"`), `reject_sizeof_string.c` and the
  row-parameter pins keep their lines.
- **F4 (Part H):** `reject_malloc_count_char.c`, `heap_array_signed_char.c`, `heap_array_unsigned_char.c`, the
  character cases of the bare `malloc(n)` and `calloc(n, 1)` pins, the self-test case `h1a_check_char_element`.
  `own_payload_reject_string.c` keeps its `expect:` line (refused now by the payload rule).
- **F5 (Part M):** none pinned; the backstop `check.cpp:1270` changes.
- **No other existing program's Viper changes:** every new row is printed only for a program that uses a string
  atom, a literal read as a value (item 8), a `const` array, `<string.h>`, a counted character block or a `main`
  with parameters.

## 2. Record 0075: rule text (revised only by the tables below and the audits)

**Characters (Part A)**

1. **Character cells.** `char`, `signed char` and `unsigned char` as the element of an array (local, global,
   `static`, member), of a range atom, of pointer arithmetic and of a quantifier's reads are records 0059 to
   0065's rules unchanged; plain `char` is signed on every supported target and shares `signed char`'s cell. A
   `size_t` or other unsigned count of a range, a quantifier or a measure is 0060 item 3's rule unchanged. Part
   A pins each with a twin and encodes nothing new. A plain `char` index stays refused (`char_subscripts`).
2. **An array initialized from a string literal:** `char s[] = "abc";` and `char s[N] = "abc";` for a local, a
   global and a `static` local of the three character types are the braced list of the literal's bytes, the
   terminator when it fits (C) and zeros after it (0059 item 4, 0063's initializers).

**The string atoms (Part B)**

3. **`cerastes_string(s)`** (`<cerastes.h>`; `cerastes::string(s)` in C++) is an atom of a function's
   `requires`, over a pointer parameter `s` to a character type that the function never assigns; in the
   `ensures` it stands only to give the same parameter's atom back. It says: there is a length `n`, **the
   function's ghost length of `s`**, with `0 <= n`, `n + 1 <= SIZE_MAX`, the function reads `s[0..n]` (exactly
   `cerastes_reads_range(s, n + 1)`: a read share, the flags, the block's liveness), `s[n] == 0`, and no `s[k]`
   below `n` is 0. **`cerastes_owns_string(s)`** (question 583; `s` not a pointer to `const`) is the same with
   `cerastes_owns_range(s, n + 1)`, and its `ensures` form **restates both value rows for the same `n`**: the
   function proves the terminator is where it was and that it stored no zero before it. One atom per parameter,
   and no other atom on that parameter.
4. **`cerastes_strlen(s)`** is an annotation term of type `size_t`: the ghost length of a parameter whose string
   atom the function's `requires` holds. It stands after that atom in the `requires`, in the `ensures` (the
   entry's value, which item 3 keeps), a loop invariant, a `check`, a measure, ghost code, and as a range's or a
   quantifier's count alone or with a constant or parameter added or subtracted (amends 0060 item 3). It
   carries `size_t`'s range by the atom's bound row. Any other operand is refused (tag `string`).
5. **In Viper** each string parameter adds one ghost formal `sl_<p>: Int`; the atom is the rows of `spike-str.md`
   "S2a" with the bound row in place of the spike's block-length `requires` (question 589: no block-length fact,
   no axiom). Inside the function the atom **is** the range `(s, sl + 1)` for every rule of records 0060, 0061
   and 0065: element reads and writes, loop places, quantifiers (0065 item 14's `cerastes_old` form included), a
   range lent to a callee. The read atom's `ensures` gives back the permissions and the liveness and does not
   restate the two value rows (sound: it is weaker, and the caller keeps a share of every cell; `spike-str.md`,
   cross-cutting finding 2); the owned atom's restates them, and they are all its caller learns about the
   characters.
6. **At a call**, for each string parameter the encoder supplies the ghost from the shape of the argument `e`
   (array-to-pointer and qualification conversions peeled); the user writes nothing:
   (i) a string literal, or a pointer into one at a constant offset: the constant length from there;
   (ii) the caller's own string parameter `p`: `sl_p`; `p + i` or `&p[i]`: `sl_p - i` with the row
   `0 <= i && i <= sl_p`;
   (iii) a named array, a range parameter of the caller's contract, a read-only block (items 8 and 11) or the
   owner of a counted heap block, with or without an offset: `str_fz(B, off(e), end) - off(e)`, `end` that
   object's end, with the row "some element of `e[0 .. end)` is 0" at the call (category `out-of-bounds`: "the
   buffer passed as a string is not shown to hold a terminator");
   (iv) a pointer local that record 0065 item 13 ties to one of these, or one initialized from one of them and
   never assigned: its root's rule at the local's offset.
   Any other argument is refused at the call (`string`: "cerastes cannot tell which buffer holds this string"),
   M8. The share lent is the range call's (0060 item 6); the owned atom needs `write`.
7. **`str_fz(B, i, hi)`**, a prelude function with a fixed text, printed only in a program with a case (iii)
   call: the least index at or after `i` below `hi` whose cell is 0; it requires a wildcard read of `[i, hi)` and
   that such a cell exists (`spike-str.md`, "S2a+"). No axiom and no `inhale`.

**Read-only static storage (Part C)**

8. **A string literal read as a value is an object** of static storage that no program may write. Only a
   literal at one of item 10's places makes a block; a literal in an `assert`'s expansion (record 0015), a
   `static_assert` message, an attribute's argument or an unevaluated operand makes none, and a program with
   only those keeps its Viper. Each distinct byte content is one **literal block**: a pointer constant `LIT_<k>`
   at an unknown offset of an unknown static block, long enough for its bytes and terminator (C23 6.4.5: two
   literals may share or overlap storage, so nothing about their addresses is provable beyond what their
   contents force). `program_start` hands the program the share `write / (L + 1)` of each of its cells and of
   its liveness, `L` the number of literal blocks, and nothing ever hands out more: any overlap stays
   consistent, and a write through any pointer into a literal is `permission` ("writes to a string literal").
   The block's pure facts travel as 0041 item 4's global facts do (hypotheses the caller discharges, never
   axioms).
9. **Who holds it** (0041 item 12's implicit atom, as a read). A function whose body or annotations name a
   read-only block holds an implicit read atom on it in its `requires` and `ensures`, and so does every function
   that reaches one through the encoder's call edges; `main` holds them from `program_start`. The atom carries
   the block's **bytes** (value rows, their form by S61 (b)), so every holder knows what the literal says. A
   missed edge is `permission` at the call, never a proof. A `pure` function, a predicate or a lemma that names
   a read-only block is refused (M8).
10. **Where a literal may stand:** as an argument for a string parameter (item 6 (i)) or a read range (the
    literal's extent); as the initializer or assigned value of a pointer local to a character type; subscripted,
    with the bound row; compared with a null constant. As any other pointer value it is a constant `Ref` whose
    holder knows nothing more (a literal read back from memory or returned by a callee is not readable there:
    `permission`, fail closed; M8).
11. **`const` arrays** (question 580). An array whose elements are `const` integers or characters, with an
    initializer: (a) **a local** is an ordinary local array, as a `const` scalar local is an ordinary cell today
    (a write is the front end's error; a laundering conversion is refused by 0040 item 2); (b) **a global or a
    `static` local** is a read-only block: a `GB_` block as 0063's (unique: a declared object is distinct from
    every other), its cells held at `write / 2` from `program_start`, with item 9's implicit atom and value
    rows; its initializer is a braced constant list or a string literal. It is subscripted, measured by `sizeof`
    and decays to a pointer to `const` for a read range or a string parameter. Everything else `const`: S15.

**The library (Part V)**

12. **A byte-range routine** (amends 0047 item 2: shape (B) beside (A) and (D)). A routine trusted from vlibc
    whose signature mentions `void *` and whose contract names every `void *` parameter in exactly one range atom
    is read with each such parameter as a pointer to plain `char`, in its atoms, its quantifier and helper
    arguments and in `__r == __p` for a `void *` result. At a call each such argument is an expression of type
    pointer to plain `char` before its conversion to `void *`; any other pointee is refused at the call (tag
    `byte_range`), M8. The call is then an ordinary call (no typed view); a `void *` result is discarded or
    converted back to a pointer to plain `char`. Any other contract on such a routine stays the internal error.
13. **`restrict` on a trusted library declaration** (settles question 332 for this case; amends 0064 item 19),
    in C's spelling and in the C++ headers' `__restrict`. A `restrict`-qualified pointer parameter of a routine
    trusted from vlibc is accepted when every such parameter is named by an atom of the contract. What
    `restrict` demands of the caller then follows from the atoms: the routine modifies only memory an owning
    atom gives it, and no other atom of the same call can cover memory that one atom owns. A user's declaration
    or definition with `restrict` stays refused (M8).
14. **vlibc's `<string.h>`** (the shim `include/vlibc/string.h`, built as `stdlib.h` is). Contracts, each with its
    tag: `memcpy(dest, src, n)`: `owns_range(dest, n)` with `must_init`, `reads_range(src, n)`; the same back,
    `cerastes_forall(__vlibc_byte_same, dest, src, n)` and `__r == dest`. `memset(s, c, n)`: `owns_range(s, n)`
    with `must_init` and `c` in the range a character can take back (S61 (c)); it back,
    `cerastes_forall(__vlibc_byte_is, s, c, n)` and `__r == s`. `memcmp(s1, s2, n)`: both read; both back and
    `(__r == 0) == __vlibc_bytes_equal(s1, s2, 0, n)`. `strlen(s)`: `cerastes_string(s)`; it back and `__r ==
    cerastes_strlen(s)`. `strcmp(s1, s2)`: both strings; both back and `(__r == 0) == (cerastes_strlen(s1) ==
    cerastes_strlen(s2) && __vlibc_bytes_equal(s1, s2, 0, cerastes_strlen(s1)))`. `strcpy(dst, src)`:
    `cerastes_string(src)`, `owns_range(dst, cerastes_strlen(src) + 1)` with `must_init`; both back,
    `cerastes_forall(__vlibc_byte_same, dst, src, cerastes_strlen(src) + 1)` and `__r == dst`. The helpers are
    `CERASTES_PURE` functions with bodies in the shim under reserved names (`__vlibc_byte_same(k, a, b, n)`,
    `__vlibc_byte_is(k, s, c, n)`; `__vlibc_bytes_equal(a, b, i, n)`, recursive from the front, measure `n - i`),
    verified like user code (0046 item 3). The six `vlibc_<name>` repeat the contracts (0048 item 2).
    `_FORTIFY_SOURCE` and platform redirects: by P93 (b)'s table. `vlibc_contracts.py`,
    `check_vlibc_headers.sh` and `tests/vlibc/trusted_contracts.txt` follow.
15. **vlibc's own sources** (settles 0048 item 5). A file under `<vlibc>/src/` is a **vlibc source file**: it is
    verified like user code (C23 only: libvlibc is compiled as C), and in it, and nowhere else, the definition
    of a reserved `vlibc_<name>` is accepted and verified against the contract of its declaration in vlibc's
    header. The definition of a byte-range routine reads its `void *` parameters as item 12 does, and there a
    `void *` parameter converts once to a pointer to plain `char` and to nothing else. `src/string.c` defines the
    six functions in index form over plain `char`; `memcmp` and `strcmp` order by the unsigned value, written
    arithmetically (record 0022 item 7). They are verified by cerastes's own check (tests under `tests/vlibc/`
    that include the source), at the pinned commit (question 590). **Must-fail twins** (invariant 2): a copy of
    each body with one seeded fault under `tests/vlibc/negative/`, run through a self-test option of the driver
    that reads the test's own directory as a vlibc source directory (as `silicon_timeout` is one); the record
    argues that the option cannot weaken a proof (a definition is still checked against the header's contract,
    and every other unit trusts only that contract).

**The heap (Part H), the entry (Part M)**

16. **A counted block of characters** (lifts 0065's `char` row; amends its items 16 to 19 as narrowed).
    `malloc(n)`, `malloc(n * sizeof(T))`, `calloc(n, 1)` and `calloc(n, sizeof(T))`, `T` a character type, whose
    result initializes or is assigned to a pointer to `T`: the n-slot block of 0065 with a character element;
    `calloc` adds the zero line (every element initialized to 0, one quantified row). `free`, loops and borrows as
    for an `int` block; the block is a range for calls (item 6 (iii)). `malloc(n)` for any other target: M8.
17. **`main(int argc, char **argv)`** (and `char *argv[]`; amends 0041 item 4 and 0028 item 5). It is the
    entry. `program_start` takes both and ensures, after the globals' rows: `0 <= argc`; a read share of
    `argv[0 .. argc]` with its flags and liveness (C does not say the array may be written); `argv[argc] ==
    NULL`; each `argv[i]` below `argc` is a well-formed non-null pointer. Nothing is said or held about what
    `argv[i]` points to: `argv[i][j]` is `permission` ("the argument strings are not modelled"). A `main` with any
    other parameter list is refused (`unsupported_declaration`). A `requires` on `main` and a call of it stay
    refused.

**The lint, categories, tags**

18. **The lint** (record 0067). `str_fz` is one fixed prelude block and the only place an `exists` is admitted;
    `LIT_<k>` constants, the read-only facts and `program_start`'s new rows (literal blocks, read-only `GB_`
    rows at their share, the entry's argument rows) are pinned row by row as its global rows are; a string
    parameter's ghost formal and rows, a shape (B) method and a vlibc helper are an ordinary formal's, method's
    and function's. Every new rule is positive identification with its mutation battery.
19. **Categories:** none new (`out-of-bounds` and `permission` gain texts). **Tags:** `string`, `byte_range`
    (each with its `diagnostics.def` line and a rejected test). **Facts:** P93, S61.

**P93 (edg-backend, Step 0; `--il_display` and today's `cerastes verify`, C23 and C++20, on this platform;
macOS is seen only in CI).**

| Probe | Outcome → what is built |
|---|---|
| (a) a string literal as an argument, a pointer initializer (local, global), an array initializer (local, global, `static`; exact fit, shorter, longer), `"abc"[i]` with a constant and a variable `i`, adjacent literals, an embedded zero, `u8`, `L`, `u` forms; and where it is no value: `assert`'s expansion, `static_assert`, an attribute argument, `sizeof` | bytes and length positively identifiable at each value site, and each non-value site told from them → items 2, 8 and 10; a use the front end folds to a constant → accepted as that constant; a value site with no identification → that site stays refused, pinned, M8; a non-value site that cannot be told apart → stop |
| (b) `<string.h>` and `<cstring>` through a draft shim: the six declarations (qualifiers, attributes, asm labels, `noexcept`, inline or fortified bodies, builtin folding of a call on a literal), with and without `_FORTIFY_SOURCE` | plain declarations → item 14 as written; a fortified or macro form active under the driver's options → the driver passes `-D_FORTIFY_SOURCE=0` and a program's own definition of it is refused; a spelling the ordinary compilers need in the shim (a name in parentheses, or an `#undef`: the side session's report, vlibc's CI for macOS) → `vlibc_contracts.py` admits exactly that spelling for exactly the names the shim then declares; an asm label on one of the six → stop and ask |
| (c) `char *` to `void *` at a call, `void *` to `char *` in a body (C and C++ spellings) | each a conversion node that names both types → items 12 and 15; else stop |
| (d) `main(int, char **)`, `char *argv[]`, a third parameter | the parameters as ordinary ones → item 17; else stop |
| (e) a `CERASTES_PURE` function with a body in the shim (0046 item 3's discretionary errors); the three helpers compiled natively in two units of one program under the header check's flags, gcc and clang, C and C++ | accepted, verified and silent → item 14's helpers; refused or a diagnostic no spelling removes → stop and ask (on offer: built-in `cerastes_` spec functions) |
| (f) the draft shim and a draft `src/string.c` through today's `cerastes verify`, with item 3's atoms replaced by ranges with a count: every refusal listed (`size_t` counts in a range, a quantifier and the measure `n - i`; `void *` on a definition; `__restrict`; the unsigned comparison) | each refusal is one items 12 to 15 lift, or a form item 1 says is accepted (a finding, fixed in Part A) → as written; any other refusal → a record item with the advisor, or stop |

**S61 (the second il-analyst, Step 0; Silicon in emitted form; fixtures for `tests/viper-smoke/memory/s61_*.vpr`
with twins, committed by the test-mutator; `spikes/str/` has the starting files).**

| Spike | Outcome → what is built |
|---|---|
| (a) item 5's atoms with the bound row; `strlen` in index form; callers of cases (ii) and (iii); the spike's `upcase` under the owned atom with its two invariants and the restated rows | verify within twice the spike's times, twins fail at mapped rows (a stored zero, a moved terminator) → items 3 to 7; the owned atom alone fails → it is not built, the owner is told, 583 falls back to its second option; else stop and ask |
| (b) item 8's block through `main` → `f` → `g`, `g` reading it and calling `strlen` (13); per-cell value rows at 16, 64 and 256 bytes; `"abc"` beside `"bc"`; a write; a `const` table read at a variable index | all verify, 64 bytes within 30 s, `p + 1 == q` neither proved nor refuted, the write fails → items 8 to 11; too slow → one quantified row over a constant sequence (0074's prelude); still too slow → the value rows only in the functions that name the block, from a trusted bodiless method per block (a tagged trusted contract argued in the record: nobody ever holds the missing share), the auditor's read first; over 120 s at 256 bytes in every form → a longer literal or `const` array is refused (a listed limit) |
| (c) item 14's helpers and contracts: the six bodies, a caller of each, `ports.md`'s `test()` (`buffer2[5] == '!'`), `strlen` after `strcpy`; `memset`'s value for `c` from -128 to 255 | verify → item 14; `strcmp`'s guarded clause not well formed → the helper takes both lengths; a body needs a lemma → the lemma is written in `src/string.c` (0074 item 16); a contract no body meets → stop and ask |
| (d) a counted character block from `calloc` with the zero row, then `strlen` of it (0) | verifies → item 16; else `calloc`'s line stays M8 (question 582's second option) and the owner is told |
| (e) `program_start` with item 17's rows; a loop over `argv[i]`; `argv[i][0]` | the loop verifies and the read fails `permission` → item 17; else stop and ask |

## 3. Session 1: Step 0, Commit R, Part A

Hours: Step 0 with P93 and S61 to 4; record 0075 filed by 5; Commit R by 6; Part A to its audit by 9.

**Step 0.** edg-backend: the submodules with `--reference`, `scripts/bootstrap.sh`; the baseline into
`build/m4.6/s1/base` (`scripts/regen_vpr.py`, the VIR self-test, `scripts/rejections.py`); P93. The second
il-analyst: S61. test-mutator: the Flips' lists by rule; a grep that no test defines or declares one of the
twelve names or a `__vlibc_` name; Part A's tests pre-registered. lint-owner: every lint case that asserts a
rule item 18 changes. The orchestrator files record 0075 when P93 and S61 are in (advisor first). If the side
session's branch and report are there, P93 (b), (e) and (f) read its header and `src/string.c` as their drafts
(read-only: `git -C <clone> show m4.6-string:<path>`), and its fortify finding enters (b)'s table.

**Commit R (F1).** Each owner rewords its own files; proof as F1 says; read with Audit A. `plan.md` and the
notes already name S15.

**Part A: characters (items 1 and 2).** edg-backend: item 2 at `encode.cpp`'s string-initializer sites.
il-analyst: only if a pin fails. test-mutator: about 50 files (`tests/memory/char_*.c`): each accepted form of
item 1 for the three types with a twin at its row (a local, global, `static` and member array; `owns_range` and
`reads_range`; `p + i`, `p[i]`; a loop; `cerastes_forall` over two character ranges; a `pure` function from a
character range to a sequence); `size_t` counts in a range, a quantifier and a measure, with twins; item 2 in
each storage, the fit cases, a twin reading past the terminator; one pin per form of §1 this part owns. A form
of item 1 that does not verify is a finding for the same day.
- **Proofs** (each part's, before its commit): `vprdiff` against the base (only the Flips' files change);
  `rejections.py --base` with `rejtexts.py`; the VIR self-test; both lint commands 0 refused; `run_tests.py
  --check-headers`; `scripts/format.sh --check`; `check_doc_examples.py` when a page or example changed;
  `viper_mutate.py` on the new must-fail tests.
- **Audit A** (60 minutes): plain `char` against both signed and unsigned readings of each pinned test; item 2's
  bytes, zeros and fit; nothing assumed about a character cell beyond its type's range. **Commit 1. Split
  point.**

**The full check and the close** (every session): `CERASTES_LONG=1 scripts/check.sh` once, after the last code
change; red: one targeted fix (a 30-minute re-read if it touches `src/`) and one more run; still red: the owner
at once. Cleanup on every machine and the documents: `.claude/agents/orchestrator.md`, "Closing the session".

## 4. Session 2: Part B. Session 3: Part V

**Part B: the string atoms (items 3 to 7, 18).** edg-backend: `<cerastes.h>` (both atoms and the term, both
spellings, read by shape as `cerastes_old` is); their readers with item 3's and 4's refusals; item 6's argument
shapes (the root of a pointer local from 0065 item 13's place). il-analyst (the one holder of `lower.cpp`): the
ghost formal, the atoms' rows as a range, the owned atom's restated rows, `str_fz`, the call's ghost and rows,
`check.cpp`'s rules, self-test cases. lint-owner: item 18's string rules. test-mutator: about 90 files
(`tests/memory/str_*.c`), the first four run before the rest is written: `my_strlen` in index form with its
invariant and measure; a caller from an array; a caller that passes its own string on at an offset; `upcase`
under the owned atom. Then: each case of item 6 with a twin (no terminator; a terminator outside the held
range; a wrong length; an offset past the length); `cerastes_strlen` in each position of item 4; a
walking-pointer `strlen` with a stated bound; a comparison of two strings; a string lent to a read-range callee;
for the owned atom: a writer that stores a zero, one that overwrites the terminator, a caller that holds only a
read share, what the caller knows after the call; one pin per refusal of items 3, 4 and 6 and of §1's first
group.
**Audit B** (one full round, 120 minutes; a fix gets a 30-minute re-read): the ghost is the first zero in every
case of item 6 (a caller that knows a later zero, a zero before the offset, an array holding two strings, an
alias written between the argument's evaluation and the call); vacuity of each atom; the bound row; the read
atom's `ensures` without value rows against a callee that also owns the cells through another parameter; the
owned atom's exit rows against every way to change the length; nothing reads past `sl`. **Audit BL** (60
minutes, in parallel): hand-written Viper that passes item 18's rules with an `exists`, a second `str_fz` or a
ghost the encoder never writes. **Commit 2. Split point.**

**Part V: the library (items 12 to 15).** V1: the rules and the header (Commit 3); V2: the sources (Commit 4).
edg-backend: shape (B) in `recognize_heap_shape` and the call path; item 13 at both `restrict` sites; item 15's
path rule, the check of a definition against its header's contract and the self-test option; P93 (b)'s branch
in the driver. il-analyst: only what shape (B) needs in `check.cpp`. vlibc-owner: takes the side session's
branch (§0): the header's contracts, helpers and fortify spelling made record 0075's (items 12 to 14, P93 (b)),
the loop annotations of `src/string.c` written until the six bodies verify, vlibc's own check green, `main`
fast-forwarded; in cerastes the scripts of item 14 and `tests/vlibc/trusted_contracts.txt`; the pin (the
orchestrator stages it). test-mutator:
about 75 files (`tests/vlibc/string_*.c`, `.cpp` twins through `<cstring>`): each function called from an array,
a range and a string; `memcpy` into an uninitialized array and the port's read after it; `strlen` after
`strcpy`; `memset` then a read; `memcmp` and `strcmp` used both ways with the helper; overlapping `memcpy` and
`strcpy` (must fail `permission`); a short destination; an unterminated `strlen`; the six sources verified
(`string_src_*.c`) and item 15's twins; pins: a non-`char` byte-range argument, a user `restrict`, a user
definition of a reserved name, a `vlibc_` definition outside vlibc's `src/`, a call of `strcat`.
**Audit V** (one full round, 120 minutes): item 13's argument attacked with a program per escape (a `restrict`
parameter with no atom, two read atoms, memory reached indirectly, an aliasing call that verifies); shape (B)
against a non-`char` object reached through a pointer local or a cast; a trusted contract stronger than its
verified body; item 15's path rule against a user file named like vlibc's, and its self-test option against a
proof it could weaken; the helpers' bodies and measure. **Commits 3 and 4** (vlibc's commit first, then the
pin). **Split points.** The handoff asks the owner to push vlibc, then cerastes (§0), and the next session
reads the macOS job first: a red `<string.h>` test there is fixed in the shim or the driver (P93 (b)'s other
branches) before anything else, and a difference that cannot be removed gets `; platform:` twins only with the
owner's word.

## 5. Session 4: Part C. Session 5: Parts P and H

**Part C: read-only storage (items 8 to 11, 18).** C1 literals (Commit 5), C2 `const` arrays (Commit 6); each a
split point. edg-backend: the literal's and the `const` array's readers at the sites F1 left for this part
(value sites only: item 8); the block table by byte content; the call-edge propagation beside 0041 item 12's;
the refusals of items 9 to 11. il-analyst: `LIT_` constants and facts, `program_start`'s rows, the implicit
atom with S61 (b)'s value rows, the read-only `GB_` share. lint-owner: item 18's storage rules. test-mutator:
about 85 files (`tests/memory/lit_*.c`, `const_array_*.c`): a literal in each place of item 10 with a twin;
`strlen` of a literal checked exactly; a literal three calls deep; two equal literals and `"abc"` beside `"bc"`
(a `check` of equality and one of inequality both fail); a write through `char *s = "abc"` in C (`permission`);
a literal in a unit without `main`; an `assert` and a `static_assert` beside a literal value (the first two
alone: byte-identical Viper); `const` tables local, global and `static`, read at constant and variable indices,
passed as a range and as a string, with twins; S61 (b)'s measured limit as a pin; one pin per refusal and per
S15 form.
**Audit C** (one full round, 120 minutes): no write and no proof of distinctness or equality of literal
addresses beyond their contents; the shares under every overlap; an edge the propagation misses (a call
through a `pure` function, a lemma, a macro, recursion, a function never called); the value rows against the
bytes EDG holds (escapes, an embedded zero, adjacent literals); `program_start` vacuity (`assert false` after it
in a fixture). **Audit CL** (60 minutes, in parallel). **Commits 5 and 6.**

**Part P: the ports.** test-mutator: `tests/memory/verifast/strlen.c`, `memcpy.c` (both functions), `memcmp.c`
from `ports.md` section 3 and S61, each with its Adaptation paragraph (the functions renamed `vf_<name>`:
question 585; `const` where only read; the bounds VeriFast's `-disable_overflow_check` hides), its "Left out"
line and line map as `verifast/sum.c` has them, and about five twins each. **Audit P** (30 minutes: each
port's claims against the original). **Commit 7. Split point.**

**Part H: heap buffers (item 16).** edg-backend: `counted_size`'s character and bare-count cases and their
order. il-analyst: the element in `alloc_arr`, the zero row, `check.cpp:3696`'s rule. test-mutator: about 35
files (`tests/memory/heap_char_*.c`): each spelling for each type with `free`; fill and read loops; a string
built in the buffer, measured, copied with `strcpy`; `calloc`'s zeros read and an empty string; twins (a leak,
a double `free`, one past the end, an unterminated buffer, `malloc(n)` into an `int *`); F4. **Audit H** (60
minutes: the count against `n` bytes for each spelling, overflow of the product, the zero row's range).
**Commit 8. Split point.**

## 6. Session 6: Part M. Session 7: Part D, the row's close

**Part M: the entry (item 17).** edg-backend: the entry's recognition, the refusal of other parameter lists,
the backstop. il-analyst: `program_start`'s parameters and rows, the entry method. lint-owner: the entry's
rows. test-mutator: about 20 files (`tests/memory/main_args_*.c`): the entry with globals; a loop counting
non-null `argv[i]`; `argv[argc] == NULL`; twins: `argv[argc + 1]`, a write to `argv[0]`, `argv[0][0]`
(`permission`), `argc > 0` assumed; pins: `envp`, `main(int)`. **Audit M** (45 minutes: nothing assumed beyond
C23 5.1.2.3.2; `program_start` vacuity; an existing parameterless `main` byte-identical). **Commit 9. Split
point.**

**Part D: the pages and the tutorial.** test-mutator: about 25 doc examples, each derived from a test. The
orchestrator (every example a test): `annotations.adoc` ("Strings": the two atoms, `cerastes_strlen`, what a
call supplies); `memory.adoc` (literals, `const` arrays, heap buffers, the entry's arguments, F1's sentences);
`verifying.adoc` (`<string.h>`, the six functions, what vlibc verifies); `error-messages.adoc` (the new texts
and tags); a chapter `tutorial/strings.adoc`, "Strings", after "What a list holds" (the length of a string; a
literal and a `const` table; `upcase`; `<string.h>`; a copy into a heap buffer; counting arguments), and
`nav.adoc`. **Audit D** (30 minutes). **Commit 10.**

**The row's close:** record 0075 accepted with its As built section; `plan.md`'s row to Done; the notes
(`m8.md`: §1's lists as built; `s15.md`; `s14.md`; `m4.8.md`; `side-sessions.md`: vlibc's CI); the worktree
`m4.6-vlibc` removed; the full check; the close. **Overflow** (the Size paragraph): each part that the
ten-hour rule moves opens the next session; Part D and the close are the last.

## 7. Ensemble

The orchestrator (Opus at `xhigh`: record 0075, the pages, every commit, each briefing at spawn), the
soundness-auditor (Fable at `xhigh`, a fresh instance per round), and Sonnet agents with disjoint files:
- **edg-backend:** `src/backend`, `src/driver`, `include/cerastes.h`, the build; P93; baselines, regenerations,
  `rejections.py`; `internal/encoding.md`, `internal/il-inventory.md`.
- **il-analyst:** `src/vir`, `src/viper` (one holder of `lower.cpp`); the self-test cases. **A second
  instance** with no file of `src/`: S61, under `build/`; its fixtures go to the test-mutator.
- **test-mutator:** `tests/` (viper-smoke included), the doc examples, the harness and its tables, pins, twins;
  `viper_mutate.py` runs.
- **lint-owner** (a test-mutator instance): `scripts/lint_viper.py`, `scripts/viper_tokens/`, their tests and
  testdata.
- **vlibc-owner** (a test-mutator instance; from Part V on, and any later fix there; before it the clone is
  the side session's): the clone `/home/mborland/Documents/cerastes/vlibc`, the worktree `m4.6-vlibc`,
  `scripts/vlibc_contracts.py`,
  `scripts/vlibc_tree.py`, `scripts/check_vlibc_headers.sh`, `scripts/test_vlibc_contracts.py`,
  `tests/vlibc/trusted_contracts.txt`.
Agents never call the advisor, write each report to `build/m4.6/s<n>/<role>-report-<k>.md` too, keep to their
share of the 12 verifier runs, are briefed fresh per part from their state file (handoff §4), and stop every
process they start. Every reader and lint rule is briefed as positive identification.

## 8. Test budget

| Run | When | Expected |
|---|---|---|
| the baseline (`regen_vpr.py`, VIR self-test, `rejections.py`) | Step 0; each session's start | recorded |
| P93's probes; S61's fixtures | Step 0 | §2's tables |
| the proofs of §3 (Part A's list) | before each commit | as §3 says |
| the lint's tests (`test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py` with the token corpus) | before Commits 2, 5, 6, 8 and 9 | pass |
| `scripts/test_run_tests.py` | whenever the harness changes | pass |
| vlibc's own `scripts/check.sh` in the clone; `vlibc_contracts.py check`, `vlibc_tree.py check`, `check_vlibc_headers.sh`, `test_vlibc_contracts.py` | Part V; any later vlibc change | pass |
| new and changed tests through `run_tests.py`, once each, timed | at their part, on a build no queued fix replaces | as written (question 160) |
| `viper_mutate.py` on the new must-fail tests | each part's end, in a background lane with its own `--vpr-dir` | each new check row killed |
| an auditor's probes, on its audit worktree's build, in its time box and share | each audit | reported |
| `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc` | each commit that changes a page | clean |
| `CERASTES_LONG=1 scripts/check.sh` | once per session, after its last code change | green |

No other run.

## 9. Questions and stop rules

Settled before the session: 580 to 594 and the answer of 2026-12-14 (Context). A question goes to the advisor
first; one that blocks a commit or a part goes to the owner at once (the question dialog, a push notification
first); the handoff's 15-minute rule holds. **Stop and ask:** an outcome outside a table of §2; an `expect:`
line outside the Flips, or a golden file, that would change; an existing program's Viper or map that changes; a
wrong program that verifies and has no fix inside the item; an EDG change; a magic wand, a ghost field or an
axiom; an `inhale`; a trusted contract beyond S61 (b)'s third branch; a difference between macOS and Linux
that the shim or the driver cannot remove; a fixture or test over 120 s that no narrowing brings down. A form
the work turns up that is not in §1 is pinned at once with M8 or S15 as its home and listed as a deviation.

## 10. Acceptance

Session 1: record 0075 filed; Commits R and 1; the full check green; the cleanup reported per machine; the
status entry (60 lines at most, the start-up reading measured, sessions used against 8, likely 9) and the
handoff (250 lines at most). Session 2: Commit 2. Session 3: Commits 3 and 4, vlibc's `main` moved, the two
pushes asked for. Session 4: Commits 5 and 6. Session 5: Commits 7 and 8. Session 6: Commit 9.
Session 7: Commit 10; record 0075 accepted; the row closed in `plan.md`; the notes written. Each session the
overflow rule adds is reported against "8, likely 9"; a tenth is a question to the owner the moment it is
foreseen.
