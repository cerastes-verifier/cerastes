# lint-owner report 1 (the leaf table's source), 12:46Z

The format is the one under LEAF TABLE FORMAT in `S/lint-owner-state.md`: on the head line of every method whose text holds a member-step receiver inside a user quantifier or a ghost
name with `_m<k>`, one comment token before `cerastes:struct-types`: `cerastes:struct-leaves <type>=<path>:<suffix>,...` (all leaves that member steps alone reach, declaration order, one
word per type, the same text on every head). The type of a root that is no formal (a call row's `t__N`, a local) is read from the CALLEE's witness at the argument's position, so the
lowering writes nothing else. il-analyst-l built to it (its report 1, item 7).

The table is checked against: a method's own formals' leaf rows (same suffix at a listed path), `alloc_<type>` when the file declares it (every listed leaf stated), one text per type
in the file; where the file has no atom and no allocation of the type, the table is only the lowering's claim, and a read without an atom has no permission (fails closed in Silicon).
