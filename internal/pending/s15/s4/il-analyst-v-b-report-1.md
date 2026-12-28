# il-analyst-v-b report 1 (S15 session 4): VIR header and Part S's rules in check_program

Outcome [R]: the tree compiles (cmake --build, rc 0, 05:1xZ). No verifier run, no self-test run yet. Nothing proven about acceptance until the encoder produces the nodes.
- Header: `Expr::Kind::StrResult` (Bool) and `StrRest` (size_t), `Builder::str_result` / `str_rest` (vir.h, vir.cpp); `same_pure_expr` case; `VIR-READY` written.
- `check.cpp` `result_string_rules` (called from `function()` before the clause walk): accepts exactly what is listed in `interface-notes.md`, "Built: Part S in check.cpp"
  (positive identification: ordinary function; chain or `r == NULL ||` chain; the two orderings before the atom; one ordered string parameter; partner atoms; `StrRest` behind it as an operand).
  `Checker::expr` refuses every node the rule did not judge ("outside a contract"). The sequencing walk treats both as leaves.
- `lower.cpp`: ONLY the placeholder in `lower_node` (internal error), il-analyst-l's to replace.
- Walkers: listed in `interface-notes.md`; none skips the two kinds in a way that changes an answer (both children are leaves, no read of memory) [R: switch list, il-analyst-v-b/switches.py].

For edg-backend: the encoder's acceptance must not be wider than the list; `!cerastes_strlen(r)` and a bare `cerastes_strlen(r)` condition are refused here.
Counsel calls: none. Processes of mine: none.
