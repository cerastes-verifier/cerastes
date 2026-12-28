# il-analyst-v-b report 1: Part M in the VIR and its checker

**Outcome: built.** `src/vir/{vir.h,vir.cpp,check.cpp}` edited and formatted (pinned clang-format, no diff) [R]. Private self-test (c7 sources + my three files,
`il-analyst-v-b/st/`, rebuilt with the final check.cpp): 5971 lowering cases, 1915 rejections, 0 problems. Smoke harness `il-analyst-v-b/h.cpp`: 31 cases, 0 failures [R].
The vpr of base programs: not compared by me (edg-backend's comparison; no lowering of mine changed).

**Rules (all internal errors; positive unless said):**
- `StructMember::is_const`: derived `is_const` on every leaf view (StructLeaf, LeafPath, ValueCell); `has_const_leaf(Type)`; `Var/Param::frozen_members`; `mark_frozen(v, members_only)` (whole wins).
- member kinds of a `const` member: bool/int/pointer, array of those or rows (or element structures), structure by value; not owning/ref_to_uninit, nor holding one; a `ref_to_uninit` member to a const-leaf type refused.
- default deny: every local/param copy with a const leaf in a body is frozen; a compound literal or ghost of such a type is an error. EXEMPT: `fnptr_call_<k>` copies (a synthesized body that only reads them; without this a fn type taking such a struct by value would be an internal error).
- frozen_members only with frozen, a structure with a const leaf, without an array of structures with one; Param agrees; frozen_type_problem judges const leaves only.
- objects (local, copy, global, static local) with a const leaf and an owning/marked member; a non-const global holding an array of const-leaf structures.
- atoms (contract and loop): range over const-leaf elements; counted block of them; any atom over a type holding an array of const-leaf structures; markers over a const-leaf type (not on `vlibc_routine`/`deallocates` views).
- contract nothing checks (trusted_reason set): `owns` in requires over a const-leaf structure, `ensures` reads a const-member value (outside `old` and `L == old(L)`), through a structure that type is or holds by value, by any pointer, `pure` application or quantifier.

**Readers of `frozen` with a members-only local:** mark_frozen sets both bits; plain_local: not plain (a cell anyway); frozen_rules param agreement: both bits; frozen set: cell, not ghost/literal, shape judged on const leaves; write-by-name, one freezing statement, "between" rule, `case` behind: as whole (self-made cases); goto_problems: goto over the declaration refused (case). Nothing else reads it in check.cpp/vir.cpp [R: grep].

**Decisions/notes for you:**
1. NOT CHECKABLE: "frozen_members never for a `const` object" (Var has no const flag). The encoder must freeze a `const` object whole; a must-fail `const struct item c={1,2}; *(int*)&c.count=3;` guards it. 
2. edg-backend-b must match v-cases.md "Rules the encoder must match" (1-6), above all the contract rule (2) and the atom refusals (4), else internal errors.
3. Cases for selftest_cases114.inc: table in `$S/v-cases.md` (il-analyst-l-b).
No counsel calls. No verifier runs.
