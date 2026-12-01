## D. The owed ports' sources (`~/Documents/verifast`, branch `generic2`)

| Session | Sources |
|---|---|
| M4.5e2 | `examples/insertion_sort.c` (276 lines; a linked list, replaced by an array insertion sort) |
| M4.5f1 | `examples/cell.c` (86) |
| M4.5f2 | `tutorial_solutions/stack.c` (81; the handoff does not say which of three `stack.c` files it means; this one sits beside the other two ports, inferred), `tutorial_solutions/sum.c` (127), `popn.c` (140) |
| M4.5f3 | `tutorial_solutions/reverse.c` (169), `sum_full.c` (140; an inductive type and fixpoints), `push_all.c` (206) |
| M4.6 | `tutorial_solutions/strlen.c` (25), `memcpy.c` (42), `memcmp.c` (22): index loops over `char`; `s + i` appears only in their specifications |
| M4.7 | `tutorial_solutions/byref.c` (142), `examples/functions/functions.c` (201) |

Searched in all of these and in `examples/stack.c`: no `][`, no `forall`, no array of structures, no
`malloc` with a product. Only the three string sources use a subscript at all.
