# Design 640: question 640's refusal keyed by the atom's kind (edg-backend-h, session 6)

Marks: [R] read in code or output I produced this session (file:line or command); [I] inferred. W = the worktree,
S = `$W/build/m4.6/s6`. Nothing under `src/` was edited. Probes and scans are under `$S/edg-backend-h/`.

## 0. Outcome

The refusal can be widened by **changing what counts as a cell atom, not by adding spellings to the bare-formal test**.
The two audit spellings (`s[0]`, `s[1]`, `*(s + 1)`) are not single-cell VIR atoms at all: the encoder builds
them as a **range atom of count 1 with an offset**, marked in the encoder's set `atom_element_` (record 0065 item 9),
and the current test reads every range atom as "a read range" and accepts the literal. [R: `encode.cpp:20758-20790`
`element_atom` -> `make_range_atom(..., one, ea->b, true, ...)`; `:20597` `atom_element_.insert(atom)`; `:25480`
`(vir::is_range_atom(st.atom->atom) ? range_atom : cell_atom) = true;`.] So the root test (`a->kind == Formal &&
a->index == pi`) is already satisfied by an element atom (its `a` is the bare `Formal`; the offset is `Expr::c`, never in
`a`), and the **offset forms need no root rule**: the whole defect is the classification. A change of about 12 lines at
one site; no VIR, lowering, self-test or Viper change; no existing test or self-test changes verdict (section 4).

One thing the orchestrator should know before it writes go-640 (section 7, D640-1): after the fix, `reads(s[1])` is
refused for a literal while the written range `reads_range(s + 1, 1)`, which is the same VIR atom (a range of one, 0065
item 9), is accepted (it is "a read range", item 10 (c)). That is the settled reading (spelling-keyed, "reads/owns of
one cell"); it is **not** a soundness line (both verify the same way; the audit's `reads(s[1])` run verified soundly).
I recommend building it as settled and pinning the control.

## 1. The exact test

At `encode.cpp:25468-25493` (the literal argument block of a call; the comment names question 640) replace the atom
classification loop. Today:

```cpp
for (const vir::AtomSite& st : vir::contract_atoms(*f))
{
    if (st.atom->a == nullptr || st.atom->a->kind != Expr::Kind::Formal || st.atom->a->index != pi) continue;
    (vir::is_range_atom(st.atom->atom) ? range_atom : cell_atom) = true;
}
```

After:

```cpp
for (const vir::AtomSite& st : vir::contract_atoms(*f))
{
    const vir::PlaceKey pk {vir::atom_place(*st.atom)};   // root = a Formal's index, steps, member path
    if (pk.root != pi) continue;                          // an atom of another parameter, a global, the result
    if (vir::is_range_atom(st.atom->atom) && atom_element_.count(st.atom) == 0U)
        range_atom = true;   // a written range (string atoms included: `owns_string`, `string`): item 10 (c)'s "read range"
    else
        cell_atom = true;    // Owns / Reads of a cell, an ELEMENT atom (`owns(s[i])`, `reads(*(s + i))`: the range of
                             // one element at an offset, written as a cell), Live, OwnsBlock
}
```

and the refusal condition stays `!string_param && !range_atom && cell_atom`, **except one change**: make it
`!string_param && cell_atom` (a parameter that holds a single-cell atom *beside* a written range is refused too).
Reason: positive identification says the literal is accepted only for a parameter whose atoms are exactly a string
atom, a written range, or none; an `s[5]` element beside `reads_range(s, 4)` is neither. Today it is accepted (the
`!range_atom` guard); no test has it (section 4), so the change loses nothing; it is fail closed. If the
orchestrator prefers to keep today's verdict for that combination, keep `!range_atom` (D640-2).

Which atoms and roots, one row each (the "kind" column is the VIR kind; "place" the root of `atom_place`):

| Callee contract on `s` | VIR atom | Today | After |
|---|---|---|---|
| `owns(*s)`, `reads(*s)` | `Owns`/`Reads`, `a` = `Formal` | refused | refused |
| `owns(s[0])`, `reads(s[0])` | `OwnsRange`/`ReadsRange`, count 1, no offset, in `atom_element_` | **not refused** (permission at the call / verified) | refused |
| `owns(s[1])`, `reads(s[1])`, `owns(*(s + 1))`, `reads(*(s + 1))` | the same, offset 1 (`Expr::c`) | **not refused** | refused |
| `owns(s[i])` with a parameter `i` (any offset expression of the 0065 item 8 rule) | the same, offset `i` | **not refused** | refused |
| `reads_range(s, n)`, `reads_range(s + 1, 1)`, `reads_range(&s[1], 1)`, `reads_range(s, 1)` | `ReadsRange`, not in `atom_element_` | accepted | accepted (control, section 5) |
| `owns_range(s, n)` | `OwnsRange` | accepted, then `permission` at the call | unchanged |
| `cerastes_string(s)`, `cerastes_owns_string(s)` | range atom with `string_atom` | accepted (string param) | unchanged |
| `live(s)`, `owns_block(s)` | `Live`, `OwnsBlock` (a = `Formal`) | refused (as a "cell atom": the text names single cells, wrong for these two) | refused (text amended, below) |
| `owns(s->m)`, `owns(**pp)`, a loaded or member place | `Owns` on `MemberAddr`/`Deref` chains | skipped by the bare-formal test | refused if `atom_place.root == pi` (cannot occur for a `char *` parameter, since a literal is no pointer to a structure or a pointer; kept so that no future route reopens it) |
| an atom on another parameter or a global | -- | skipped | skipped |

`s + c`, `&s[c]`, `s[c]`, a cast: **these are spellings of the *argument*, not of the atom's place**. The argument is a
literal expression (`is_string_literal_argument` or `literal_address_value`, already identified before this block, and
already covering `"abc" + 1`, `&"abc"[0]`, `(char *)"abc"`, `("abc")`, a macro; re-read FIX5 audit section (2)); they
reach this block unchanged. The atom's place never carries an offset in `a` (`Builder::range_atom` keeps the base the bare
`Formal` and puts the offset in `c`; encode.cpp:20516-20522 comment), so there is no offset-spelling variant of the
*atom* other than the element form. [R]

Why `atom_element_` and not "any range of constant count 1": the written range of one (`reads_range(s, 1)`) is a
range, item 10 (c) accepts a literal for "a read range", and the lowering treats it exactly as it treats any read range
(`reads(s[4])` with `"abc"` and `reads(s[1])` with `""` fail `permission` at the call, FIX5 audit issue 1). Keying on the
count would refuse a form the record accepts. Keying on `atom_element_` refuses exactly the forms written as a cell.
[I for the equivalence; R for the audit's runs]

Robustness of `atom_element_` [R]: the set is filled only by `make_range_atom` (`:20590-20603`), the one creation point
of a written range atom (`:20789` the element atom, `:21323` the written range); the callee's contract is encoded when
its declaration is read, before any call to it, in the same encoder object; `contract_atoms` returns the very nodes
`make_range_atom` returned (`:24294`, `:24473` already depend on this). A node that were ever cloned without the set would
fall to "written range": the accepted-today behaviour, never a new acceptance. If the orchestrator wants a carrier that
cannot be forgotten, the alternative is an `element` bool on the VIR atom (src/vir, il-analyst's files): not needed.

## 2. The diagnostic

Same tag and position, `Diag::unsupported_expression` at `ops[i]->position`. The text now names the offset forms and the
two non-cell kinds that share the test:

> a string literal as the argument for a pointer parameter whose atom is a single cell, an element or the pointer's
> liveness or block (`reads(*p)`, `owns(*p)`, `reads(p[i])`, `owns(*(p + i))`, `live(p)`, `owns_block(p)`): a literal
> holds one read share of each cell of its block, and none of these is a string or a range (M8, record 0075 item 10;
> a written range `reads_range(p, n)` takes a literal)

No test pins the old text [R: `git grep "single-cell atom"` finds only `encode.cpp` and the test's own comment;
`tests/memory/negative/lit_reject_single_cell_atom_param.c` expects the tag and line only]. The test's `// Pins:`
comment keeps "single-cell atom" true. A message-text sweep (`rejections.py --base`,
`internal/pending/m4.5f5/s4/tools/rejtexts.py`) will show the one text change; that is intended.

## 3. Code sites

1. `src/backend/encode.cpp` about 25468-25493: the classification loop and the condition above; the comment names
   questions 640 and the audit's issue 1. `atom_element_` (declared `:20523`) is a member of the same class: no new
   include, no signature change. No refactor is needed (the string-argument code at `:22051` reads the caller's own range atoms for a *root*, a different question: it is not changed).
2. The default-argument line just above (`register_literal(ops[i], string_param || range_atom ? Diag::string :
   Diag::unsupported_expression)`) keeps its meaning: an element atom is no longer `range_atom`, so a literal default
   argument for such a parameter reports `unsupported_expression` (the tag the refusal uses), as for a `*s` atom today.
3. `internal/decisions/0075-chars-and-strings.md`: one paragraph (section 6). `internal/encoding.md`: the item 10
   sentence that says question 640's refusal is "single-cell atom" (grep `640`) gains "or an element".
4. Nothing in `src/vir`, `src/viper`, the self-tests or `check.cpp`.

## 4. Which existing tests and self-test cases could change: the STOP grep

None changes [R unless marked].

- **Encoder-only change**: the VIR a program produces changes for no accepted program (it only turns one acceptance
  into a refusal); self-test cases build VIR directly and never run the encoder (`src/viper/selftest_cases*.inc` call
  `Builder`), so none can change. `lit_param_owned_fail` (the case FIX5 rewrote) is a lowering case. [I from how the
  cases are built; R that no case file mentions the encoder.]
- **Tests that pass a literal to a function whose contract holds an element atom or a cell atom**: my scan
  (`$S/edg-backend-h/edg-backend-h-scan.py`, code lines only, comments stripped, every `.c`/`.cpp` under `tests/`, `doc/`
  and `internal/`: a literal in a call argument, initializer or assignment AND `owns|reads(*` or `owns|reads(<name>[` or
  `(*(`) finds three files: `tests/memory/negative/lit_reject_single_cell_atom_param.c` (the pin, refused today and
  after), `tests/memory/negative/str_reject_arg_local_address_passed.c` and
  `tests/memory/negative/array_rows_struct_elem_nested_reject_positions.c` (their literals are an array initializer
  `char a[8] = "abc"` and a `_Static_assert` message, not call arguments; read both, not call sites) [R].
  Output: `$S/edg-backend-h/edg-backend-h-scan.txt`.
- **A second grep**, files with any element-spelled atom (`owns|reads(<id>[` or `(*(`): 23 files
  (`$S/edg-backend-h/edg-backend-h-elem.txt`: `tests/memory/ptr_spec_*`, `doc/.../annotations.adoc` and
  `memory.adoc`); the five that also contain a double-quoted string use it in the header or prose, none as a call
  argument [R: I read the matching code lines]. `third_party/vlibc/include` holds no element atom (grep, no hit) [R].
- **The accepted route that the fix keeps**: `const char *q = "abc"; f(q);` with `reads(s[1])` (item 10 (k)) is not a
  literal *written* as an argument; this block is not reached; unchanged (control, section 5).
- **Doc examples**: no `doc` code example passes a literal to an element-atom callee (the scan covered `doc/`).
- **If an edit session finds a test that does**: STOP and report its path; do not edit its `expect:`.

## 5. The pins the test-mutator should write (`tests/memory/negative/`, `// mode: c23, c++20`, each also in the
verify direction where noted, header `Pre-registered from record 0075 item 10 (question 640)`)

All refuse with `rejected cerastes-unsupported_expression @ <the call line>`; one callee per file, called once with
`"abc"` (not `native-ok` needed: they are rejections). The callee body is a minimal `return` or empty with the contract
(a body is verified only after the call is encoded; the refusal comes at the call).

| File | Callee contract on `const char *s` / `char *s` | Why |
|---|---|---|
| `lit_reject_cell_owns.c` | `requires/ensures owns(*s)`, `char *s` | the audit's issue 2 (the `owns` side: no C pin today) |
| `lit_reject_elem_reads_0.c` | `reads(s[0])` (requires and ensures) | `s[0]`: element atom, no offset |
| `lit_reject_elem_reads_1.c` | `reads(s[1])` | the verified-today route (audit issue 1) |
| `lit_reject_elem_owns_0.c` | `owns(s[0])` | permission-at-call route today |
| `lit_reject_elem_owns_1.c` | `owns(s[1])` | |
| `lit_reject_elem_reads_deref_add.c` | `reads(*(s + 1))` | the `*(p + i)` spelling |
| `lit_reject_elem_owns_deref_add.c` | `owns(*(s + 1))` | |
| `lit_reject_elem_var_index.c` | `int f(char *s, int i) requires 0 <= i && i < 3 && owns(s[i])`, called `f("abc", 1)` | a parameter offset |
| `lit_reject_cell_beside_range.c` | `reads_range(s, 2) && reads(s[3])`, `requires` only | only if D640-2 is taken as recommended (the cell beside a range) |
| `lit_reject_live.c` | `live(s)` | pins the text's `live` clause; verdict is today's |
| `lit_reject_owns_block.c` | `owns_block(s)` | likewise; `char *s` |

Both literal spellings through the other call forms are the FIX5 audit's list and stay pinned by their existing files
(`"abc" + 1`, `(char *)"abc"`, macro, parenthesized: one file with several lines would break "one error at one line";
two extra files suffice: `lit_reject_elem_reads_1_offset.c` with `f("abc" + 1)`, `lit_reject_elem_owns_cast.c` with
`f((char *)"abc")`).

Controls that must keep their verdict (must-verify unless said; exist or are new):
- `lit_reads_range_arg.c` (exists, verified), `lit_reads_range_arg_past.c` (exists, must-fail).
- **new** `lit_reads_range_one.c`: `reads_range(s, 1)` and `reads_range(s + 1, 1)` called with `"abc"`: verified; its
  twin `lit_reads_range_one_past.c` (`reads_range(s + 3, 2)` with `"abc"`, past the extent): `permission` at the call.
  This is the pin of the spelling line (D640-1): a written range of one takes a literal, an element atom does not.
- **new** `lit_ptr_local_elem_atom.c`: `const char *q = "abc"; f(q);` with `reads(s[1])` verifies (item 10 (k): a
  pointer local tied to a literal is an ordinary pointer argument, a read share of one cell); twin `owns(s[0])` through
  the local: `permission` at the call ("calls `f`, which needs to own ..."; the audit's route for `owns(*s)`).
- `lit_ptr_param_noatom.c` and its two twins (exist): a parameter with no atom.

## 6. The record amendment (for 0075 item 10, after "Amended after Audit C1"; the orchestrator adapts)

> **Amended before session 6's code (question 640's refusal, the re-read FIX5 audit's issue 1).** (l) The refusal of a
> literal written as the argument for a parameter that holds a single-cell atom is keyed on the **atom's kind and the
> place's root**, not on one spelling: the atom of any kind that is not a string atom or a written range (`owns` and
> `reads` of a cell, an element atom `owns(p[i])`, `reads(*(p + i))`, which is the range of one element and is
> written as a cell (0065 item 9), `live(p)`, `owns_block(p)`) on a place rooted at the parameter, at any offset,
> refuses the literal (`unsupported_expression`, M8); a parameter that holds such an atom beside a written range is
> refused too. A written range of one element (`reads_range(p, 1)`, `reads_range(p + k, 1)`) is a read range and takes
> a literal. The literal is accepted at a call only where (c) names it: a string parameter, a read range, a parameter
> that holds no atom at all. (k) stands: a pointer local tied to a literal passed to such a parameter is an ordinary
> pointer argument. A route that verified before this amendment (`reads(s[1])` with `f("abc")`) was sound (a read
> share of an existing cell) and had no test; it is refused so that every verdict on a literal has a design.

## 7. Decisions for the orchestrator

- **D640-1 (spelling line, recommend as settled).** After the fix `reads(s[1])` is refused and `reads_range(s + 1, 1)`
  is accepted, though both are one VIR atom. The alternative (accept the element atom as a one-cell read range,
  pin it as a positive, delete nothing) is also sound and smaller (no code), but it contradicts the settled
  direction ("widen the refusal") and leaves `owns(s[0])` failing `permission` at the call instead of a refusal. I would
  build as settled and keep the control that pins the line.
- **D640-2 (a cell beside a written range).** Refuse (the section 1 condition) or keep today's acceptance. No test
  has it; refusing is the positive-identification reading; recommend refuse.
- **D640-3 (text for `live` and `owns_block`).** They were refused by this test before (the text was wrong for them);
  the amended text names them. Recommend yes; if the owner would rather accept a literal for `live(s)`, that is a
  design of its own (not built).

## 8. Probes run

None for this design beyond reading: the audit's runs (`internal/pending/m4.6/s5/auditor-fix5-report.md`, issue 1)
are the evidence for today's verdicts, and no frozen binary can show the widened refusal (it is the change). The scan
above and the code reads are mine. No process started.
