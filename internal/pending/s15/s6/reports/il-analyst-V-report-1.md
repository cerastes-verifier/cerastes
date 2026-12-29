# il-analyst-V, report 1 (S15 session 6, Step 0)

**Outcome.** `S/interface-notes.md` stands (65 lines). No file under `src/` was edited. No Silicon run was made (verifier share 0).
**Please forward one line to edg-backend and il-analyst-L** (SendMessage found neither name): "read S/interface-notes.md: §1 TRAP, §2 amount rule, §4 the 1552 predicate, §5 the const-leaves word".

## Wrong or left out in P §1 and §3, in my files (`check.cpp`, `vir.cpp`)
1. `Function::mark_frozen` (`vir.cpp` 689-705) needs no code change; it already takes an array. No VIR field is needed either.
2. `frozen_type_problem` 6215 also skips an AGGREGATE leaf under `members_only` (`!leaf.is_const`): the leaf flag of a member array of structures says nothing of the element's `const`
   members. Same shape in il-analyst-L's `lower.cpp` 6653 and 6635: there a missed edit leaves the element's `const` leaves at `write` with no error (notes §1, TRAP).
3. `const_atom_rule`, counted `OwnsBlock` branch: the VIR has no C/C++ flag (grep of `vir.h` for a language field: none), so the checker cannot keep "C++ stays". The C++ net is the encoder's alone.
4. 1552 in the checker has the cold read's B3 too: `const_contract_rule` returns at `held.empty()` (about 5917) and `const_restated_rule` looks only at `Owns` over a STRUCTURE.
   The new test must stand ahead of both, and must include `Owns` over an array pointee (a member-array atom), which neither copy tests today (`whole_const_atom` 16325 wants a struct).
5. Not in §1's list: `array_argument` 8734 / `through_const_member` 8715 (a quantifier or `pure` argument). It accepts a member array and a named mutable global array of structures
   without looking at the element's `const` members. Once the arrays exist, 1558 needs a net here (notes O2).
6. The checker's `const_member_rules` accepts a `const` member that is an array of structures; the encoder refuses it (`const_member_form` 26661/65479). The only checker net for it is
   `has_const_element_array(.., under_const)`, which three of the branches being narrowed use. The new helper keeps the `under_const` refusal.
7. Part W needs no checker change for `owns(*c)` [I, from `const_atom_rule` 6092 and the loop rules near 11650; not probed].

## Open (notes, "Open")
- O1: a `const` member array of structures stays refused (default: keep).
- O2: quantifier/`pure` over such an array: default refuse in encoder AND checker until T-F.
- O3 (il-analyst-L with lint-owner, before Commit 10): the `cerastes:const-leaves` word is on no `alloc_arr_<E>`/`fz_sarr_<E>` head, the lint refuses it on a head that neither is
  `alloc_<type>` nor witnesses the type, and a head that names only the outer structure cannot carry the element type's word.

## Evidence (probes in `S/il-analyst-V/`; binary `W/build/cerastes` of Dec 28 15:15, because `S/frozen/base` was not ready)
`build/cerastes verify --keep-vpr=<f> --cerastes_verify_selftest=silicon_timeout <probe>`:
- `p1.c` first form (`struct item it[2];` member): refused at line 2, "an array of structures with a `const` member that is not itself `const`".
- `p1.c` as kept (`const struct item a[2]`): `vpr/p1.vpr` line 29 `alloc_arr_struct_0_item` and line 42 `fz_sarr_struct_0_item` carry no comment; line 129 (`g(const struct item *)`)
  carries `// cerastes:const-leaves struct_0_item=0:int cerastes:struct-types p_p__0=struct_0_item`.
- `p2.c` (`const struct pt q[2];` member): refused, "a `const` member of a form this version does not build ... an array of structures".
Counsel calls: none.
