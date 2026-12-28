# T-K: the predicate of record 0081 item 2 (il-analyst, 2026-12-26)

Read in W at 57ece29be0. Nothing built or run for this file beyond one emit (`il-analyst/probes/guard.c`).

## 1. Lowering side: `keeps_share(c)` (contract) and `fn_keeps(f)` (function)

`keeps_share(const Function& c)`, over `atoms_of(c)` (lower.cpp 9113; `FnAtoms` 8650: `sites` = the `requires` atoms
first, `nreq` of them, then the `ensures` atoms; `AtomSite` vir.h 1656: `atom`, `guards`):

    if c.pure -> false                         (a Viper function application takes nothing)
    fa = atoms_of(c)
    for j in [0, fa.nreq):
        k = fa.sites[j].atom->atom
        if k not in {Reads, ReadsRange, Owns, OwnsRange}: continue
        returned = exists z in [fa.nreq, sites.size()):
                   fa.sites[z].atom->amount == j && fa.sites[z].guards.empty()
                   && fa.sites[j].guards.empty()
        if returned: continue
        if k in {Reads, ReadsRange}: return true
        // Owns / OwnsRange: keeps a share only when something is given back under a read atom
        if exists z in ensures: sites[z].atom->atom in {Reads, ReadsRange}
                                && sites[z].atom->amount >= fa.nreq (partnerless: an output): return true
    return false

- "Partner" is `atom->amount == j`, as `gives_back_reads` reads it (lower.cpp 15065-15089: `back.atom->amount == j &&
  back.guards.empty()`, and `!held.guards.empty()` refuses). The kind and place equality of a partner is enforced by
  check_program (check.cpp 7035, `atom_partners` vir.cpp 2717: kind, place, range count and offset, string flag).
- The `reads` atom's array parts belong to that one atom (no separate site): covered by `Reads`.
- A guarded `requires` counts as keeping even where its partner is guarded the same way (the plan's "no unguarded
  partner"; wider). keepers.py must do the same (2 below).

`fn_keeps(const Function& f)`:

    if f.body == nullptr || f.fn_dispatch != nullptr -> false     (dispatcher: record 0076 item 5, lower.cpp 25045)
    std::vector<const Function*> callees; vir::calls_in_stmt(f.body, callees, false, true);   (vir.h 1920; vir.cpp 5643)
    return any_of(callees, keeps_share)

`calls_in_stmt` walks expr, addr, invariants, measure, keeps conditions, then/else/body/step/stmts, dead code
included, and takes `Expr::Kind::Call` only (`Apply`, the pure application, is another kind). It is the walk the
recursion check uses, so every user method call is in it. No new walker is needed.
Evaluate once per method body, next to `kept_setup(f)` (lower.cpp about 36710) into `Fn` (a `bool uneven`).

## 2. The doubtful forms

| Form | Side |
|---|---|
| guarded `requires` atom, partner absent | keeps |
| guarded pair (`n == 0 \|\| reads_range(p, n)` both sides) | keeps (wider) |
| unguarded `requires`, partner only under a guard | keeps |
| atom of another kind at the same place (`requires owns(*x)`, `ensures reads(*x)`) | keeps (the read is partnerless: an output) |
| `owns` given back only as `reads` | keeps (same) |
| `owns` consumed with no read atom in the `ensures` (free-like, moved into a predicate) | does not keep (the plan's item 2; a later read of that element fails for its real reason) |
| `reads`/`reads_range` with no `ensures` at all | keeps |
| `owns` with no `ensures` at all | does not keep |
| a `reads` struct atom given back only member by member (`ensures reads(p->x)`) | keeps (not a partner: another path) |
| a `reads` site whose array part is kept | the atom as a whole has no partner: keeps |
| `live`, `owns_block` atoms | never (not cells; `contract_atoms` excludes `owns_block`, vir.cpp 2834) |
| predicate instance in a `requires` (`P(p)`, record 0069) | not counted: not in `contract_atoms`; its shares were taken at the `fold`. A function that folds a read predicate itself stays on the first slot (fail closed; listed) |
| declared-only (bodiless) callee | same rule, over its contract |
| call through a function pointer | the callee is the dispatcher `Function`, whose contract is the type's; same rule |
| call in a loop condition, step or body, `if` arm, `&&`/`?:` arm | counts (all in `f.body`) |
| call of a `pure` function | none exists in code (record 0062: code never); excluded anyway |
| lemma call in ghost code | counts if its contract keeps (a lemma is a method) |
| `noreturn` callee | keeps if it has an unpartnered read atom (wider) |
| the caller is a dispatcher | never (item 2) |
| the caller is `main`, a C++ member, a lemma | as any function |

## 3. Viper-side equivalence for keepers.py (over-approximation is fine; V-A must be a subset of the list)

A method's contract: the `requires` / `ensures` lines between the header `method NAME(...)` and `{`. Consider `f_*`
and `fnptr_call_*` methods only (not prelude, not `pf_*`, not `*__wf`). A call of a method through a function pointer
is a call of `fnptr_call_<k>`, whose clauses are the type's.

1. From each clause take every `acc(R.F, A)` or `acc(R.F)` with `F` starting `v_` or `d_` (not `lv`, `tok`, not a
   predicate `acc(P_..)`). `R` is the balanced-paren receiver text; `A` the amount text or none.
2. A clause is **guarded** iff it starts with `(` and the matching `)` is followed by ` ==> ` (an unguarded quantified
   clause starts `forall `; an unguarded cell clause is a `&&` chain). Seen in the emit of `il-analyst/probes/guard.c`
   line 37: `requires (!(..)) ==> (forall k: Int :: { .. } .. ==> acc(..).v_int, amt_0))`, ensures line 46 identical.
3. `E` = the (R, F, A) triples of the unguarded `ensures` clauses.
4. M keeps iff some `requires` triple with `A = amt_<j>` (read) is guarded or not in `E`; or some `requires` triple
   with no amount (owns) is guarded or not in `E` **and** some `ensures` clause holds a `v_`/`d_` acc with an amount
   `out_<n>`.
5. Listed = every method (any `f_*`, not `fnptr_call_*`) whose body calls a keeping method (`name(` or `:= name(`).

Lines from the emit: `keep_one` requires line 72 has `acc(p_x__0.v_int, amt_0)`, its ensures line 74 has only
`lv`: keeps. `take_own` requires line 92 `acc(p_x__0.v_int)`, ensures line 94 `acc(p_x__0.v_int, out_0)`: keeps.
`peek` (guarded pair, lines 37/46): keeps under rule 2.

## 4. Open for edg-backend

The count of marked programs is unknown until keepers.py runs; over 200 is a `counsel` question (plan T-K). The two
widenings that add to it (guarded pairs; owns-to-reads) can be narrowed if the count forces it: not otherwise.
