# T-A, checker half (il-analyst-V), base 104d615009. By reading only: nothing built, nothing run.
C = src/vir/check.cpp, V = src/vir/vir.{h,cpp}.

## 0. What moved since the survey (c29229d6fd)
`git diff c29229d6fd 104d615009 -- src/vir`: check.cpp hunks start at old line 12955 (S15's ro_* family: ro_k1, ro_walk,
ro_use_ok); vir.h changes only `struct Global` (~1110); vir.cpp unchanged. So every survey line in C below 12955 is exact today;
`apply` moved by +307. No quantifier function changed.

## 1. §1 functions at today's lines
| function | lines | survey holds? | Part K | later |
|---|---|---|---|---|
| marked_reads | C 7513-7563, quantifier branch 7529-7540 (peels ONE ElemAddr; needs the arg to be a bare Formal 7535) | yes | none (1963) | F1a member step by root; F2 |
| array_of_named | C 8095-8110 (AddrOf local array, GlobalAddr array) | yes | none | F2 (MemberAddr), F3 (contracts) |
| forall_loop_base | C 8113-8124 | yes | none | F2, F3 |
| forall_arg_root | C 8126-8131 (ElemAddr of form != Sub -> base) | yes | none | F2/F3 must keep `root == arg` for global/member |
| read_not_indexed_by_bound | C 8135-8138 (tests addr->kind == ElemAddr) | yes | fed the stripped address | - |
| forall_shape | C 8167-8272; offset rules 8179-8186, 8210-8216; key insert 8235-8246 | yes | member peel | F1b, F2/F3 (8209, 8218) |
| forall_classes_in | C 8274-8299; match 8280-8281 | yes | member peel | 8-set backstop needs paths (F1a) |
| forall_first_class | C 8301-8326; match 8307-8308 | yes | member peel | - |
| forall_widened_read | C 8330-8343 | yes | member peel | - |
| forall_multi_class | C 8346-8426 | yes | no edit (reaches the key only through the two above) | - |
| forall_node | C 8427-8526; args 8477-8512; body 8513-8515; shape/multi 8516-8525 | yes | none | F2/F3 8492; A1 8509-8512 |
| body whitelist | C 9750-9781 (`MemberAddr` absent) | yes | none | F1a |
| Deref rule | C 10147-10156; root test 10276-10283 | yes | none | F1a, F1b |
| MemberAddr contract root | C 10628-10642 | yes | none | F1a |
| struct element rules | contract_struct_element C 11279-11292, use 10195-10201; refusals 10975-10990; loop_struct_elem_ok_ 10214-10221, holds_struct_range_on 12536 | yes | none | F1a, F1b |
| old_in_invariant | C 12490-12535 (exactly Deref(ElemAddr(ForallArg, Bound))) | yes | none | A2 |
| apply | C 14137-14377 (survey 13830-14070): named 14217-14227, quantified 14230-14251, array_addr_ok_ 14262, decay 14295, ok test 14339-14347, text 14348-14353, callee-offset 14365-14375 | yes, moved | none | F2, F3 |
| collect_quantified_formals | V.cpp 4590-4632 (every Formal node anywhere in a Forall's args) | yes | none | F2 (see 5b) |
| quantified_callee_offset | V.cpp 4640- (only ElemAddr arguments) | yes | none | F2 item 10 |
| const-array backstop | C 13346-13373 `ro_use_ok`: cx.quant/apply_arg refused (set at 13482-13484); ro_k1 13099 | moved (survey 13093/13176) | none | F3 leaves it |

## 2. Walkers of the class key
Computes: forall_shape, forall_classes_in, forall_first_class. Matches: forall_widened_read. Compares: forall_multi_class.
Helper that looks at the same address: read_not_indexed_by_bound (in survey §4 "Mirrors"). NOT named by the surveys/§1: none found in
check.cpp or vir.cpp (searched every `ForallArg`, `Kind::Forall`, caller of the functions above).
Reachable by a member read today, every gate shut: from a VIR built directly (self-test / backstop) YES: forall_node runs forall_shape
and, with >1 class, forall_multi_class after expr() without an early return (C 8513-8525). From the encoder: no (E refuses first;
survey §2, not re-checked here); and check_program itself refuses any accepted program with a member read (C 9777 MemberAddr not in the
body list; C 10149-10156 Deref rule, which `break`s before visiting the address).

## 3. Item 3, slot class
Today's key (arg_index, c) IS the slot class: the argument's constant offset is a property of the argument, so arg_index fixes it. The key
does NOT get the path in C; only the MATCH strips the member chain. Then two leaves of one element give classes.size() == 1 and
forall_multi_class is not called (C 8522). Refusals that stand only when there are >= 2 slot classes (all in forall_multi_class):
memory-reading left operand of && / || (8366-8372, ANY class, so `(!p[i].used || p[i].v >= 0) && q[i] > 0` stays refused), ?: condition
that reads memory (8389-8394), arithmetic over two classes (8373-8386), unary/conversion over two (8395-8401), in a loop/check
arithmetic or conversion over a class other than the first (8380-8383, 8402-8406). Question 255's left-of-`||` rule (C 8031) is a
position rule, not a class rule: unchanged.
No program the encoder can build today changes its answer: the peel is the identity unless the dereferenced address is a MemberAddr, and
a body holding MemberAddr is refused (9777 / 10154) before and after.

## 4. Item 8 backstop (A1)
forall_node sees both: `e.args` and `e.a` (C 8427-8526). Put it after 8515 (body walked): for k with !args[k]->type.is_ptr() and the arg
reading memory, walk e.a for ForallArg{bound_id, arg_index == k} (a) anywhere under an ElemAddr's `b`, or (b) under Old. (A bound-indexed
read admits only i, i+-const, so only unindexed reads and `old` can use the parameter.) Also needed at 8509-8512: split the refusal -
`old` stays (keep the substring "holds `old`"), memory stays for pointer params and when fn_->pure, Apply stays (reads_heap counts it, so
it needs its own test), and reads_cell (address-taken local) is a memory read to decide with it. forall_node does not test fn_->pure today.

## 5. Item 6, the collapsed argument (C side)
The survey §6's six, today: array_of_named 8095; forall_node 8492 (array_addr_ok_, `loop_site &&`); type rule 9793-9796 (served by 8492's
insert); ForallArg type 10769-10774 (via array_decay_of, served by array_of_named); apply 14262; apply decay 14295 (in_check only).
Also touched by the form, beyond the six: forall_loop_base 8113 (needs a member-root test of its own), bad_base in contracts 8209
(root->kind != Formal), apply's ok test 14339-14347 (`in_pure` branch = contracts requires root Formal), `*a` refusal in contracts 8218
(item 6, new). Survey §2 (f)/(h) already name 8222-8228 and 14037-14045(old). => MORE than six by the letter: T-A row 3 -> counsel.
My recommendation: keep the collapsed form; the extra sites are root acceptance that a bound local needs too (a contract cannot bind a
local), so the bound-local form is not smaller.
5a. Positive identification needed when widening array_of_named: a bare MemberAddr-of-array test would also accept p->q->a (refused today
by 8509 reads_heap), r->a, v[1].a: the root test must name what is admitted.
5b. quantified_callee_offset looks only at ElemAddr arguments, so a collapsed p->a passes it and a callee's quantified clause is
instantiated over the member (item 10, lowering's apply_site_forall: il-analyst-L's to say built or pinned).
5c. F3: `&g[1]` has root GlobalAddr g by forall_arg_root: admitting a global root must require root == argument (self-test 43:5307 and
43:5974 pin it).

## 6. The marked rule today
p + 1: arg is an ElemAddr, C 7535 needs arg->kind == Formal -> nothing recorded (and the `else if` is skipped because fq != nullptr);
args themselves hold no Deref. p[i].x: C 7531 peels only an ElemAddr, base = MemberAddr -> nothing recorded. *p / p[i] over a bare p:
recorded. So today the checker does not see a marked parameter behind `p + 1` (encoder guard needs a bare Formal too, survey §3;
lowering's no-framing by a marked site not confirmed by a run).

## 7. T-F, self-test half (VIR self-test rejection cases; line = today's)
Cases whose outcome or expected string a part changes:
| file:line | name | text | part | in plan §2? |
|---|---|---|---|---|
| cases43:6000 | e2c4b_rej_forall_struct_pointee | "members and globals under a binder" | F1a | yes (Commit 2 flip) |
| cases31:1218 | fq_rej_argument_reads_memory | "reads memory" | A1 | yes (F-4, permission) |
| cases32:887 | fql_rej_base_address_taken_pointer | "reads memory" | A1 | yes, text only |
| cases43:5974 | e2c4b_rej_apply_global_in_contract | "is not a parameter of the function" | F3 | yes, text only |
| cases37:916 | e1e2e_rej_rowparam_of_a_pure_function | "is a pointer to a row (decision 0064 item 14: Part F)" | D (416) | yes, "text only" - NB the expected STRING holds "Part F": re-pointing C 14943 to M8 needs the string edited |
(cases36:2052 is a lowering case: only its doc string says Part F.)
NO case found outside §2 whose outcome must change. These stay ONLY IF the re-wording keeps the substring (implementers' rule):
| cases43:5307 | e2c4_rej_global_root | "pointer argument is not a pointer parameter" | F3 (C 8227) - not in §2 |
| cases31:1288 | fq_rej_old_argument | "holds `old`" | A1 (C 8509) |
| cases31:1209,1181 | fq_rej_base_not_parameter / fq_rej_formal_in_body | "not a pointer parameter" / "does not admit" | F3 / F1a |
| cases33:1897 | ctd_apply_invariant_address_taken_pointer | "not a pointer variable that is not address-taken" | F2 (C 14351) |
| cases85:496,551 | pl_rej alone_getter, apply_without_the_instance | "is a pointer the callee's `reads` names" | F2/F3 |
| cases45:520,560 | ru e2d3_old_*_backstop | "`old` in a loop invariant other than the entry value of one element" | A2 (lowering text) |
Unaffected (scalar, non-member): fql_rej_* (cases32), fq_rej_multi_*, the cannot-be-applied-to-an-element-address cases, e2d3_old_*
(45:470-501), e1e2b/e1e2c1 loop-element cases (35:988, 35:1005, 36:1650: no quantifier; F1b's edit of 10975-10990 must stay under the
binder). Method: scripted extraction of 1354 rejection calls (il-analyst-v/rejcases.py, match.py) plus reading; rq/rej_app wrappers read by
hand; cases built by other local lambdas in non-quantifier files were not read one by one.

## 8. 43:6000 after Part K (by reading)
Today 3 messages: 10154; 8183 (`p + 1` "used as a value": forall_shape walks into MemberAddr -> ElemAddr -> ForallArg); 8520 "no element
read". After Part K only 10154. Plan §2 names only the second going; the offset message goes too. Text only (self-test matches any).
For Commit 2: re-pointing to stay refused: a second index `p[i].a[j]` (needs an array member; refused by the Deref rule) - or make it a
positive lc; decide with il-analyst-L in session 2. Recommendation: re-point to `p[i].a[j]` and keep positives in cases109.
