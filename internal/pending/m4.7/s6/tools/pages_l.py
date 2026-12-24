from pg import edit, P
edit(P + 'annotations.adoc', [(
"""`cell_set`, which needs `cell(c)`, which this function does not hold"), its pointer must not be null, its allocation must not
have ended, and two instances of one `requires` must be of different allocations; at a `return` (or
the closing brace), the same for the `ensures`.""",
"""`cell_set`, which needs `cell(c)`, which this function does not hold"), its pointer must not be null (unless the predicate has the null
test), its allocation must not
have ended, and two instances of one `requires` must be of different allocations, or both null where the predicate has the null test (two lists that are
both empty: <<predicates-in-loops,the function then holds that predicate for null twice>>); at a `return` (or
the closing brace), the same for the `ensures`."""),
("""when both are for the same empty object), ..."). Three or more instances of one predicate, and two at a
call or in a contract, must still be of different allocations even when they are null (a false alarm,
planned for M8).""",
"""when both are for the same empty object), ..."). Two in one contract are read the same way, and there they may also be of two different predicates, unless one of them is over a list
held by reference (`nodes(*n)`, xref:memory.adoc#list-by-reference[A list by reference]). Three or
more instances of one predicate must still be of different allocations even when they are null (a false alarm,
planned for M8).""")])
edit(P + 'memory.adoc', [(
"""`CERASTES_FOLD`. Not supported yet: a second list in such a contract; a list over any other loaded place""",
"""`CERASTES_FOLD`. A contract may hold two lists, each by value or by reference (`cerastes_owns(*a) && nodes(*a) && cerastes_owns(*b) && nodes(*b)`); both may be
empty. Not supported yet: a third list in such a contract; a list over any other loaded place""")])
