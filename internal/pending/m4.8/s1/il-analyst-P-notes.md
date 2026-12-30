# il-analyst-P: reading notes (base 6a648313a2; file:line of src/ there)

## (a) How a clause reaches ptr_order_statement
Dispatch lower.cpp:22388-22397 (`binary`): annotation() (cmode_ != None || annot_, :8818) -> ptr_order_statement, else ptr_order.
Every lowering of a clause lowers the SAME Expr nodes (Clause::expr, not a copy), with a mode set:
| site | mode | lines |
|---|---|---|
| callee's own method: requires / ensures | Method (set_ctx) | 40890, 40935, 41017, 42910 (ensures of pure), 43221-43265 |
| caller: callee's requires at a call | Call | 24798-24845, 25100-25251, 29020 |
| return | Ret | 29391, 31011-31032, 31237-31244 |
| __wf | Wf | 13654, 14888, 42905-42985 (`go`), 43683-43755 |
| loop entry / back edge / invariant unit | Inv (cmode_) | 36497-36668, 38474-38553, 34015-34049 |
| `do {} while (0)` invariant | cmode_ None, annot_ + once_invariant_ | 39930-39942 |
| `check`, `assert`(annot_ false), ghost stmt, lemma call, lemma body, keeps ghost rows | cmode_ None, annot_ | 28158-28167, 28306-28338, 41204-41215, 27386-27399 |
| atom guards (`x.cond`, a subnode of the clause) | the site's mode | 14893, 34049, 38505 |
Function-type contracts: k->call (dispatcher) and k->ext are Functions with requires_/ensures_ (encode.cpp:42505-42531); walking all functions covers them.

## Which clause kinds can hold an ordering at all (probes S/t-p/acc, base, build/cerastes)
- contract of a function, lemma, function-pointer type: accepted (lemma.c, fnty.c verified)
- loop invariant, check, ghost: accepted
- `pure` body, quantifier function, `pure` requires/ensures: REFUSED (M8; "an ordering comparison of pointers in a `pure` function's body or in the function of a quantifier", ".. own `requires` or `ensures`") -- encode.cpp:3834-3870, 34038-34047
- `decreases` (loop, function): REFUSED (meas.c)
- predicate value clause: integers/sequences only (check.cpp:4484-4525; a predicate over a `int *` member is refused at the predicate, pred.c)
- under `old`, in an atom's count, element index, trailing quantifier argument: REFUSED (annotation_arithmetic_refusal, cx_.old_depth/no_read)
So "a `pure` function's body" in plan/record 1c is vacuous (refused), and "predicates" (T-P FILLS) is: no predicate can hold an ordering.

## Copies of clause expressions (record 1d)
lower.cpp fq_arena_ copies: fq_resolve :18218 (nodes mentioning ForallArg: a quantifier's body = a `pure` body, no ordering), fq_loop_read :19098 (a Deref), strip_instances :41631 (only the `&&` spine; leaves shared), subst_formals :42197 and apply_site_forall :42236 (a Forall's args: orderings refused there, no_read). clone_place (encode.cpp:11361) builds only places. So no ordering node is ever copied.
Backstop anyway: unclassified node in a contract or invariant (cmode_ != None or once_invariant_) = internal error.

## (b) Readers that trust an ordering's meaning
1. check.cpp:14349-14440 string_ordered/result_string_atom and :14503-14580 (chain = the `&&` spine of an `ensures` clause and the right side of `r == NULL ||`), peeling ReportAt, ToBool(BoolToInt(bool)) only (plain_part :14278, conjuncts_of :14298).
2. encode.cpp:36079-36370 bare_clause/clause_chain/read_chain (same chain), lower_bound_param/upper_bound_param :36125-36160.
3. lower.cpp:21844 cerastes_strlen(r): total term; only meaningful through the atom of 1.
   All positions of 1-3 are `&&`/`||`-right only, hence S under 1c. A `!!(s <= r)` is not read by either (no `!` peeled).
4. check.cpp:355-460, 1085-1240 (trusted bodiless contracts, 0037 item 12): a polarity walk over `==`, `!=` and orderings (Pos/Neg/Val; `!!x` is Pos there, C in 1c). It only ACCEPTS or REFUSES a trusted contract; designate() (:1212) only checks that two designations are alternatives; no fact comes from it. Positions it calls Weak (negated) become C: C(a<b) implies the machine order (rank read as the address), so `!(a<b)` in a trusted `ensures` states something implied by the text's truth; before it stated less. `!!(p <= r)` there now states C (weaker than S): fail-closed.
5. *trusted_ptr_cmp_* tests: refusals of `==`/`!=` positions and of rule 4; no change.
No trust rests on the weaker statement. (Owed to show by program: T-P rows S1-S4.)

## (c) member order
member(s,k): k = position in StructType::members, filled in field order (encode.cpp:65684 prog_.add_member over the field list); unions, bit-fields, anonymous members, non-public members, bases, [[no_unique_address]], flexible arrays, zero-length arrays, empty structs are refused, so declaration order = address order.
Root block beside member block with one pointer type: impossible (a T inside a T); void* refused; and parent_of(root) unconstrained is fail-closed.
Zero size (probes S/t-p/zero): empty struct (C and C++, also C++ empty class with a method), `int a[0]`, `int m[3][0]`, flexible array member, struct of only such: ALL refused (cerastes-unsupported_declaration, decisions 0043 item 2, 0059 item 2, 0063 item 1; `struct Z{int a[];}` in C is the front end's #3251). No guard needed.
Matrix rows: row j is member(loc(B,j),0): parents differ, so rows fall to rank (lower.cpp :3550, :3603).
