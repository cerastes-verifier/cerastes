# Advisor report 2, S14 session 1: the follow-up on record 0077 (the draft after A to I)

**Confirmed, with five exact corrections (1 to 5 below): one closes a K2 corner that item 14's argument does not cover, the others make the argument and two sentences exact. My ruling of report 1 does not change. The four departures are right.**

## The departures
1. **Right, and better than my sentence.** `(w_p != null) && ...` closes the null `w_p` case without leaning on the dereference row; no correct program meets it (a path with `v != w_p` has dereferenced `w_p`). The passed links only: right. K2's form is right: where the link's cell is not held, the script's `fold acc(P(w_p))` fails for permission (`leak`, item 12). One word to add: correction 4.
2. Accepted: fails closed. No soundness content: a wand `W(null, b)` with `b == null` is always the empty entry wand.
3. Accepted.
4. Accepted, and inside the approved text (the plan's item 10 already cites 0073 item 18). Read through: leaving by the test with two nodes open is closed by `G`'s fold on demand; after an advance the fold on demand over `v` closes the node the chain opened, and rule 5.3's block finds it closed. Correction 5.

## (i) Item 14: right for K1; not complete
- **"For the invariant" holds at the back edge only.** At a `break` or `return` nothing checks the invariant after the step; what needs the cursor's unit outside the wand there is the give-back. The premise that carries both is that a non-null node's unit exists once.
- **K2's `else` wand is not argued.** It is sound for the same reason: its script's `apply` consumes `PW(v)`, which holds the cursor's liveness, and no `PW_` instance exists but the left side's.
- **A K2 corner the argument misses: a `package` whose left side cannot hold where it stands** (a `when` that no count satisfies for the ghosts' values there). Silicon then makes the wand from no state and consumes nothing (`rules/MagicWandSupporter.scala:411-424`). In the `if` branch the old wand keeps another cursor, in the `else` branch with a changed ghost another ghost value, and item 6's row reports it. In the `else` branch with no ghost changed, the empty new wand and the real old one have equal arguments: the row passes, and the back edge drops one of the two. I can argue that no execution that reaches a passing `G` takes that path (the `when` that cannot hold there cannot hold at `G`, by the scripts' own implications), but that argument is global and the record's is local. Correction 1 removes the case.
- Item 6's last sentence and the script's `apply` both lean on "two wands with equal arguments hold nothing"; item 14 does not say it. With correction 1 it holds for K2 as well.

## (ii) Other ways for a left side to be dropped: none found
- **The entry `package`:** a consume in a package is greedy and goes the package's own heaps first, left side before the outer state (`MagicWandSupporter.scala:378, 517`; `ChunkSupporter.scala:115-117`); `w_h` is `v`'s own term, and the function's state holds no `PW_` instance (the backstop).
- **Two wands of one shape in a script:** the `apply` names its wand by arguments, so it can take another walk's only where the arguments are equal, and those hold nothing.
- **A package that cannot hold:** above. **A null `w_p`:** your `&&`. **`G`:** its `apply` takes the wand of `(w_c, w_h[, w_g])`, which by the above was proved from its left side.
- For Audit K's brief, trusted base, no finding: a file that also has an array may make `lv` or a cell field quantified in Silicon; the script then takes the cursor's liveness through the quantified path, where `transfer` equates snapshot maps across heaps (`MagicWandSupporter.scala:176-186`). The liveness value is the only one that overlaps.

## The corrections
1. **Item 5, K2 bullet.** Replace "`else { package W(v, w_h, w_n) { apply W(v, w_h, w_g) } }`" by "`else { if (<some w_n<k> != w_g<k>>) { package W(v, w_h, w_n) { apply W(v, w_h, w_g) } } }` (where no ghost changed, the wand of the invariant is the one wanted; a clause without ghosts has no `else`)". An eleventh listed difference from the spiked Viper.
2. **Item 14.** Replace from "A step's is:" to "holds nothing." by: "A step's is: the link row makes the cursor a link of the passed node, so the script's `fold` of `P(w_p)` consumes the cursor's unit; a non-null node's unit exists once, and it must be held outside the wand afterwards (at the back edge by the invariant, at a jump by the give-back, whose `fold` of `PW(w_c)` needs it), so the unit the script consumed was the left side's; a null cursor's left side holds nothing. K2's `else` wand is for the same reason: its script's `apply` consumes `PW(v)`, which holds the cursor's liveness. A `package` whose left side cannot hold where it stands consumes nothing; the old wand then keeps other arguments (another cursor, or a ghost that changed: the `else` stands only where one did) and item 6's row reports it. So two wands of one shape with equal arguments both hold nothing (each would hold the token of `b`'s block): an `apply` cannot take a wrong one, and the row of a walk's own shape at its back edge hides none."
3. **Item 13.** "the link row stands before every `package` that has a script" refuses K2's `else` package, whose script is one `apply`. Write "before every `package` whose script holds a `fold`".
4. **Item 5, rule 2.** After "the links `m` that the loop's assignments pass" add "(the `m` of `v = v->m` and of the initializer of `x`)".
5. **The header.** "Amends" gains "0073 item 18 and its 'Not built' (a chain in a loop's condition, for a kept walk's cursor)".

## Checked
The difference `rec/0077-diff-1-2.txt` whole and items 3 to 6, 9, 10 and 14 of the draft as it stands; `orch/cut/x1_cut.c` and the two differences `x1.kw` to `x2.hole` (the empty-instance fold) and `x2.hole` to `x3.linkrow` (the row); 0070 items 2 and 3 (a nullable predicate's nested unit stands under `p != null` with no other condition, so a fold of a non-null passed node always needs the link's unit). Taken from your message unverified: the three run results. For Audit F by name: correction 1's case.
