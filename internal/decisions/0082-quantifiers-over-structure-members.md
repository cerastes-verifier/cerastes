# 0082 — Quantifiers over structure members, member arrays and global arrays (M4.5e3)

- **Status:** **filed** (2026-12-27, M4.5e3 session 1, before any commit of code: invariant 6), written from §3 of the plan `.claude/plans/m4-5e3-quantifiers-over-structure-members.md`, approved by the owner on 2026-12-26, and read by the advisor (Fable) before it was filed (`internal/pending/m4.5e3/s1/advisor-report-1.md`). From its filing on, this record wins over the plan. **What differs from the approved text:** in item 1 two forms named as refused (an address as a value, a function that is also applied); in item 3 the one matcher and what an unmatched read does, a row's sets and the first run of the limit; item 4's list of sites; in item 5 the grammar of the ghost's name, which scalar reads fact (b) ties, fact (c) written out by root path, and fact (d)'s conditions on its atom; in item 6 the roots by name, `gs.a` among them (the plan left it to table T-A); in item 8 the read-only object (question 1971); in item 10 the refusal by name until built; item 11 (the field rule, the binder-free reads, the source of the leaf table, the literal `false`, the list of what the lint cannot check). Items 2, 4 and 6 to 10 are the approved rules of later sessions; each is revised by its session's tables before that session's code.
  **Session 2** (2026-12-27; each marked where it stands): item 3, a row's own leaf's sets first; item 4, two kinds of site not built in contracts (question 1979); item 11, where a leaf term may stand, the leaf table's checks, the framing row, six more limits, five with a carrier and one on which no verdict depends.
  **Session 3** (2026-12-27; each marked where it stands): item 9, an enumeration leaf and what carries the soundness; item 11 (6), the form of an entry read with its rows; item 4, the kinds of place that frame a leaf in a loop (question 1981), the rows of a named array, the reach of a `check`'s rows, for scalar elements too (question 1983); item 11, the types of a body's roots, the rules for a loop's and a `check`'s rows with their presence, the literal `false` of an unheld `bool` leaf, two more limits.
  **Session 4** (2026-12-28; each marked where it stands): items 6 and 7, what an ordinary contract is, the argument's form in VIR, a member declared `const`, a parameter that the callee does not name; item 10, a callee's quantified clause is built, with its two conditions, and the sites that frame an application over a member array; item 6, a ground term for a clause over an array that nothing holds; item 11, a global array and a member array as the root, with what is not seen there; "Tables", session 4's. Questions **1984** to **1986**, answered by the owner, each (a).
  **Session 5** (2026-12-28; marked where it stands): item 8, a count behind a loaded pointer refused (question **1987**, answered by the owner, (a)), the sites, the kinds of node an argument is made of; item 11 (6), a count's rows, and what is not seen of them; "As built", Commit 7.
  The owner's decisions (`internal/questions.md`, "The planning of M4.5e3"): **1950** the spikes; **1951** the count from memory and `cerastes_old` of a member join the row; **1952** what stays M8; **1953** the start. Settled by the planner for his review: **1954** to **1970**. Settled in session 1: **1972** to **1977**; **1971** answered by him, (a): refused. Item 11 was reworded in session 1 after the filing (question 1977): the field rule's roots, three rows of the list of limits, the fault that needs no carrier.
- **Parts:** items 3, 5 and 11 (1), (2) with the name parsing of (4): Part K (Commit 1, session 1; no gate opens). Items 2 and 4 in contracts: Part F1a (Commit 2, session 2). Items 2 and 4 in loop invariants and `check`s: Part F1b (Commit 3), item 9: Part A2 (Commit 4; session 3). Item 7, and item 10 for a global: Part F3 (Commit 5), items 6 and 10: Part F2 (Commit 6; session 4). Item 8: Part A1 (Commit 7, session 5). Item 11's rules: with each part.
- **Amends** 0061 items 1, 3, 4 and 6 to 12; 0062 items 4, 7 and 8; 0063 item 1; 0064 items 14 and 17; 0065 item 10. Each amendment holds from the commit of its part; until then the older text stands. No new category, no new tag, no `inhale`, no axiom, no predicate, no trusted row.

## Context

Record 0061 gave `cerastes_forall(f, args)` over arrays of scalars: `f` is a `pure` function whose first parameter is the bound variable, and it reads its pointer parameters at that index. Three neighbours were left out, each rejected with a diagnostic: a read through members of the indexed element (`p[i].x`, record 0064 item 14, "Part F"), an array that is a member of a structure or, in a contract, a global array as the argument (0063 item 1), and an argument that reads memory (question 248). Structures in arrays are ordinary C, and a stack is `s->items` below `s->top`; the owner asked for the row on 2026-12-26 (questions 1950 to 1953).

**What was found before this text** (`internal/pending/m4.5e3/planning/`: `spikes.md`, five surveys at `c29229d6fd`, `cold-read.md`; re-anchored at `104d615009`: "Tables" below):
- Members of one element can share **one binder with one trigger set per leaf**; with one set that holds both leaves' terms, a fact is not instantiated where only one leaf's term stands.
- **One ghost function for two leaves in `f__wf` lets a wrong contract verify** (`a2_wf_shared_unsound_evidence.vpr`, kept as the evidence); one ghost per leaf fails it.
- A member array works in its block-term form without an extra invariant.
- In today's lowering the ghost's key is (formal, state) and is read from the `index` field of the argument's node, which for a member is the **member's number** and for a global 0: were a gate opened first, `p->a` would take another formal's ghost. Hence Part K, before any gate.

**Words.** A **leaf** is a scalar at the end of a chain of member steps: a `bool`, an integer, an enumeration or a pointer. A **leaf path** is the chain of member numbers after the index; a **root path** the chain before it (F2). An **element slot** is the location `loc(block_of(X), q)` of the whole element.

## Decision

**1. Scope.** What is built, each form with its consumer: **F1a** `p[i ± c].m…` under the binder in `requires` and `ensures`, `cerastes_old` of it in an `ensures`, and the unindexed `p[r].m` and `p->m` beside it; **F1b** the same in loop invariants and `check`s, over a parameter's range, a local array of structures and a global array of structures; **A2** `cerastes_old(p[k].m)` in a loop invariant; **F3** a global array, of scalars or of structures, as the argument in a contract; **F2** a member array of scalars as the argument, in contracts and in code; **A1** a count that reads memory. The consumer of each is the owner's request and his answers 1951 and 1952.
**Not built, each refused with a message that names M8 and pinned with its part:** a member array of structures as the argument; `p[i].a[j]`; `pure` bodies over structures; matrices and rows under a binder; a global or a member named inside `f`; a loaded pointer as the pointer argument (`p->q`, `p->q->a`); `r->a` of the result; a by-value structure parameter's `s.a` in a contract; `v[1].a`; `p->a + 1`; `gs.a` as an application's argument where item 6's reader does not cover it; `const` arrays (question 1961) and the member array of a `const` structure; for A1 a read of a named read-only object (question 1971) and a read through a loaded pointer (question 1987); a heap array of structures in a loop invariant (refused today without a quantifier) and a heap structure's `p->a` in one; for A1: a pointer argument that reads memory, an application or `cerastes_old` as an argument, a memory-reading argument whose parameter `E` uses in an index or under `cerastes_old` or that a callee's quantified clause names, and any of it in a `pure` function's own contract; pointer leaves under `cerastes_old` in a loop invariant and in a `check`; `cerastes_old` shapes other than item 9's; fact (c) for member roots and globals; a clause of more than 8 trigger sets; the address of an element or of its member as a value under the binder (`&p[i]`, `&p[i].x`, `p + i`, so also `p[i].next == &p[i + 1]`); a quantifier's function over structures that is also applied as a `pure` function; the marked rule's category at an offset root. **In a `check`, a guard that reads one member does not narrow the rows of the member behind it** (`!p[i].used || p[i].v >= 0` asks `.v` initialized for every `i`): a false alarm, pinned.

**2. A member read under the binder (F1).** `f` may take a pointer to a verified structure that 0064 item 2 accepts as
a range's element. In `E`, `B[i ± c].m_1…m_k` (the bound variable's index on that parameter, then member steps to a
**leaf**: a `bool`, an integer, an enumeration or a pointer; no second index) is an element read with the **leaf
path** `m_1…m_k`. `B[e].m…` and `B->m…` whose index does not name the bound variable are accepted where 0061 accepts
`a[r]` and the site accepts the read outside a quantifier (not in a `check`: question 259). A pointer leaf is refused
in a `check` and under `cerastes_old` in a loop invariant, as a pointer element is today. The argument is what 0061
item 3 and 0065 item 10 admit for a scalar element, and F2's and F3's.

**3. Slot classes (amends 0061 item 6).** A **slot class** is (argument, the argument's constant offset, `c`): today's
class. Its reads carry leaf paths (empty for a scalar element). One binder per slot class, as today; a leaf's trigger
term is its receiver `leaf_slot(X, q_j, path)` (`lower.cpp`; for the empty path today's `loc(block_of(X), q_j)`).
**The user's clause** carries today's trigger sets with each binder's single term replaced, in turn, by each of that
binder's leaves' terms: one set per choice of one leaf per binder (and, in `f__wf`, per state as 0061 item 7 has it
today). **A row:** a row of a class whose paths are all empty is today's text; a row of one leaf read (framing, bound,
flag, marked) has its class's binder with that leaf's term, one set per state the class reads that leaf in, and, after
these, where the row's own text (its path) reads other leaves of the class, one set for each of those too (its own
leaf first: Audit TL, B1); any other row (an
obligation of `E` over several leaves) has one set per leaf of its class. A clause with every path empty is today's
text, byte for byte. **The limit:** a clause whose product of leaves per binder, counted as the method writes it
(states not counted), is more than 8 is rejected at the site (`unsupported_annotation`, M8; the encoder's diagnostic,
`check.cpp`'s backstop); session 2 first runs the largest product in `f__wf` with every leaf read in both states (up
to 64 sets), and the limit counts states there if that is slow. 0061 item 6's limits (questions 253, 255, 261) stand
between slot classes; reads of two leaves of one slot class are reads of one class. Every walker of the class key
reads a class read through **one matcher**, `vir::bound_read` (`vir.cpp`), which gives the argument, `c` and the leaf
path, and names every other shape as no class read; no walker keeps a copy of the pattern (Part K; the walkers:
"Tables", T-A). **A read whose address holds the bound variable in an index and that the matcher does not match is
never an unindexed read:** the encoder and `check.cpp` refuse it, the lowering raises an internal error. The encoder
and the checker need the path only for the limit of 8; the lowering for every ghost, term and row. *Sound because* a
trigger only restricts instantiation, each set names every binder, and no set's instance yields a new slot (the
planning's spike S50 (a), session 1's T-S).

**4. Framing (amends 0061 items 7, 9, 10).** **A class read with an empty leaf path keeps today's framing, byte for
byte** (a structure atom's cells and scalar array parts included). For a class read of a non-empty leaf path `π`
through root `X`, a **site** is one leaf of a range atom over a structure type, one cell or array part of a cell atom,
or F3's block; it frames the read by its guard, today's test on the **element slot** (`block_of(loc(block_of(X), q))
== block_of(B_site)` and the site's interval over `q`), and, decided statically, its structure type and leaf being the
read's; a site of another type or leaf gives no disjunct. No row recovers a slot through `parent_of` under a binder. A
class read never has a place key (the "very place read" drop cannot apply). `B_site` is the address of the structure
object (or first array slot) the site's leaf path starts from, not the atom's root pointer: for a range atom its
range's first slot, with the interval over `q`; for `owns(g)` or `reads(g)` `loc(GB_g(), 0)` over `0 <= q < N`; for a
cell atom or a block atom the object at the steps before the leaf path, over the one slot `offset_of(B_site)`; for an
array part of structures its first slot over the declared count; in a loop the place's own base (a cell place, an
array place, a range place) and its interval. **In a contract two of these are not built** (session 2, Audit T;
question 1979): an object that lies inside the atom's own (`owns(*o)`, the element's structure a member of `*o`), and
an array part of structures: they frame only where the contract says that the argument points into the atom's object
(`p == &o->t`, `p == s->v`), and no contract can say it (a member's address, an array's decay and an element's address
over anything but a pointer parameter are refused there; `p == &g` of a whole global is not), so no
verdict can rest on them and no test could pin one; without them a read is unframed at most. Read-only blocks (record 0075 item
11) and whole heap arrays frame no leaf read. Marked sites frame no pre-state read; the marked rule of 0061 item 4 goes by the argument's **root** for a
member step (Commit 2) and for F2's arguments (Commit 6); an offset argument keeps today's path. **Loops:** the
framing `assert`s, the bound line (a named array) and the flag line of 0061 item 9 per leaf read, against the loop's
place of that leaf (a cell place, the range place or the array place per leaf), the block equality written; no other
kind of place frames a leaf read. **Built** (session 3; question 1981), each shown by a test: the range place of a range atom over
the read's structure type (a parameter's, its offset included; `owns(g)`, `reads(g)`), the array place of a local array of
structures and of `main`'s global one, and the cell place of an atom of the function's contract whose object is the element itself
(`q == p && owns(*q)` beside `owns_range(p + 1, n - 1)`; `reads(g)` with `p == &g`; `reads(*s->h)` with `p == s->h`). **Not built, they
frame nothing:** the nested object, an array part of structures of a held structure, a structure local, a heap object, an owner's
block, an `owns_block` of the contract (it cannot stand beside the range that the read needs: 0064 item 7), a global structure
that `main` holds without an atom, an atom or `owns_block` written in the invariant: no form of item 1 needs them; the
quantifier's pointer is a parameter with a range (or a named array), which reaches them only after an assignment or a comparison
in the function's body. A false `permission`, never a wrong verification; home M8. The flag line and the value of a leaf over a named array
stand behind the bound and the framing (Audit B: behind the bound alone, a global array that the function does not hold gave its
`permission` and an internal error beside it; the scalar form keeps today's text). **A `check`:** 0061 item 10's rows per leaf read (null and liveness once per root;
the bound; the marked rows of `v_T` and `d_T` with `wildcard`; the flag row), then `E`'s obligations, then the fact. (Session 3: a null or liveness row is left out only where both its base and its reach are another row's; and a row's reach
keeps only parts that follow from the read's guard and read no memory: conjuncts, and the negated sides of a negated disjunction
`!(a || b)`; any other part that reads memory is left out whole. The read is evaluated only where the whole guard holds, so the
row still speaks of every element that is read. This holds for scalar elements too: it amends 0061 item 10.)

**5. `f__wf` ghosts (amends 0061 item 7, 0062 item 8).** One ghost function per **(root, root path, leaf path,
state)**: the root a formal or a global, taken from the argument's root node and never from `Expr::index` (a root of
another kind is an internal error, as is a formal's number outside the parameters); the root path the member steps
from the root to a member array (F2; else empty); the leaf path the steps after the index. Its name spells all four
injectively: `hvq_<m>__<root>{_r<k>}{_m<k>}_<pre|post>`, `<root>` the formal's or the global's Viper name (each ends
in `__` and a number, so the member steps are read off from the right without entering it), `_r<k>` the steps of the
root path and `_m<k>` those of the leaf path, outermost first; empty paths over a formal are today's name, and the
ghosts and facts stand in today's order. The key is one structure in the lowering and the only source of the name, the
type and the facts; two reads that give one key two types are an internal error. Its type is its leaf's. Facts:
**(a)** per ghost, the leaf type's range; **(b)** a scalar ghost is tied only to the ghost of the same key. **A scalar
read has a key only if its address is exactly** (i) the root, at most one index `e` (none: 0), then member steps to a
leaf: root path empty, slot `offset_of(root) + e` (a global: `e`); or (ii) the root, member steps only to an array
member of scalars, then one index `e`: leaf path empty, slot `e`. The root is a pointer formal or a named global.
**Any other address** (`p[1].a[e]`, `gv[1].a[e]`, a load, a row, a by-value parameter, the result) **has no key and no
tie:** read as "the member numbers without the index", `p[1].a[e]` would be tied to the ghost of `p->a`, two families
under one ghost; **(c)** only between two different **formal** roots, both **root paths empty**, of equal leaf paths
and one state, under `block_of(p) == block_of(q)`: where both leaf paths are empty by today's test (the cell field is
the same); where both are non-empty also only for one structure type, the pointee's qualifiers ignored. An empty leaf
path never pairs with a non-empty one; none for member roots and globals (`p = &v[0]`, `q = &v[1]`: one block, and
`p->a`, `q->a` are two arrays); **(d)** the keep fact per ghost, under both atoms' guards, **over one named interval
only:** for an empty root path, a `reads_range` atom on that root whose element has the leaf, over its own slot
interval (the base offset included), or `reads(*p)`, over its one slot, each with its `ensures` partner (0061 item 7
(d) with the leaf); for a member root, only a cell atom that holds the member (`reads(*p)`), over `0 <= s < N`; for a
global, `reads(g)`, over `0 <= s < N`; for a global with a root path (`gs.a`), only `reads(gs)` or a `reads` atom on
that member, over `0 <= s < N`, `N` the member's declared count; a range atom gives no fact for a member root. **A
cell atom gives a fact only with no load on its way and no marker, and only where its member path is a prefix of the
key's member steps** (root path, then leaf path; `reads(*p)` is the empty path): `reads(p->x)` keeps nothing of `y`. A
marked range atom gives none. Every reader and writer of `wf_hvq_`, `has_atom_field` and `formal_var` takes the key;
`has_atom_field` asks for the leaf and not for the field (two `int` leaves share `v_int`). *Sound because* a ghost
stands for one family of locations (one leaf of the slots of one block) in one state, (a) to (d) are 0061 item 7's
facts per family, each (d) over slots its atom holds on every path where both guards hold; the facts are assumptions
of `f__wf` and its rows assertions, so a fact left out only adds a false alarm. *Unsound:* two families under one
ghost (`a2_wf_shared_unsound_evidence.vpr`); a keep fact over slots no atom holds.

**6. A member array as the argument (F2; amends 0061 item 3, 0062 item 4, 0063 item 1).** The pointer argument may be
the decay of an array member of scalars reached by member steps only (no load, no index) from a bare pointer parameter
or a **named global structure that is not `const`** in the contract of an ordinary function (`p->a`, `p->t.a`, `gs.a`)
and, in a loop invariant and a `check`, from a local structure, a pointer variable that is not address-taken, or such
a global. **Each widened test names these roots;** none asks for "a member of array type", which would also admit
`p->q->a`, `r->a` and `v[1].a`; a global or a member root must **be** the argument (`&g[1]` stays out). A heap
structure's array is not framed in a loop invariant (T-A) and is refused there by the framing row. `gs.a` as the
argument of a `pure` **application** is folded by the front end to an address constant: it is built only if the
constant's reader takes member steps only, offset 0, ending at the whole array; else pinned (M8). In VIR it is passed
**collapsed**, as named arrays are, never as `ElemAddr(MemberAddr, 0)`, which 0065's offset rules misread. Its block
is the member's block term (`arr_block_term`), its slots count from 0, its trigger `loc(<block term>, q_j)` (in code
over the root's variable; no bound local is needed: T-A). The declared bound is a bound row in loops and `check`s
(`out-of-bounds`). Its class has an empty leaf path: in a contract it is framed as a scalar class read is today, by
the cell atom's array part (`owns(*p)`, `reads(*p)`); in a loop by that part's place. For an application,
`apply_frame` admits **the array part of an aggregate site** (which it skips today), for a member argument only, by
the part's first slot and declared count. `*a` of F2's or F3's argument (no index) is refused in every position, as
`check.cpp` refuses it in code today.
**Session 4** (built in Commit 6)**:** in VIR the argument is the address of the whole array: a chain of member steps over a pointer formal, a global structure and,
in code, a structure local or a pointer variable; its count is the array type's. The pointer may be to a `const` structure (`const struct S
*p` with `reads(*p)`: the object is not declared `const`); a structure object declared `const`, and an array member itself declared `const`,
are refused. In code a `static` local structure counts as a named global, and the body's copy of a by-value parameter that is not `const`
as a local. `CERASTES_KEEPS`, a `do … while (0)` invariant and a getter take none of the new arguments. The front end's folded address of
`gs.a` is read only behind `kept_constant` and `address_as_written`, where its steps are the written chain's and its byte offset is the sum of those
members' offsets (what "offset 0" above means: the array's own start; questions 2018, 2020). **A ground term** (Audit M and its re-read): where
a clause quantifies over a member array that no atom of its state holds, every read of it is the default literal, and nothing in the method instantiates the clause's
trigger (a parameter with an atom in `requires` has `p == loc(block_of(p), offset_of(p))`, a global array `loc(GB_g(), 0)`): Silicon's own check of the clause then failed beside the
user's errors, an internal error. The rows of such a clause at a return and at a call stand behind one line `assert block_of(loc(<member block>, c)) == <member block>`, `c` the
class's constant: a truth by the axiom `loc_inv`, so it assumes nothing, and it needs no permission.

**7. A global array in a contract (F3).** A named global array that is not `const`, of scalars or of structures, as
the pointer argument of `cerastes_forall` and of a `pure` application in an ordinary function's `requires` and
`ensures`; not in a `pure` function's contract or body (the encoder refuses there by name: its `loaded_read` and
`value_reads_memory` skip quantifiers). Block `GB_g()`, slots from 0, framed by `owns(g)` and `reads(g)`, ghosts
rooted at the global.
**Session 4:** an ordinary function's contract is that of a function with or without a body, of a trusted one and of a lemma; a
function-pointer type's contract and a `pure` function's refuse the argument by name (a predicate reads no global at all: record 0041 item 12). In a contract it is the whole array
(`&g[1]` and `g + 1` stay out), a `static` local array is no contract name, and an application takes it only for a parameter that the callee's
contract reads through (`pick(g, 0)`, where the callee names no atom for it, is refused). A fact over `g` and one
over a pointer to it are not related in `f__wf` (item 5 (c) gives a global no such fact): a false alarm there; the method and its
callers relate them through the heap.

**8. A count that reads memory (A1; amends 0061 item 3; question 248).** A trailing argument **whose parameter is not
a pointer** may read memory through reads the site's mode accepts outside a quantifier (`s->top`, `*n`, `a[0]`, a
global scalar): no application, no `cerastes_old`, no quantifier; **a read of a named read-only object (a `const`
object of static storage, or its member) is not such a read** (refused, M8: question 1971, answered (a); a named
constant that is folded to its value is no read and is accepted as today); **refused where `E` uses that parameter in
an index or under `cerastes_old`** (the lowering's places, fact (b) and `old`'s whole-chain rule all rest on "an index
reads no memory"), in the encoder and in `check.cpp`, each pinned. Only in an ordinary function's `requires` and
`ensures`, a loop invariant and a `check`: not in a `pure` function's own contract or body, and an application's
argument for a parameter that the callee's quantified clause names still reads no memory (0062 item 7 unchanged). It
is evaluated once, at the site, in the site's state (an `ensures`: the post-state), outside the binder: its framing,
bound and flag rows and 0010 item 11's are rows of the site before the quantifier's, in evaluation order. Inside `E`
the parameter stands for that value: the framed read in a method's contract, at a call and at a return; the read's
scalar ghost in `f__wf`; the guarded read in a loop invariant, whose loop carries its place; **in a `check`, a fresh
local bound to the value before the quantifier's rows** (`fq_check_rows` drops heap-reading conjuncts from a row's
reach). *Sound because* it is one framed location's value in the site's state, the same the read has outside the
quantifier, it does not depend on the binder, and no place, tie or `old` is formed over it; an unframed read is
reported by its own row.
**Session 5** (before its code)**:** *a read through a loaded pointer is not such a read* (`s->hdr->len`, `*s->np`, a global pointer's `gp->n`: refused by name, M8, with
the pointer argument behind a loaded pointer; question 1987, answered (a)): the address of every read of the argument starts at a pointer parameter's own value, a pointer variable of the
function whose address is not taken, the result, or a named object, and reaches the read by member and element steps, through no pointer read from memory. An element's index
may itself read memory where the site takes such an index outside a quantifier (`a[a[0]]`, `s->items[s->top]` in a `check` and, over a named array, in a loop invariant; a contract refuses it
as ever): it is a step of one framed scalar read, of which nothing under the binder is formed (Audit C, SF1). The sites: the `requires` and `ensures` of an ordinary function (item 7, session 4's sense: with or
without a body, trusted, a lemma), a loop invariant and a `check`; `CERASTES_KEEPS` and a function-pointer type's contract refuse such an argument by name. What the argument is made of is a
positive list of node kinds in the encoder and, written apart, in `check.cpp` (arithmetic, conversions, `?:`, comparisons, such reads); every other kind is refused (an atom as a `bool` argument reached today's test for a read).
`E`'s test `i < n` on such an argument is no "guard that reads memory" (question 253): the parameter is one value outside the binder. The argument is the ordinary scalar read of its site, no new form: in
`f__wf` the ghost and rows of that read, in a loop its place, framing and flag rows. Only the `check` is new: `t := R` (under a guard `g` of the clause `t := g ? R : 0`), after all rows of `R` and before every row that uses it.

**9. `cerastes_old` of a member in a loop invariant (A2; amends 0061 item 12 as record 0065 built it).** Under the
binder, `cerastes_old(B[k].m…)` of a `bool` or integer leaf where `cerastes_old(a[k])` is accepted today (the same
roots, the index the bound variable itself): the entry read of that leaf, Viper's unlabeled `old` of the chain over
the `requires` sites that have the leaf, with its framing line against them. Every other shape stays refused. (Session 3: an enumeration leaf too; the entry heap is read
at the slot of the parameter's current value, so the refusal of a parameter that the function assigns, or whose address it takes,
carries the soundness; the clause may read another offset of the same range beside it, `p[k + 1].m == cerastes_old(p[k].m)`.)

**10. Applications (amends 0062 items 4, 7, 8).** A `pure` application's pointer argument that a callee atom names may
be F2's or F3's; its rows are 0062 item 7's against that block; the keep fact (iii) is not written for such an
argument. A quantified `requires` clause of the callee at such an argument (`collect_quantified_formals`,
`quantified_callee_offset`, which looks at element addresses only and is to refuse such an argument **by name** until
the form is built) is the quantifier it would be at the site: built if session 4's fixtures show it, else pinned. A
`pure` function's own parameters are unchanged.
**Session 4: built.** The fixtures show it (its `f__wf` row left out on purpose let a wrong contract verify: a must-fail test holds the row),
where the callee's clause passes the parameter bare (an offset cannot be written there today: a `pure` function's `requires` takes no address
arithmetic; the checker and the encoder refuse it all the same) and its function does not read it without an index (`*a`, `a->m`; in Commit
5 at no index without the bound variable at all, `a[r]` too, which Commit 6 lifts); else refused by name. (Commit 6:) An application over a member array is framed by a **cell atom** of the structure or of a
part that holds the array (`owns(*p)`, `reads(p->t)`, `owns(p->a)`, `owns(gs)`), without a load on its way and without a marker; a range
over structures and an `owns_block` frame nothing for it (a false `permission`; M8).
**Amended by record 0086 item 7 (S19):** the refusal of a read at no index of the quantified variable holds for every pointer argument, in a `check` and in the invariant of a `do … while (0)`.

**11. The lint (default deny; amends 0061 item 11, 0062 item 12, 0064 item 17).** It runs in `check.sh` over the
corpora, not in the tool: a rule too narrow turns a check red, no user meets it. In every claim below **the corpora**
are both: the Viper of every test and example, and that of the VIR self-test.
(1) **One trigger parser** serves every rule that reads a user quantifier; a rule that cannot read a trigger, or an
index, refuses (H1). Admitted terms: `loc(block_of(X), q)`, a leaf receiver over it, `loc(<member block term>, q)`,
`loc(GB_g(), q)` and its leaf receiver; in `f__wf` a ghost of (4); several sets only as item 3's product over one
binder list. Part K admits the first and the ghosts; each other term comes with its part. **Where a leaf term may
stand** (session 2): a `requires` or `ensures` line, a call's rows (each trigger root an argument of the call that
follows), an `ensures` restated at a `return`, and `f__wf`; from session 3 also a loop's `invariant` lines and framing rows and a `check`'s rows, by the rules of (5); a `pure`
function's contract refuses one (an `assert` whose trigger roots are all formals is taken for a restated
`ensures`: it is asserted, so nothing rests on it). The sets are the product of each binder's own terms, each choice once.
(2) **Every address term that names a binder**, in the antecedent and in the body alike, is a trigger term of the
clause for that binder and names that binder alone; in `f__wf` also the framing slot `loc(block_of(X), q)`, `X` the
root of `q`'s ghost. So every heap read under a binder is the trigger term of its class at that leaf's value or flag
field. One rule (`address_term_problem`) reads every application of the text, `loc(` and `member(` with all their
arguments. **The field:** in one method, the direct elements of a root that a user quantifier triggers on have one
cell field, on every line. **A read whose location names no binder** is admitted by its receiver: `X`;
`loc(block_of(X), offset_of(X) + E)`; and in an `assert` row, as a call's actual, `loc(GB_g(), 0)`, `loc(member(..),
k)`, `loc(block_of(Y), offset_of(Y) + K)`, `E` under the same rule; from session 2 also a leaf receiver over the first
two (`p->m`, `p[r].m`), in a `requires` or `ensures` only where `X` is a formal with a type witness; any other receiver
is refused until a program shows it (the corpora and T-A's list of shapes). **A leaf trigger term of a `requires` or
`ensures`** whose leaf an earlier atom row of the same kind holds is read, by a field, in the clause (a read that
nothing frames is its dummy, and is not asked for).
(3) **A leaf table** (structure type → leaf path → cell field), from session 2 on: the lowering names the leaves on
the method's head line beside the type witness, only on the head of a method in which a quantifier reads a member (of
an element the binder names or not: `p[i].x`, `p[r].x`, `s->n`). The lint checks it against the leaf rows over a
formal of that type and against `alloc_<type>` where the file declares it; a table that no quantifier needs is
admitted where it agrees with the file; where there is a table, the type witness of an `f__wf` head equals its
method's. (T-L: 539 files of
today's corpus hold a structure type with neither a leaf row nor an allocation method.) A root that is a formal has
the type of its witness; a call row's root has the type that the **callee's** witness gives the argument it stands in,
so the lowering writes nothing else for the lint. In a body the lint types a root by the line that makes it (the local of
the name and number of a formal with a witness, `alloc_arr_<T>`, the address of a global); for a pointer local the lowering names the structure on the head
line, `v_q__3:<type>`, only in a method with a leaf class (session 3); a word that disagrees with what the lint reads itself is
refused, and where it reads nothing the word is the lowering's alone. Where a file has no leaf row and no
allocation of the type, the table is the lowering's word alone; a read there has no atom, and Silicon asks for one.
(4) **Ghost names are parsed** against the method's formals, the globals and the table, by item 5's grammar; facts (a)
to (d) are checked per key by item 5, (d)'s interval against its atom; a tie (b)'s scalar ghost has the tied ghost's
leaf steps in its own name. Part K admits the names with empty paths only.
(5) The framing, bound, flag and marked rows of a leaf class are identified by shape, the `wildcard` row only as an
`assert`. **The framing row of a leaf in `f__wf`** (Audit TL). In `f__wf` a LEAF's framing row is one whose consequent names the
element slot `loc(block_of(X), q)`: the framed leaf is the one of the binder's term in the first trigger set, and
where exactly one of the binder's trigger leaves is not read by the antecedent it is that one; the consequent is an
`||` of disjuncts, each exactly the printed test of the slot against a site of the method that holds the framed leaf
at its table's field and whose object has the read's structure type: a range over a formal (block test, both ends, the
offset and count as the atom writes them), one cell (block and offset tests) of an atom on a formal, on a global
structure or on a pointer loaded from a formal or a global by member steps, or a global array of structures; under the
atom's guard where it has one. The atom is of the clause kind of the framed ghost's state (`_pre` a `requires`,
`_post` an `ensures`; a row triggered in both states: one kind for all its disjuncts). An array part of structures and
a nested object frame nothing in a contract (item 4). Any other conclusion of a `permission` row under a leaf
quantifier is `false` or a binder-free read's: it names no bound variable and each disjunct tests two places.
**A loop's rows over a leaf** (session 3). A *place* of a loop is one of its own `invariant` permission rows over a leaf, a range or a
cell. A framing row stands in the entry run or in the run that ends the body, and, where its consequent is not `false` or a
binder-free read's place tests, each disjunct of it is the printed
test of the read's slot against a place of THIS loop that holds the framed leaf at the table's field in the read's structure type,
with that row's own base and interval. The bound line and the flag line have their exact printed forms: under
the prior of a framing row of its leaf in each run, a bound line is asked over exactly that row's antecedent, a flag line over exactly
that antecedent, the row's test (a named array's too) and at most the bound of its element. Each framing row (`false`, or tests of
the slot) has one in the other run with the same prior, antecedent and consequent; one that is not `==> false` also has a
flag line and, over a named array, a bound line asked over what it is. **Presence:** each `invariant` line that reads a leaf's value
under a binder (outside `old`) has framing rows of that leaf in both runs and, between it and the clause before it, its own flag
line and, over a named array, a bound line whose FIRST trigger set is that leaf's (Audit BL: asked once for a member, a second
clause's rows could be missing).
**A `check`'s rows** are the run of `assert`s and permission snapshots that ends at the row mapped to the `check` and begins after
the row mapped to the `check` before it. None tests the element's slot in its antecedent (a guard that reads a field or holds a `?:`
aside); the null, liveness, bound, `wildcard` and flag rows read no heap there (`f`'s obligations and the fact may); for each leaf
whose value a row reads there is an earlier flag row of that leaf; its flag rows and the `wildcard` rows of the `d` field are the
same pairs of leaf and antecedent, compared conjunct by conjunct. These rules speak of leaf classes only; no scalar row changes its verdict.
**A literal `false` guard:** a literal `false` conjunct, at any depth of `&&`, in the antecedent of a user quantifier
or in the condition before it is admitted only in a loop's `invariant` line for whose loop **both** framing runs hold
a covering row: the entry run, the `assert`s **directly** before the loop (nothing but blank lines and the loop's own
label between), and the run that ends the body. A covering row is the row of the same prior, binders, trigger and
conjuncts without that `false`, with the consequent `false`, or `P ==> false` with the same prior `P`; anywhere else
it is refused. *Sound because* an asserted `P ==> forall D ==> false` implies `P ==> forall D ==> C` for every `C`
**in that state**: a statement between the row and the loop would change it (Audit L, B1: with an assignment there a
wrong program's text verified and linted clean). A literal `false` as the whole consequent stands only on an `assert`
or a covered `invariant` line, never on a `requires` or `ensures`, and no literal `false` is a conjunct of the
condition of a `?:` under a user quantifier (B2: the clause would speak of the read's dummy); an arm of a `?:` may be
`false`, a guarded `bool` read. **An unheld `bool` leaf** lowers to that literal: in a loop's rows over a leaf it is admitted as a
conjunct, a consequent or the condition of a `?:` where a framing row `P ==> forall D' ==> false` stands beside it with the line's
binders, `P` of the line's prior or the loop's clauses, and every conjunct of `D'` following from the line's (through C's value of a
truth, `&&`, and `!(A || B)` as `!(A)` and `!(B)`); `D'` holds no literal `false` but as the else arm of a `?:`. For the condition of a
`?:`, in an `invariant` line or a framing row: for each leaf that its first arm reads (where it reads none, each leaf the line reads
nowhere) such a row whose FIRST trigger set holds that leaf and whose antecedent does not read it; its `D'` may instead hold all the
line's conjuncts and others besides, and then also the dummy of an earlier read. An `invariant` line needs the row in
both runs (the entry run: directly before the loop), a framing row earlier in the same run (session 3). A literal `true` as the whole consequent of a user quantifier is refused (no corpus
holds one; the lowering can write one where the place of an owning member frames a read, and it is admitted by name
when a test shows it).
(6) **A count read from memory** (session 5): its reads in `E` are admitted by shape, a global scalar's cell and a member of a named global among them. A `check` binds it to a local, assigned once, by reads whose
permission and flag rows stand directly before it, in the same `check`'s group, under no condition that the value itself does not imply; from those rows to the last row that uses the local nothing changes the heap or
assigns a variable that the value reads, and no antecedent reads the location again. A loop's quantified clause that reads a location no binder names has a flag line of that location (an `uninitialized` row, never the loop's own
place row) since the clause before it, under whatever condition, and where the read stands behind a test of its own place, a `permission` row on it in each framing run; each arm of such a chain reads that one location behind its test, and the
chain ends in the dummy. **A2's `old(…)`** (session 3): in a quantifier over a member of the element on a loop's
`invariant` line or run row, every `old(` over a member slot is `old(T ? R.v_<t> : 0|false)` or `old(T ? R.d_<t> : false)`: `R` a
trigger term at a non-pointer leaf, rooted at a parameter or its copy assigned once; `T` the slot tests against every `requires`
range of that leaf and structure type, under the atom's guard, and no other (several: a `?:` chain). A scalar slot's `old` is the
scalar form's (beside a member its shape is asked, its tests are not compared). A `check` holds none. A framing row serves an `old` read if it tests `requires` ranges alone, own leaf first, in a
loop that reads that leaf under `old`; a current read if it tests the loop's places (over a parameter's range the two are one text).
An `old` read has its framing row in both runs and the flag line `old(T ? R.d_<t> : false)`, asked over exactly that row; each clause
has its own since the clause before; in a clause that reads a member under `old`, or follows an `old` flag line, each flag line
serves a value read of its own state. Each rule with twins and a mutation class.
**What the lint cannot check** (beside the lists of 0061 item 11 and 0075 item 14, which stand). *Of a read:* that a
tie (b)'s scalar ghost is the read of that root, root path and index (a tie shifted by one lints clean); that a `__wf`
row's ghost has the state, and with leaves the leaf, of the clause's read (a row cannot be aligned with its clause:
exactly one candidate for 3,424 of 8,327 rows); that a class read of a method's line stands under `old` where the
clause has it; that a binder-free read's root and index are the right ones, a class read written as one (`a[0]` for
`a[i]`) included; that two classes of **one** root are read each at its own binder (`a[i] <= a[i + 1]`: each term is a
trigger term of the clause); that a `bool` element is read at its value and not at its flag; that a read stands behind
its own membership and is not its dummy; the constant of a class's tie, and an index's constant changed the same way
everywhere (both older, pinned as listed admissions by the lint's own tests). *Of the clause:* that the site's
arguments are the program's (a scalar's value; a pointer's root, where trigger, range and reads all name the same
wrong one), and that the operators and constants of `E` are; that a read is of the right **leaf**, where trigger and
read name the same wrong sibling (a class read, one read of a clause over two leaves, a read that names no binder); a
trigger set dropped from a clause for a leaf that no atom holds (its read is the dummy; no verdict depends on it). *Of a framing row:* where its antecedent
reads every one of its trigger leaves, which of them it frames (the first set's is taken); that the atom
behind a disjunct stands before the quantifier in the contract; which of the two clause
kinds a row triggered in both states needs; that a `permission` row whose consequent names no element slot is a
binder-free read's and not a leaf's (only that its disjuncts test two places). *Of a row:* that it is there at all (but, over a leaf, a loop's
framing rows, flag lines and bound lines and a `check`'s flag rows and `d` `wildcard` rows: (5)), and in its site's
state (the entry row of a loop directly before it: only a literal `false` asks for that); that no further conjunct
narrows its antecedent; that a guard is not false, a consequent not true, and the consequent of an assumed clause
(`requires`, `ensures`) not false, in another spelling than the literal (`0 == 1`, `0 == 0`).
In a loop's and a `check`'s rows the wrong sibling leaf used alike in trigger, value, flag and
framing is not seen either, nor a binder-free `p->m` whose framing row tests the sibling leaf's cell; that a `check`'s null,
liveness and bound rows and the `wildcard` row of its VALUE field are there, or are whole, is not asked (no wrong program verifies
by it: the `d` field's `wildcard` row and the fact's own read ask for the permission; at most the category changes). **Presence compares rows with one another and not with the
clause they serve:** two reads of one leaf in one clause may miss the rows of the second, the rows of a second clause or `check` may
stand over the conditions of the first, and the framing rows and the flag line of a binder-free `p->m` may be missing. Where the literal `false` of a `?:`
condition in an `invariant` line or a framing row is covered by a row that holds further conjuncts, those are not compared: a row and the lines beside it, all
narrowed alike, lint clean.
An `old` dropped from one of two or more `old` reads of a member, or added to one of two or more current reads, in a clause that
reads it in both states, lints clean; so do the states of two reads exchanged, the framing rows of an entry read dropped where its
flag line stands over the conditions of a current read beside it, and the guard of an entry read taken in the other state in its rows
and flag line alike where the clause reads that guard in both (no program verifies wrongly by the last: the leaves of one root share
their permission) (session 3).
A loop's legal text that the lint refuses with leaves: a held member read after an unheld one that stands under the program's own
guard (`internal/pending/m4.5e3/s3/dumr2.c`, `ord_x.c`; no corpus file has one).
**A global array as the root** (session 4). The rules above take the block `GB_g()` of a global array that the file declares as a root of triggers, reads, antecedents, ghosts and
facts, in a method's `requires` and `ensures` and in the rows of a call and of a return, nowhere else: its index counts from 0 (no `offset_of`), a test of a slot against it is the whole
array (`0` and its length, nothing narrower or wider), a tie (b)'s slot is the index itself, (c) is never written, (d) stands only beside the `reads` rows of that array and their partner. A
framing row over a global's ghost is judged for scalar elements too: each disjunct is the exact test against an atom of the ghost's state. *Not seen there:* the same wrong global in
every place of a clause; a framing row that is not there where another row names the same ghost; in a call's, a return's or a function-pointer conversion's row, a read without the array's own test; in the framing row of a
quantifier over a FORMAL, a disjunct over a global block without its bounds (the scalar rows of a formal were never judged whole); the place tests of a leaf that no binder names (`gv[r].x`).
**A member array as the root** (session 4, Commit 6). The same with the block `member(X, k)`, `X` a chain of member steps over a parameter, a local or a global's address, where the
method states the block's length (which tells slot 0 of such an array from a leaf's receiver): ghosts with the root path's `_r<k>`, a tie (b) of its element reads, (d) by the array part
of a `reads` cell atom and its partner over exactly the declared count, no fact from a range. In a loop's lines and a `check`'s its framing rows are the exact tests against this loop's
places, and its bound and flag rows are asked for per clause, as a leaf's are. **For both block roots:** every ghost has a framing row in its `f__wf`, also where the row stands behind an
application; each read chain of a clause holds its own array's test; the ground line of item 6 stands only before a return's or a call's row over the same block. *Not seen:* the same wrong member array, or the
same member of another structure, in every place of a clause; a tie of its ghost to another read's scalar ghost (`hv_e<n>` names no root); a call's or a function-pointer conversion's row, or a `check`'s row of a callee's
clause or of the fact itself, that reads the dummy; an application's permission row one slot wider than the array; the obligation lines of an application over it in a loop invariant (that they are there, and over the whole interval); a framing row dropped where another row of the method names the same ghost; the
quantified row of a callee's clause left out of `f__wf`; in a loop, a narrowed test of its place where that is named through a call's temporary. (No verdict depends on the block that an
unheld array's trigger names: its read is the dummy.)
**A count read from memory** (session 5, Commit 7). *Not seen:* that the argument is the right read or of the right state: the `f__wf` ghost and its framing row, a contract's, a call's, a return's and a `check`'s rows (one local for two arguments,
another structure's count in every place of a clause); the arithmetic of a `check`'s local over the right reads (`p->top - 1` for `p->top`); a count's `overflow` row (that it is there); a loop over a local named array whose count is that array's element (`a[j]`), without rows; in a loop, two reads of one count in one
clause, the first under a condition of its own: the flag line of the second dropped; the flag line of a count that the function ignores; the flag line and the framing rows of a binder-free read in a
clause without a quantifier.
**Each of these limits has a carrier:** a must-fail test, or a class of `viper_mutate.py`, that turns red when the
lowering makes that very fault. Commit 1 shows the carrier of each limit that today's text already has, by planting
the fault, and names it under "As built"; **a limit without a carrier blocks the commit.** A fault on which no verdict
depends needs none: the wrong state in the *trigger* of a framing row whose condition reads no ghost (the row asserts
the same proposition, and an assertion does not depend on its trigger).
**A refusal of legal text, and no limit of the net:** (5) refuses a `false` that the program itself writes in the
quantifier's function (`false && a[i]`, `(c && false) ? x : y`), and the `false` that is the dummy of an unframed
`bool` read (`return p[k];`, `p[k] ? x : y` where nothing frames `p[k]`: also in a program that verifies because its
range is empty). No corpus has either; an exception is made by the source line or by the framing row that stands
beside it, never by loosening (5). With leaves also: a framing row under an
atom whose guard reads an element or through a loaded pointer (`g[k] ==> reads(..)`: the clause's guard is a `?:` chain, the row's a ghost, and the rule does not match them; through
a loaded pointer the clause itself is refused, by (2)); and beside a quantifier, by older rules, for scalar elements
too: `owns(*gp)`, `owns(*gs.t)`, `owns(*v->w->t)`, `owns(*v)` with an array `v->t`, a pointer leaf to a structure with
an array member, a caller of a function with `reads_range(p + 1, n - 1)`. The tool accepts these contracts; no corpus
file has one (programs: `internal/pending/m4.5e3/s2/drafts/`; home: `internal/notes/m8.md`).

**12. Categories and tags:** none new. A message names the read with its members ("in `f`: reads `p[i].x` without
owning it"); `count_text` prints a global or member argument instead of `...`.

## Tables

Session 1's outcomes (2026-12-27; base `104d615009`; the full tables: `internal/pending/m4.5e3/s1/`, `t-a-lower.md`, `t-a-lower-shapes.md`, `t-a-check.md`, `t-a-encode.md`, `t-s-f1a.md`, `t-l.md`, `t-f.md`).

**T-A** (by reading; three agents). No reader of the ghost's key and no walker of the class key beyond those the planning's surveys name; none of the listed functions was renamed or split. The walkers that go through `vir::bound_read`: in `encode.cpp` `forall_classes_in`, `forall_class_order`, `forall_widened_read` (`forall_multi_class_why` and `forall_later_class_arithmetic` follow from them); in `check.cpp` `forall_shape`, `forall_classes_in`, `forall_first_class`, `forall_widened_read` with the helper `read_not_indexed_by_bound` (`forall_multi_class` follows); in `lower.cpp` `fq_collect`, `fq_binder_class`. Item 5's key can be the only source of a ghost's name. By reading, no non-formal root reaches the ghost's key today (Part K makes one an internal error; its audit looks at a getter's result and at place arguments).
- **F2's roots, single read `X.a[e]` framed today:** a parameter's `p->a` in a contract, a loop invariant and a `check`; a local structure's `s.a` in a loop invariant and a `check`; a global structure's `gs.a` in all three; a pointer variable's `q->a` in a `check` and, in a loop invariant, where it points into one of the framed places; a heap structure's array not in a loop invariant. Read, not probed: session 4 runs one single-read probe for each root and mode first.
- **The collapsed argument** needs more than the six places the surveys counted (`forall_loop_base`, the contract's base test, `apply`'s root test, a new refusal of `*a` in a contract, `quantified_callee_offset`): each is a root test that the bound-local form needs too, so the collapsed form stays (counsel).
- **For Part F1b:** the lowering's array and range places store the leaf's type and not the structure's; item 4's static test needs a field for it.
- **A pointer leaf** passes the value rules as a pointer element does.

**T-S for F1a** (29 hand-built fixtures, 2.9 to 9.8 s each, every outcome as predicted at the first run, every planted `assert false` reported): built as written for two slot classes with one and with two leaves each, 8 sets in a method and, in one state, in `f__wf` (with both states: session 2), nested steps, a `bool` and a pointer leaf, facts (c) and (d) per leaf (each wrong-contract twin fails at its own row; with a fact that relates two leaves, planted on purpose, it verifies), a marked root with a member step.

**T-L.** The holes the planning's survey read are there on today's text: a body read of another root, slot, leaf or field lints clean, `member(X, q0)` is admitted, a ghost's name is checked by its prefix, and one rule passes a row whose index it cannot read. The rules of item 11 (1), (2) and (4) admit every occurrence in the corpora, counted before they were written (the field rule per method and the two literal rules: with Commit 1). No rule needs an edit of `witness_entries` or `lint_quantified_rows`. The leaf table takes T-L's third outcome (the head line), from session 2.

**T-F.** F-1 to F-4 are the plan's, each row seen to print a diagnostic that its part lifts. **One row outside them:** `tests/memory/negative/const_stat_struct_reject_quantifier.c` L22, a count read from a `static const` structure: question 1971 (item 8 keeps the pin). In the VIR self-test no case outside the plan's lists changes; `selftest_cases37.inc` 916 holds "Part F" in its expected string.

**Tables, session 2** (2026-12-27; base `fbbfcbde7d`, its code `c8a2f7b72d`'s; `internal/pending/m4.5e3/s2/`). **T-S:** the largest product of trigger sets that the limit of 8 lets through in `f__wf`, every leaf read in both states (three binders of two leaves each: 64 sets), verifies in 4.6 s and its twin fails in 8.5 s: the limit does not count the states. A row whose path reads another leaf of its class is proved with its own leaf's set alone, with the other's alone and with both (an asserted quantifier is proved for a fresh value, whatever its trigger): the second set is the lint's need (item 11 (2)), and is written. One ghost for two leaves, and `p[1].x` tied at `p[0].x`'s slot, each let a wrong contract's fixture verify when planted; with two ghosts and the right slot it fails. Every planted `assert false` was reported. **T-L, the third outcome:** the leaf table on the head line, `cerastes:struct-leaves <type>=<path>:<cell field>,…` before the type witness (item 11 (3)); the lowering writes nothing else for the lint: the type of a call row's root is the callee's formal's, read from the callee's own witness.

**Tables, session 4** (2026-12-28; base `abeeeb3ef8`; `internal/pending/m4.5e3/s4/`). **T-A, F2's roots,** one element read in a program for each root and mode: framed today in every one of item 6 but a heap structure's array in a loop invariant. **T-S:** 113 hand-built fixtures for both parts, each outcome written down before its run, 6 to 24 s (one probe of a failing call over a local `s.a` took 84 s); every planted `assert false` reported. Item 10's callee clause is shown at `p->a` and at `g`. Each fault of item 5 planted on purpose let a wrong contract verify: one ghost for `p->a` and a formal, for `p->a` and `q->a`, for a global and a formal; `p[1].a[0]` tied as `p->a[0]`; a keep fact from a range atom, from `reads(p->n)`, for an application; fact (c) for a member root in two ways; a callee clause's `f__wf` row left out. **T-F:** the plan's flips and one self-test case outside them (question 1984); of the lint's own tests four entries (question 1985).

## As built

**Commit 1 (Part K, session 1; items 3, 5 and 11 (1), (2), (4), (5)'s literals).** No gate opens: every form of item 1 is refused as before.
- **The matcher** `vir::bound_read` (`vir.h`, `vir.cpp`) answers with one of five kinds: a class read (the argument, `c`, the leaf path); an unindexed read through an argument; a read through an argument whose index names the bound variable in another form; any other address that names it (a second index, a load in the chain, a base that is no argument, a chain that ends at no leaf); none. A trigger, a ghost or a row is built from the first alone. The walkers of the class key in the encoder, the checker and the lowering read through it. Shape tests of their own keep, and are no walkers of the key: `marked_reads`, the `Deref` rule and `old_in_invariant` (`check.cpp`), `forall_loop_body_ok` and `old_element_in_quantifier` (`encode.cpp`), each an acceptance gate that a later part opens; and `fq_base_formals` (`lower.cpp`), which collects the formals that a call binds (session 4 edits it). **Which stage refuses an unmatched read** (item 3 says "the encoder and `check.cpp`"): the first that meets it; `a[0][i]` in a loop invariant is `check.cpp`'s, everything else today's encoder's; the lowering's internal errors stand behind both. The encoder's count of indexed reads beside its walkers catches a total loss only (reads counted and none found, or the reverse): an internal error.
- **The key** `HvqKey` (`lower.cpp`): root, root path, leaf path, state; the root from the argument's root node. Two types under one key are an internal error (the type was overwritten before). Fact (c) carries item 5's condition on the root paths and the structure type, fact (d) and the consumers stop at a member path by name. **What no program reaches yet** and session 2 tests: `internal/notes/m4.5e3.md`.
- **The lint:** one trigger parser (`parse_trigger_term`) behind every rule that reads a trigger, and one parser of a ghost's name (`parse_ghost_name`) in the declaration rule and the fact rules (the tie rule and the framing slot compare the end of the name with the formal's, which holds the formal's number); `address_term_problem` in place of `computed_loc_problem` (every application that names a binder is a trigger term, or gives no address, or is the framing slot; a renaming word such as `let` is refused); `lint_root_fields`; the literals `false` and `true` as (5) has them. Four rules that passed what they could not read refuse it now; one was reachable (an index of the first binder in another form). The battery (21 corpus files, one planted fault each; refused by the hardened lint, by the lint before): a body read of another root 33 of 33 (8), at another slot or leaf 204 of 204 (52), of another field 51 of 51 (23), a framing slot over another root 6 of 6 (1), a literal `false` guard 75 of 76 (30; the last is an equivalent text), a literal `true` consequent 75 of 75 (13). Two fixtures of the lint's own tests changed, each of which pinned what item 11 closes: a row with the literal consequent `true`, and ghosts named after a root that is no formal. 14 mutation classes `fq-*`.
- **The limits' carriers** (item 11; `internal/pending/m4.5e3/s1/carriers.md`: each fault planted in emitted Viper and run on the pinned Silicon):

| Limit | Turns red |
|---|---|
| a tie's slot shifted by one | `ptr_spec_wf_ties_wrong.c` (+1), `forall_wf_tie.c` (+1, -1) |
| a tie to another formal's ghost at its slot | `negative/forall_wf_tie_wrong.c` |
| a `__wf` row in the wrong state | `negative/forall_wf_state_wrong.c` (an obligation; a framing row whose condition reads a guard's ghost) |
| a binder-free read's root | `negative/forall_unindexed_root_wrong.c` (a contract), `negative/forall_unindexed_root_loop_wrong.c` (a loop) |
| a class read written as a binder-free one | `negative/forall_ensures_three_wrong.c`, `negative/forall_max_index_smaller.c` (a loop) |
| a `bool` element's flag read for its value | `negative/forall_bool_elements_wrong.c` |
| a read left out behind its membership | `negative/forall_unindexed_read_wrong.c` |
| two classes of one root read at each other's binder | `negative/forall_neighbours_caller_unsorted.c` (a clause and its call row), `negative/forall_sorted_loop_reversed.c` (a loop's invariant): each loses its expected error |
| an `old` dropped from a class read | `negative/forall_old_kept_wrong.c` (an `ensures`), `negative/inc_all_second_invariant_wrong.c` (a loop's invariant) |
| the constant of a class's tie; an index's constant changed everywhere | `negative/ptr_spec_forall_offset_index_wrong.c` (an index's constant), the self-test's `e2c4_two_args_p_p1_false_fail` (a tie's) |
| a site's argument: a scalar's value; an operator or constant of `E` | `negative/forall_ensures_three_wrong.c` |
| a pointer argument's root, everywhere the same wrong one | `negative/forall_unindexed_root_wrong.c` |
| a row in another state than its site's | `negative/forall_invariant_entry_state.c` |
| a row that is not there | `negative/forall_site_overflow.c` with `viper_mutate.py`'s `assert-dropped` |
| a row narrowed by one element | `negative/forall_invariant_outside_array.c` (framing), `forall_check_local_unwritten.c` (flag: the category changes), `forall_site_one_past.c` (a read's obligation); not shown for an arithmetic obligation, whose tests fail at every element |
| a guard false in another spelling | `negative/array_rows_forall_beside_unframed.c` (framing), `forall_check_local_unwritten.c` (flag: the category changes), `forall_site_overflow.c` (obligation), `forall_ensures_three_wrong.c` (clause), `forall_not_converse_only.c` (a negated clause) |
| a consequent true in another spelling | the first four of the same |
| the consequent of an assumed clause false in another spelling | `negative/forall_unindexed_root_wrong.c` (its quantified `requires`) |

  Each row was run on the text of the test it names, but two: the tie rows were planted in a file of four functions, three of which are `forall_wf_tie.c` and the fourth `forall_wf_tie_wrong.c` (the same method texts), and a wrong state in the *trigger* of a framing row whose condition reads no ghost was planted once and changed no verdict (item 11).
- **A `false` that a program writes** is not folded by the front end and stands in the Viper. Rule (5) refuses the text of `false && a[i]` (a contract's `__wf` row and a `check`'s too) and, in C++, of `(i < n && false) && a[i]`; in C a conversion hides the second, and `a[i] && false` puts the literal into the consequent, which the rule does not read. No program of the corpora has one.
- **Proof:** the whole baseline of `104d615009` twice, before and after the audit's fixes, each on one frozen build: 17,738 Viper files and their maps, 6,720 rejection runs (tag, line and raw text), the self-test's 11,230 files: 0 differ. Between the second proof and the commit only a rejection case of the self-test (1,796 for 1,795), one new must-fail test and the lint changed. The hardened lint over the same files, the new tests' and the self-test's 5,615: 0 refused; its test scripts pass (3,240 and 200 tests, and the token table's).
- **Audits:** **K** (Opus): passed; about 2,700 probe runs and 981 runs of the tests that name a quantifier, base against snapshot: 0 differ. Two should-fix, both from hand-built VIR only and fail closed, taken: the internal error of a root that is no parameter ended in an uncaught exception; the checker let a getter's result stand at a parameter that its quantified clause names (the base then used the ghost of formal 0). Its re-read (Opus): passed. **L** (Opus, the lint, the base lint as the oracle): three blocking items, each a hole of the net that the base lint has too and none a wrong verdict of the tool: the covering row of a literal `false` before an assignment; a literal `false` as an assumed clause's consequent or in a read's membership; four kinds of fault missing from the list. Closed; its re-read (Opus) found the two rules closed and two kinds more for the list, taken as words with their carriers. Reports: `internal/pending/m4.5e3/s1/auditor-report-1.md` to `-4.md`, `counsel-report-1.md`, `-2.md`.
- **Tests:** seven, `forall_wf_tie.c` and in `negative/` `forall_invariant_entry_state.c`, `forall_wf_tie_wrong.c`, `forall_wf_state_wrong.c`, `forall_unindexed_root_wrong.c`, `forall_unindexed_root_loop_wrong.c`, `forall_old_kept_wrong.c`; no `expect:` line, golden or self-test expectation changed.

**Commit 2 (Part F1a, session 2; items 2, 3, 4 in contracts, 5, 11 and 12).**
- **What is accepted:** in the `requires` and `ensures` of an ordinary function, a trusted one and a lemma, `p[i ± c].m…`, `p[r].m…` and `p->m` of a parameter of the quantifier's function that points to a structure 0064 item 2 takes as a range's element; the leaf a `bool`, an integer, an enumeration, a pointer (a pointer to a function too); `cerastes_old` of it in an `ensures`.
- **Three gates, one predicate each:** `Encoder::member_reads_under_binder` with `forall_body_ok`; `check.cpp`'s `forall_member_read`, which names the reads that `bound_read` answers as class or unindexed ones, and marks the admitted member steps, so that `&p[i].x` as a value keeps the whitelist's refusal; the lowering's internal errors behind both.
- **Item 4, by kind of site** (`fq_leaf_site`, `fq_leaf_block`, `fq_leaf_cell`): a range over the read's structure type, its base offset included; each cell of a cell atom on the argument's own kind of object (`owns(*p)`, `reads(p->x)`, `reads(p->t)` with a leaf below `t`) and of an `owns_block` of it that is the read's leaf, tested on the element's slot by block and offset, the atom's pointer a parameter, a global structure's address or a pointer read from memory (`reads(g)` with `p == &g`, `reads(*s->h)` with `p == s->h`: `forall_struct_sites.c`); each under its atom's guard; a global array's atom takes the range branch, which has no code of its own for it (no verdict can rest on it before session 4 passes a global, so no test). Not built: the two of question 1979, an array part of structures in an `owns_block` block (refused as heap storage, question 348). A marked site frames no read of the entry state; a read-only block, a whole heap array, a site of another type or leaf give nothing.
- **Item 5:** ghosts `…_m<k>…` per leaf and state; (b) ties `p[e].x` and `p->x` of a pointer parameter to the leaf's ghost where the contract quantifies over that leaf, by the two address forms and no other; (c) between two parameters of one structure type and equal leaf paths, under the block equality; (d) by an atom that holds the leaf (`reads(p->x)` keeps `x` and not `y`). **The leaf table** stands on the head line of every method in which a quantifier reads a member.
- **Proof:** on snapshot f2 (`750e51fedb`, the source of the commit) against the base `fbbfcbde7d`: 17,908 Viper files with their maps, 3 differ, each of the two tests whose source this session's first two commits changed; the self-test's 11,382 files, 0 differ; 6,720 rejection runs, F-1's two rows gone (both modes of one line), every other tag, line and raw text equal. The self-test's floors: 5,743 and 1,811.
- **Audits:** **T** (Fable, the semantics, 263 programs of its own): passed; no wrong program or contract verified, nothing blocking; one should-fix: two framing sites on which no verdict can rest had no test (removed, question 1979). Its re-read (Opus, 41 programs that try to state such an alias, f1 against f2 on 316 programs): passed; two should-fix, both tests (`keep_head` failed for another reason than its header said; a global structure's atom and a loaded pointer's had none), taken. **TL** (Opus, the lint, the base lint as the oracle): three blocking items, each a gap of the net and none a wrong verdict of the tool: the framing row's rule looked at the first trigger set, which was another leaf's in each of the 78 emitted rows with several leaves of which exactly one is not read by the antecedent (the lowering prints the row's own leaf first now, and the lint checks it by the antecedent too); one spelling of a disjunct was read and every other passed; the leaf of a read in a clause was missing from the list of limits. All closed, and an older fault of the lint found on the way (record 0065 item 8's rule compared a compound count without its parentheses, for scalars too). Its re-read (Opus): one blocking item more, a framing row with nothing owned before the quantifier was not judged (repaired; none of the 652 leaf rows emitted then had the form, a test has it now), and one more limit with its carrier; confirmed by the same auditor on every earlier plant, 10,041 emitted rows compared, none skipped that was judged before. The repair's author found the limit of the atom after the quantifier. Reports: `internal/pending/m4.5e3/s2/auditor-*-report.md`, `counsel-report-*.md`.
- **Tests:** 30 files `forall_struct_*` in `tests/memory/`, the page's example and its wrong twin, 52 self-test cases `fqm_*` that go to Silicon (28 must fail, each at the row it is there for) and 15 refusals; the self-test's `e2c4b_rej_forall_struct_pointee` is re-pointed to `p[i].a[0]` (its old program is a positive now); F-1's row is gone.
- **Carriers of item 11's limits with leaves** (`internal/pending/m4.5e3/s2/carriers-2.md`, `-3.md`, `-4.md` and, for the `requires` row, `auditor-tl-report.md`: each fault planted in emitted text that the lint takes, and run on the pinned Silicon):

| Limit | Turns red (`tests/memory/negative/`) |
|---|---|
| a tie's slot shifted by one, with a leaf | `forall_struct_facts_wrong.c` (`slot_second`) |
| an `f__wf` row written over the sibling leaf | `forall_struct_leaf_apart_shared.c` (`apart_all`) |
| a member read that names no binder, over the wrong parameter | `forall_struct_unindexed_wrong.c` (`pick_other`: `p[r].x`; `first_other`: `p->x`) |
| the same read at the sibling leaf | `forall_struct_unindexed_sibling_wrong.c` (`pick_sib`, `first_sib`) |
| the sibling leaf in a clause, trigger and read alike: a `requires` | `forall_struct_member_wrong.c` (its `postcondition @ L53`) |
| the same: an `ensures`; and one read of a clause over two leaves | `forall_struct_two_leaves_value.c` |
| a framing row triggered in both states, over an atom of the wrong clause kind | `forall_struct_old_other_leaf.c` (`keep_unheld`) |
| a leaf's framing row replaced by a true test of two places | `forall_struct_types_unframed.c` |
| the leaf a row frames where its antecedent reads all of them (its sets exchanged and the other site) | `forall_struct_types_unframed.c` (`other_member_held`) |
| a framing row by an atom that stands after the quantifier | `forall_struct_types_unframed.c` (`atom_after`) |

- **Limits, each fails closed:** a leaf is framed only by a site that holds it in an object of its structure type (`int *q == &p[0].x` with `owns(*q)` frames nothing: `permission`); a parameter whose only atom is an `owns_block` has no facts (a) to (c) for its ghosts, as for scalars; a read of the return state outside a quantifier (`100 / p[0].x` in an `ensures`) is not tied to a quantified `requires` when no quantifier of the `ensures` reads that member: older, for scalars too, pinned now (`negative/forall_struct_post_read_false_alarm.c`; the way out is `cerastes_old(p[0].x)`, `forall_struct_old.c`); one failing `check` over a clause that bounds eight members had no verdict in 200 s with 16 provers and took 15 s with one (the eight sets are not the cause: one set was as slow); a call of a function that reads a range over a structure of many members multiplies the text with each member (question 1528), with a quantifier or without.

**Commit 3 (Part F1b, session 3; items 2, 3, 4 and 11 in loop invariants and `check`s, 12).**
- **What is accepted:** in a loop invariant a class read of a leaf, and an unindexed `p[r].m`, `p->m` beside it, over a bare pointer parameter with a range over the structure in `requires` (the range may start at an offset, `owns_range(p + 1, n - 1)`), a local array of structures and a global one; in a `check` a class read over every pointer argument that the scalar quantifier takes there (a parameter, a pointer variable, one heap structure, a named array, a `const` automatic one). **Refused by name:** in a `check` an unindexed member read (question 259) and a pointer leaf; in a loop invariant a pointer variable that is no such parameter; the limit of 8 holds in both.
- **The gates:** `Encoder::member_reads_under_binder` with `forall_loop_body_ok`, which looks below the member steps, and a root test on the unindexed path (a conditional argument would have reached an internal error); `check.cpp`'s `forall_member_read`, which asks for the kind of site, and `forall_shape`; the lowering's internal errors behind both.
- **The lowering:** `inv_leaf_hits` and `inv_leaf_read`, a branch of their own in `inv_framing_any`: a leaf read is framed by item 4's places alone, each with the structure type of its slots (`elem_st`), and a scalar class keeps its text. `fq_check_rows` writes its rows over the leaf's receiver. The head line names the structure of a pointer-local root beside the leaf table.
- **Proof:** on snapshot b1 (`fc6b3a5aa2`) against the base `f7956220ce` (S15's merge of this branch): 18,336 Viper files with their maps, the self-test's 11,734 files and 6,755 rejection runs with their raw texts: 0 differ; one rejection test gone (question 1980). After it one change of `lower.cpp` (Audit B's first point), in a branch that only a leaf over a named array in a loop invariant enters: the self-test's 11,734 files and 1,434 files of the quantifier tests, 0 differ; the whole comparison was run again on the sources of Commit 4, which hold these: Viper, maps and self-test 0 differ; of the rejections only the texts of the five `old_loop_forall_reject_*`, which Commit 4 changes (same tag and line). The self-test's floors: 5,918 and 1,849.
- **Audits:** **B** (Fable, the semantics, 150 programs of its own): passed; no wrong program verified, nothing blocking. Two should-fix, taken: an array of structures that the loop does not hold gave its `permission` and an internal error beside it (item 4, the rows of a named array); `main`'s global array had no test. The re-read of the repair (Opus, 38 programs, the snapshot after the repair against the one before): passed, nothing to fix. Its note: `permission` stands alone only where the clause holds of the dummy value (0, `false`); `p[k].x == 5` over an array that the loop does not hold gives `invariant-entry` and `invariant-preserved` beside it. **BL** (Opus, the lint, the base lint as the oracle): three blocking items, each a gap of the net and none a wrong verdict of the tool: presence was asked once for a member and not for each read; the cover of a `?:` condition took any `==> false` row; slot tests and lengths were dropped before two rows' conditions were compared. Closed; its re-read (Opus) closed two and found two more on the first (an unheld member's row excused every other clause; rows copied from another read's conditions pass): the first repaired, the second a limit with its test. The same auditor confirmed both on the final lint (4,552 mutants, none looser than before the last change). None looser than the base on 1,241 scalar cases. Reports: `internal/pending/m4.5e3/s3/`.
- **T-S** (hand-built Viper, before the code): every form as item 4 says, 4 to 18 s with two members; the `assert false` planted at each method's and loop's end of 22 verifying fixtures were all reported; no wrong program verified without a planted fault.
- **Tests:** 38 files: `forall_struct_loop_*`, `forall_struct_check_*`, `forall_struct_const_local*`, `forall_struct_reads_apart.c`, the scalar pair of the `check`'s reach (`forall_check_scalar_reach*`) and the pair that session 2 owed (`forall_quotient*`: an overflow of a division at a quantifier); a page's example and its wrong twin; 51 self-test cases that go to Silicon and 10 refusals. `negative/forall_struct_reject_code.c`, `fqm_rej_check` and `fqm_rej_loop_invariant` live on as positives with their twins (question 1980, the owner's (a)). The gap of Commit 1's mutation lane has its test: a framing row that fails at the end of the body alone (`negative/forall_struct_loop_unframed.c`, `later`).
- **Carriers of item 11's limits in loops and `check`s** (`internal/pending/m4.5e3/s3/carriers-1.md`: each fault planted in emitted text that the final lint takes, and run on the pinned Silicon):

| Limit | Turns red (`tests/memory/negative/`) |
|---|---|
| the sibling leaf used alike in trigger, value, flag and framing: a `check` | `forall_struct_const_local_wrong.c` (`false_check`) |
| the same: a loop invariant | `forall_struct_const_local_wrong.c` (`false_entry`) |
| a binder-free `q->y` whose framing row tests the sibling's cell | `forall_struct_loop_binder_free.c` |
| two reads of one leaf in one clause, the second's rows dropped | `forall_struct_check_second_read.c` (a `check`; a loop) |
| the rows of a second `check` or invariant written over the first's conditions | `forall_struct_reads_apart.c` (a `check`; a loop) |
| the framing rows of a binder-free `p->m` dropped | `forall_struct_loop_binder_free.c` |
| its flag line dropped | `forall_struct_loop_binder_free_unwritten.c` |
| the framing, bound and flag rows of an unheld read narrowed alike, behind a `?:` condition with a literal `false` | `forall_struct_loop_global_unheld.c` (`guarded`) |

- **Limits, each fails closed:** the kinds of place that are not built (question 1981; pinned, `negative/forall_struct_loop_member_false_alarm.c`); a `check`'s guard over one member does not excuse another (`negative/forall_struct_check_guard_false_alarm.c`); a local array of structures with about eight members gets no answer, with a quantifier or without (question 1982; older).

**Commit 4 (Part A2, session 3; items 9 and 11 (6) for `old`).**
- **What is accepted:** in the function that a quantifier of a loop invariant names, `cerastes_old(p[k].m…)`, `k` the bound variable itself, the leaf a `bool`, an integer or an enumeration, through a bare pointer parameter that the function never assigns and whose address it never takes, with an `owns_range` or `reads_range` over that structure in `requires`: the roots of the scalar form. Its value is the entry state's, inside a second loop and an inner loop too. **Refused, each at the tag and line of the scalar form:** a pointer leaf, another index (`p[k + 1].m`, `p[0].m`, `p->m`), `cerastes_old(p[k]).m`, an assigned or address-taken parameter, a local or a global array, a parameter that only a cell atom holds, a `check`. A clause may compare it with a read at another offset (`p[k + 1].m == cerastes_old(p[k].m)`, two slot classes, within item 3's limits).
- **The refusal of an assigned parameter carries soundness:** the entry read takes the entry heap at the slot of the parameter's CURRENT value (T-S: over the body's copy a wrong claim verifies). It stands in `check.cpp`'s `old_in_invariant` alone (the encoder meets the invariant before the body's assignments); behind it the lowering raises an internal error (`entry_root`).
- **The lowering:** `entry_range_places` keeps the `requires` ranges over a structure per leaf; `old_in_invariant` and `inv_entry_read` read the leaf's receiver under Viper's unlabeled `old` over them, with a framing line against them.
- **Proof:** on the sources of this commit (`4a326cad20`) against the base `f7956220ce`: 18,336 Viper files with their maps and the self-test's 11,734 files 0 differ; 6,755 rejection runs: the texts of the five `old_loop_forall_reject_{cell,offset,pointer_element,scalar,trailing_index}` changed (they speak of members now), same tag and line. The self-test's floors: 5,940 and 1,860.
- **Audits:** **O** (Opus, the semantics): passed; no wrong program verified, nothing blocking; its should-fix (the pages, the lint's rule, more tests) are in this commit. **OL** (Opus, the lint's rule, Commit 3's lint as the oracle): the rule holds; one blocking item, three faults of a clause that reads a member in both states had no test: landed (the table below), no change of the lint; 253 mutants of scalar text judged as before.
- **Tests:** 9 files `forall_struct_old_loop*`, the tutorial's example and its wrong twin, 22 self-test cases that go to Silicon (`fqm_old_*`) and 11 refusals. Two rows over two ranges were left out or cut to one element: a false claim there takes 250 s and more (question 1982).
- **After it, a test only:** `negative/forall_struct_loop_entry_unframed.c`: the mutation lane found that no must-fail noticed the framing rows before a loop's first turn (the lint refuses their loss).
- **The `old` of a leaf's value dropped** with its flag line and framing left is refused now (Commit 1's list has it for scalars, with its test); one of two such reads in one clause is a limit:

| Limit | Turns red (`tests/memory/negative/`) |
|---|---|
| an `old` added to one of two current reads of it there | `forall_struct_old_loop_rows_wrong.c` (`adds`) |
| the states of two reads of a member in one clause exchanged | `forall_struct_old_loop_rows_wrong.c` (`swaps`) |
| the rows of a second clause under `old` written over the first's conditions | `forall_struct_old_loop_rows_wrong.c` (`two_clauses`) |
| the framing rows of an entry read dropped, its flag line over the conditions of the current read beside it | `forall_struct_old_loop_rows_wrong.c` (`raised`) |
| an `old` dropped from one of two `old` reads of a member in one clause that reads it in both states | `forall_struct_old_loop_wrong.c` (`two_reads`) |

**Commit 5 (Part F3, session 4; items 1, 5, 7, 10 and 11 for a global).**
- **What is accepted:** in the `requires` and `ensures` of an ordinary function (without a body, trusted and lemma too), a named global array that is not `const`, of scalars or of structures, as the pointer argument of `cerastes_forall`, and one of scalars as that of a `pure` application, in an application for a parameter that the callee's contract reads through. A read at another index beside the bound one (`a[r]`, `gv[r].x`) too. **Refused by name:** a `const` array, `&g[1]`, `g + 1`, `*a` and `a->x` of it, a `pure` function's and a function-pointer type's contract (a predicate reads no global at all: record 0041 item 12), a getter, a parameter that the callee does not read through.
- **The gates:** the encoder's `ordinary_contract` with `reject_named_array_in_contract`, `forall_base_ok` and the application's argument loop; `check.cpp`'s one predicate `array_argument`; the lowering's `hvq_root_if` and `hvq_root_of_place`, the only makers of a root, behind both.
- **Item 5:** the ghost's root is a kind (a formal, a global) and a number, so the two can never meet; it is taken from the argument's root node or from the place of a scalar read. Facts for a global: (a); (b) for `g[e]`, `gv[e].x`, slot `e`; (d) by `reads(g)` alone, over `0 <= s < N`; no (c). A global array's slots count from 0: no `offset_of` term.
- **Item 10:** a callee's quantified `requires` clause at a global is built: its rows stand in the method, in `f__wf`, at the call and at the application; the case `fqg_app_quantified_no_fact_fail` and `negative/pure_global_quantified_wrong.c` turn red when its `f__wf` row is left out. `a[r]` beside the bound read in such a clause is refused here and lifted by Commit 6; no test pins that refusal, on purpose. The two conditions are asked of the callee's `requires`; a quantified `ensures` of it may read `*a`, and nothing of such a clause is written into the caller's `f__wf` (Audit G: sound).
- **Proof:** on snapshot f3 (`a579ef1a23`, the sources of the commit; after it one refusal case of the self-test was taken out and the expected text of another shortened, no other source changed) against the base `abeeeb3ef8` (the merge of the tree `89aeba1843`, whose joint full check is green, into this branch): 18,856 Viper files with their maps and the self-test's 11,938 files, 0 differ; of 7,114 rejection runs with their raw texts two differ, F-2's file in its two modes. The self-test's floors: 6,005 and 1,929. The merge itself was proved by ownership: every one of its 37,712 Viper files and maps, 11,938 self-test files and 7,114 refusal texts is the file of the one side that changed it, but for the 12 files that session 3 added last, which were run (44 passed).
- **Audit G** (Opus): passed; 96 programs of its own; no wrong program or contract verified, nothing blocking. Two should-fix, both tests (a pin with an old line in the snapshot; five forms that the record names and no C test held: `forall_global_contract_forms.c`, its wrong twin, three rows of `_reject.c`), taken. Its notes: a contract with five ranges and two quantifiers has no answer in 280 s, over parameters on the base too (exit 3); an application over `reads(g)` has no keep fact (item 10). Report: `internal/pending/m4.5e3/s4/auditor-g-report.md`.
- **The lint:** the rules of item 11, "A global array as the root", with 9 mutation classes `fq-block-*` (none of their mutants over the new files lints clean) and twins; three older refusals of legal text ended (`len(..)` behind any depth of parentheses: `gs.t.a` under `owns(gs)`; a callee's quantified clause over two ranges; an invariant that holds a quantifier and an application); two entries of its own tests moved from refused to read (question 1985, the owner's (a)). A lemma without parameters (`(amt_0: Perm)` alone, and its `ga_` binding) is read too. On the final file (`d2cc051db4`) its three suites pass (3,480, 223 and 126 tests), and the 40 emitted texts of this commit's tests and examples, the self-test's 496 files with a quantifier and the baseline's files that a change of the rules can reach (6,853 distinct texts of 7,205 files) lint clean; the other files of the baseline were left to the full check.
- **Carriers of the new limits** (`internal/pending/m4.5e3/s4/carriers-f3.md`: each fault planted in emitted text that the lint takes, and run on the pinned Silicon):

| Limit | Turns red (`tests/memory/negative/`) |
|---|---|
| the same wrong global in every place of a clause | `forall_global_contract_facts_wrong.c` (a `requires` and an `ensures`) |
| a framing row over a global block dropped: scalar elements; a leaf | `forall_global_contract_wrong.c` (`past`); `forall_global_contract_struct_past_wrong.c` |
| a call's, a return's or a function-pointer conversion's row that reads the dummy | `forall_global_contract_chain_wrong.c`; `forall_global_contract_wrong.c` (`write_two`); `forall_global_contract_conv_wrong.c` (each time the category turns `internal`: Silicon's own check stands behind the row, no wrong program verifies) |
| the bounds dropped from a disjunct over a global block in a formal's framing row | `forall_global_contract_formal_wrong.c` |
| the place tests of `gv[r].x` dropped | `forall_global_contract_struct_wrong.c` (`falling`) |

- **Tests:** 19 files `forall_global_contract*`, `pure_global_*` in `tests/memory/`, the page's example and its wrong twin, 35 self-test cases `fqg_*` that go to Silicon and 13 refusals; two tests that S18's session asked for (`forall_list_steps*`: a hand-written `fold` or `unfold` beside a quantifier). `fqm_lower_global_array_argument` lives on as a must-fail case (question 1984, the owner's (a)); F-2's two rows are gone.
- **Limits, each fails closed:** no fact relates a global's ghost to a pointer's on its block (a contract learns `p == g` only through a `pure` function's result, `p == g` itself being refused there): a false alarm in `f__wf`; `main` cannot say anything about a global's elements in its own contract (`permission`: it takes no `requires`; older for a plain read).

**Commit 6 (Part F2, session 4; items 1, 5, 6, 10 and 11 for a member array).**
- **What is accepted:** as the pointer argument of `cerastes_forall` and of a `pure` application an array of scalars that is a member of a structure, reached by member steps alone: in the `requires` and `ensures` of an ordinary function from a pointer parameter (to a `const` structure too) or from a named global structure; in a loop invariant and a `check` from a structure local or a by-value parameter that is not `const`, a pointer variable whose address is not taken, a global or `static` local structure. In a callee's quantified clause `a[r]` may stand beside the bound read (`a[i] <= a[n - 1]`), for a global and a member array, in a contract and in a loop invariant; in a `check` it stays refused (question 259). **Refused by name:** the rest of item 1's list; `cerastes_old(a[k])` over a member argument in a loop invariant.
- **The gates:** the encoder's `member_argument_admitted`, a walk over the written member chain, with `member_array_base_ok` over what was built; `check.cpp`'s `array_argument`, each root by its name; the lowering's one root function and `member_first_slot`. The folded address of `gs.a` passes `kept_constant` and `address_as_written`; its steps are the written chain's and its byte offset the sum of their offsets.
- **The lowering:** the block term `member(X, k)`, slots from 0; a loop's bound row over the declared count, a `check`'s over the block's length; the argument's own null and liveness rows in a `check`; `apply_frame`'s branch for a member argument is chosen by the argument's node, never by its lowered shape (a matrix row's decay has the same shape), and takes cell atoms alone. Facts: item 5's, word for word.
- **An older internal error ended with it:** a contract that holds `cerastes_reads(*t)` of a structure in both clauses beside an application over a range in both ended in exit status 3 (`wf_keep_facts` asked the structure for a cell field); a structure's atom gives no keep fact there now.
- **Proof:** on snapshot m3 (the sources of this commit) against the base `abeeeb3ef8`: 18,856 Viper files with their maps and 11,938 self-test files, 0 differ; of 7,114 refusal texts six, three files in their two modes: F-2's (Commit 5) and F-3's two. Commit 5's 12,010 self-test files are the same too. The first snapshot, before the repairs of the audits, gave the same numbers. The self-test's floors: 6,050 and 1,948.
- **Audit M** (Fable): passed; 60 prover runs of its own programs, 45 of them answered; of 267 lines marked as wrong the 263 in answered runs all have their error, the other four stand in programs without an answer in 280 s; 131 refusals read; of 400 existing tests the text unchanged. No wrong program or contract verified, nothing blocking. One should-fix, taken: an `ensures` that quantifies over `p->a` while no `ensures` atom holds the array (the atom not given back: an ordinary mistake) ended in the internal check beside the two right errors, for want of a ground term that instantiates the clause: item 6's ground line ends it in the usual case, where the clause is false of the default at the line's own element; it stays where the clause is false only elsewhere (`1 <= i && …`, `a[i] == i`), and where a cell that counts as holding the array suppresses the line (the same member of another structure, a parameter's range): a limit, older over a pointer parameter. Its notes: three shapes without an answer in 280 s on a loaded machine, each older (a twin without a member array does the same): a `check` with two applications joined by `&&`, three calls over two loaded pointers, two calls of functions whose contract applies a `pure` function; and two older false alarms. Report: `internal/pending/m4.5e3/s4/auditor-m-report.md`. The re-read of the repair (Opus): sound, nothing blocking; the line's first form (`perm(..) >= none`) did nothing where the method holds no such permission, so the block form took its place. A second re-read of that form and of the lint (Opus): nothing blocking, nothing to fix.
- **The lint:** item 11's "A member array as the root" and what it says of both block roots; `lint_viper.py` `12acfe9ad4`. The presence of a ghost's framing row closes a hole that the mutation run over Commit 5's tests found (a wrong bodiless contract over a global array of structures would have verified with that row lost). Three legal texts more are read (a loop's framing row behind a clause of its loop that reads memory; a callee's `a[2]` at a global array; a `?:` range in C++20). **Audit ML** (Opus): both commits' rules in two halves; four blocking items, each a gap of the net or of the list of limits and none a wrong verdict of the tool: a framing row behind an application was not judged (for the members of Commit 2 too); presence closed less than was claimed; two limits had no carrier. All closed; five should-fix, taken. Its re-read (Opus): nothing blocking. No verdict on older text looser than Commit 5's lint. Reports: `auditor-ml-report.md`, `auditor-mlr-report.md`, `auditor-mr-report.md` beside Audit M's. On the final files the suites pass (3,515, 223 and 126 tests), and the 60 emitted texts of this commit's tests and the self-test's 206 files `fqa_*`, `fqg_*`, `fqm_*` lint clean.
- **Tests:** 31 files: 29 `forall_member_*`, `pure_member_*` and the pair `pure_range_beside_struct*` (the older internal error), and two for a global array (`forall_global_contract_struct_post_wrong.c`, a gap that the mutation run over Commit 5's tests found; `_behind_application.c`, Audit ML), the page's example and its wrong twin: 34 files with the one that F-3 changes, in both modes, 0 failed; 43 self-test cases `fqa_*` and one pair `fqg_*` that go to Silicon, 19 refusals. F-3: `forall_reject_member_array_code.c` is gone, in `struct_array_reject_annotations.c` the row of L62; **the row of L75 stays** (the plan had it go): its callee reads the array without a `reads_range`, and the application is refused at the site.
- **Limits, each fails closed:** an `ensures` over a member array that the function does not give back, false of the default only past the ground line's element, or beside a cell that suppresses the line: exit 3 beside the right errors; an array whose structure the function holds by a range (`cerastes_owns_range(t, n)`): `permission` (pinned, `negative/forall_member_range_limit.c`); the array of a heap structure in a loop invariant: `permission` (pinned, `negative/forall_member_heap_loop.c`); an application over a structure held by an `owns_block`: `permission`; `*p->a` beside a quantifier over `p->a` is not tied to it.
- **Carriers of the new limits** (`internal/pending/m4.5e3/s4/carriers-f2.md`, each fault planted in emitted text that the final lint takes, and run on the pinned Silicon). Of Commit 5's table the row on a framing row dropped is a limit only where another row names the same ghost: the lint refuses both faults planted there now.

| Limit | Turns red (`tests/memory/negative/`) |
|---|---|
| the same wrong member array in every place of a clause: a contract; a `check`; a loop | `forall_member_facts_wrong.c`; `forall_member_two_arrays_wrong.c`; `forall_member_two_arrays_loop_wrong.c` |
| a tie of its ghost to another element's or another member's scalar ghost | `forall_member_facts_wrong.c` |
| a framing row dropped where another row names the same ghost: a second clause's; the current read's beside the `old` read's | `forall_member_two_clauses_wrong.c` |
| a `check`'s, a call's or a function-pointer conversion's row that reads the dummy | `forall_member_chain_wrong.c` |
| the row of a callee's quantified clause dropped (`f__wf`, a method), or reading the dummy in a `check` | `pure_member_quantified_wrong.c` |
| an application's permission row one slot wider | `pure_member_contract_wrong.c` (the block-length row fails in its place: no wrong program verifies) |
| the obligation lines of an application in a loop dropped | `forall_member_app_loop_wrong.c` |
| a narrowed test of a place named through a call's temporary, in a loop; a test narrowed by a further conjunct | `forall_member_loop_alias_wrong.c`; `forall_member_alias_wrong.c` |

**Commit 7 (Part A1, session 5; items 8, 1 and 11 (6)).**
- **What is accepted:** a trailing argument of `cerastes_forall` whose parameter is no pointer may read memory (`s->top`, `*n`, `a[0]`, `p->t.n`, a global or a member of one, the result's `r->n` in an `ensures`, an address-taken local, and arithmetic, conversions, comparisons and `?:` over them) in the `requires` and `ensures` of an ordinary function (with or without a body), in a loop invariant and in a `check`. **Refused by name** at the argument's line: item 8's list and item 1's, a count through a loaded pointer among them (question 1987).
- **The gates:** the encoder's `forall_argument_ok` (in this order: `cerastes_old`; no memory: as before; a pointer; the position; a positive list of node kinds; a read-only object; a loaded pointer) and, after the body is read, `indexes_or_olds_argument`; `check.cpp`'s `memory_argument_problem` and `memory_argument_uses`, written apart, each a default deny (`vir::reads_cell` is shared, a declaration in `vir.h`). An argument that reads no memory takes the path it took. The conjunct on `CERASTES_KEEPS` in `check.cpp` is a backstop that no program reaches: a quantifier is refused there before.
- **The lowering:** the contract modes and the loop needed no change: an argument was lowered once, at the site, before the binder, in the site's mode already. New are the `check`'s local (`t__N := R` after the argument's own rows, before every row of the quantifier), the leaf-table note for a member read in an argument (item 11 (3)), and internal errors behind both gates for every refused form.
- **Tables of session 5** (`internal/pending/m4.5e3/s5/`): **T-S,** 54 hand-built fixtures and 23 vacuity files, each as its header says, under 30 s; planted and shown to let a wrong program or contract verify: the count read in the entry state in an `ensures`, its framing row left out (`f__wf`, a loop), one ghost for two states or two counts, the `check`'s local not assigned again after a write, its flag row left out. **T-F:** F-4 and the text-only list, nothing else. F-4's programs live on in `negative/forall_argument_reads_first_element_wrong.c` (`permission`) and `_global_wrong.c` (`check`), as pre-registered; the self-test's positive needs `a[0] <= n` beside `1 <= n`, since `a[0]` is the count.
- **Proof:** against S15's joined tree `c4a243abbb` (its own regeneration as the base): 19,342 Viper files, each with its map, and 12,252 self-test files, 0 differ; of 7,270 raw refusal outputs six, three files in their two modes (`const_stat_struct_reject_quantifier.c`, `forall_reject_base_loaded.c`, `forall_reject_old_argument.c`: the text-only list). `reject_pure_forall_argument_reads_memory.c`, which that list also names, kept its text. The self-test's floors: 6,165 and 2,005. S15's `const` members meet the count: a `const` member of an automatic, a parameter's, a heap and a non-`const` static structure is a count, a `static const` one is refused (each run, with its must-fail twin; no test keeps them yet: S15's Audit K has fifteen ready, `internal/pending/s15/s5/later/count/`).
- **Audit C** (Fable): passed; 79 probe files, 188 functions marked wrong: 180 reported at their own lines, six in declarations without a body that nothing calls (older: such a contract is not always emitted; `m8.md`), one a caller whose callee's contract has the error, one a right program; 55 refused forms, each a diagnostic, no exit 3. Two should-fix, taken: item 8's sentence on an index that reads memory, with a pair of tests (`forall_argument_reads_index.c`), and two rejection cases that only the checker stops.
- **The lint:** item 11 (6)'s first part and "A count read from memory" in the list of what is not seen; `lint_viper.py` blob `16854e8e57`; 14 mutation classes `fq-arg-*`. **Audit CL** (Opus): three blocking holes of the net, none a wrong verdict of the tool: the `check`'s local could be stale across an assignment to a variable that it reads (`q = p; q = r; CERASTES_CHECK(cerastes_forall(f, a, q->top))`), an earlier `check`'s flag row counted for a later one, the loop's own place row was taken for a first clause's flag line; each closed, each planted fault a twin of the lint's tests and a program in `negative/forall_argument_reads_moved_wrong.c`, which turns red under all three. Its re-read, **CLR** (Opus): passed; about 520 new single faults in real text; one more limit, listed with its carrier, and one legal text that the repair refuses (`m4.8.md`). Three older false refusals ended with it (a global scalar's cell in a member array's framing row, a binder-free read of a global structure's member array, a count that is a member of a local structure in a loop); one stays (`m4.8.md`). On the final files: the corpora (25,576 files) 0 refused, the suites pass (3,590, 234 and 126 tests).
- **Tests:** 26 files in `tests/`: 23 `forall_argument_reads_*` (6 positives, 14 must-fail, 3 pins of refusals; the plan's cap was 14: Audits C, CL and CLR and question 1987 asked for six more, the carriers for the rest) and three must-fail that close what session 4's mutation run had left open (`forall_member_wf_overflow_wrong.c`, `forall_member_wf_unframed_wrong.c`, `pure_member_wf_precondition_wrong.c`); four page examples; 54 self-test cases `fqc_*` (37 that go to Silicon, 17 refusals) and the pair that F-4 made of `fq_rej_argument_reads_memory`. In both modes on the joined tree, 0 failed.
- **Older faults met, none this commit's** (`m4.8.md`, `m8.md`): exit 3 beside the right `permission` where a clause reads an unheld `*n` behind a range atom, with a quantifier or without.
- **Carriers of item 11's limits for a count** (each fault planted in emitted text and run on the pinned Silicon):

| Limit | Turns red (`tests/memory/negative/`) |
|---|---|
| `f__wf`: the count's framing row dropped | `forall_argument_reads_unframed_wrong.c` |
| `f__wf`: the count's ghost is another state's; another structure's | `forall_argument_reads_facts_wrong.c` (`pop_state`; `two_structs`) |
| a contract's, a return's or a call's row reads the count in the other state | `forall_argument_reads_post_wrong.c` (the assert and the `ensures` planted alike); a call's: `forall_argument_reads_pre_wrong.c` (Silicon's own check of the callee's `requires` fails in its place: no wrong program verifies) |
| the same wrong count, another structure's, in every place of a clause; a `check`'s one local for two arguments | `forall_argument_reads_post_wrong.c` (`other_count`); `forall_argument_reads_two_counts_wrong.c` |
| a `check`'s local one less than the count | `forall_argument_reads_check_wrong.c` (`second`) |
| a count's `overflow` row dropped | `forall_argument_reads_overflow_wrong.c` |
| a loop: the flag line of a count's second read dropped where the first stands under a condition of its own | `forall_argument_reads_guarded_wrong.c` |
| a loop: the flag line dropped of a count that the function ignores; a chain's arm that tests another location | `forall_argument_reads_moved_wrong.c` (`first_clause`); `forall_argument_reads_loop_wrong.c` (`by_pointer`) |
