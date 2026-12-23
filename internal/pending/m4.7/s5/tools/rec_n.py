"""Record 0076 items 13 to 16 before Part N1's code (advisor report 2, session 5). Run once, after Commit 6b's record text."""
import re, sys
p = sys.argv[1] + '/internal/decisions/0076-function-pointers.md'
s = open(p).read()
i = s.index("13. **The form** (answer 701;"); j = s.index("17. **The address of a local** (Part N2;")
new = '''13. **The form** (answer 701; amends 0070 item 2). In a function's `requires` and `ensures`, the argument of an
    instance of a user predicate may be `*n`, with `n` a parameter whose type is a pointer to **exactly** the predicate's parameter type (a compiler-generated cast between two pointer types, which C adds with a warning only, is never read through), **when an unguarded
    `cerastes_owns(*n)` stands earlier in the same clause list** (the encoder refuses any other order: Viper finds such a contract not well formed). It is the instance of the value the cell holds in the state the clause is read in: at entry for a `requires`, at the return for an `ensures` (after `*n = next` the function owes the instance of `next`).
    *The place is read from the IL's node*, the indirection of the parameter itself (`*n`; `*&*n` is that node), never from its lowered form: `n[0]`, `*(n + 0)`, `**pp`, `*g` of a global, `*q` of a local and `cerastes_old(*n)` are refused.
    *One clause list at a time:* the `requires` and the `ensures` each need their own `owns(*n)` before their own instance, and an `owns(*n)` in a list without the place instance is an atom beside an instance as any other (0069 item 4). *Which cell:* the one the parameter named at entry, as for every place of a parameter in an `ensures`, also where the body assigns `n`.
    *A getter* may be applied to `*n` (`g(*n)`, `cerastes_seq_len(g(*n))`) where its own list holds the instance, `cerastes_old_value` of such an application in an `ensures` and the measure where the `requires` holds it (T: the chapter's filter says the list did not grow; P); the old value is the whole expression, the read of `*n` included, in the entry state.
    *One instance:* a clause list with an instance over a place holds no other instance, of any predicate, over a parameter, a place or the result (question 801). Anything else of "Not built"'s by-reference list is refused, `cerastes_unfolding(P(*n), E)` in every position and a getter over `*n` in a loop invariant or a `check` among it.
    A function with an instance in its contract, plain or over a place, satisfies no function type: a contract type cannot give one (713), so its conversion is reported there (`function-type`, `permission`; probed, session 5).
14. **The atom beside it.** The rule that no atom stands beside an instance (0069 item 4: two liveness lines on one
    cell would make the `requires` infeasible and the body verify vacuously) admits exactly item 13's `owns(*n)`: its
    liveness line is the cell's block's, the instance's is the pointee's, and item 16's row refuses the one case where
    they meet. Every other rule that leans on "a contract with an instance has no atom" is looked at with it (0069 item 4, 0070 item 11: a loop that carries the cell while the instance stays in the frame; the amounts lent for a liveness cell that the function holds as the instance's unit; the function's end).
15. **The address of a link as an argument.** For a callee that holds an instance over the place of its parameter, the
    argument may be `&v->m` (`v` an unmarked pointer variable whose address is not taken, or a parameter; `m` a pointer
    member of exactly the predicate's parameter type). The cell is matched by `call_atoms` first, then the instance of its value. `&(*n)->next` (VeriFast's spelling) is refused with a text that says to read `*n` into a local first.
16. **Rows.** The unit is 0070 item 3's with the cell's value as `a` (the nullable guard included; never an unguarded
    liveness `acc`), written over the cell's own text, with no temporary. At a call and at a return: the atom's rows
    first (so the cell's permission is shown before it is read), then the separation row, then the instance's rows. **The
    separation row compares liveness cells** (`*n != NULL ==> lvloc(block_of(*n)) != lvloc(block_of(n))`) at each call and
    return, category `permission`; an infeasible `requires` can be established by no caller, and the row gives the
    failure a category. (With one instance in a list this is the only pair; a list with two needs a row for each place against each instance: question 801.) The leak exemption of a returned instance is a
    snapshot of the cell's value, taken at the return after those rows, and the bound of one instance per value (`perm(P(x)) <= write`) stands beside it. No row is keyed by a parameter index for a
    loaded argument. A recursion that leaves the list at `*n` as long as it was fails `termination`.
'''
s = s[:i] + new + s[j:]
a = "- **By reference:** an instance over any other loaded place (`nodes(s->head)` in a contract, `**pp`, an element), in a\n  loop invariant or a `check`, or beside `reads(*n)`;"
assert s.count(a) == 1
s = s.replace(a, "- **By reference:** an instance over any other loaded place (`nodes(s->head)` in a contract, `**pp`, an element, `n[0]`), in a\n  loop invariant or a `check`, or beside `reads(*n)`; `cerastes_unfolding` of one; a second instance beside one over a place (question 801);")
open(p, 'w').write(s)
