# S14 session 1: interface notes (il-analyst-V, Step 1)

Code against these names. Nothing is built yet (no file under `src/` is edited). The rule is record 0077 (today the plan's §2);
where this file and the rule differ, the rule wins and I change this file. [R] = read in the source; [I] = my design choice.

## 0. Three things that must be settled before code (the orchestrator)
1. **`src/vir/lowered.cpp` has no owner** and holds the builders of `low::` expressions and `is_predicate_name` (:233) [R]. I ask for it.
2. **A new `vir::Stmt::Kind` breaks the build of `lower.cpp`** (`-Wall -Werror`, CMakeLists.txt:29, so `-Wswitch`) until its ten
   exhaustive switches get a case (§4). Protocol: I tell il-analyst-L when `vir.h` is about to change; he adds the ten cases in the
   same step. Same for nothing else: the new `low::` kinds break only `emit.cpp` (mine) [R: grep of `LExpr::Kind` in `lower.cpp` shows comparisons].
3. **A mutual-cycle node with a self-link** (`struct A { owning A *next; owning B *b; }`, `B` owning back to `A`): item 1 admits
   `a = a->next` (same predicate), §1 "Not built" says a walk of nodes of a mutual cycle is not built. My default: `kept_walk` refuses it
   (fail closed, lowered as today).

## 1. `vir::KeptWalk` and `vir::kept_walk` (`src/vir/vir.h`, `vir.cpp`)

```cpp
// Record 0077 item 1: why a loop is no kept walk; `kept` is the one value that goes with a walk.  Each value is one named test.
enum class KeptReject
{
    kept,
    form,                  // not a While statement of LoopForm::While (`do ... while`, `do ... while (0)`)
    no_instance,           // the invariants hold no instance conjunct
    instances,             // they hold two or more
    cursor,                // the argument is no `Local`, or its variable is marked (owning, ref_to_uninit, ghost) or address-taken
    predicate,             // not a node predicate (K1); a user's predicate (K2 needs the clause: Part F)
    mutual,                // the node's structure lies on a cycle of the owning graph with another structure
    assigned_in_condition, // an AssignE of the cursor in the condition
    assigned_in_inner_loop,
    assignment,            // an assignment to the cursor that is neither `v = v->m` nor `v = x`
    no_assignment,
    call,                  // a call of a function that frees, or whose contract holds an instance or a block atom that may cover a node
    node_store,            // a Store / StoreE / array statement that writes a value that is, or holds, a pointer to a node
    written_fold,          // a Fold, or an Unfold that is not `inserted`
    jump,                  // a `goto` or a label, in the loop or anywhere in the function
    inner_loop             // an inner loop that is neither an ordinary loop (not `is_predicate_loop`) nor a kept walk
};
const char* kept_reject_name(KeptReject why); // the enumerator's name, for the debug print of table T-K

struct KeptWalk
{
    const Stmt* loop {nullptr};          // the loop's identity
    const Var* cursor {nullptr};         // `v`
    const Expr* instance {nullptr};      // the Instance node of the invariant over `v`
    int clause {0};                      // its index in loop->invariants
    const Function* predicate {nullptr}; // `I`
    bool user_predicate {false};         // false: K1; true: K2 (never set in session 1)
    // K2 (Part F): the clause `CERASTES_KEEPS` and its ghosts join here; not built
    std::vector<int> links;              // the member indices `m` the loop's assignments pass, ascending, each once
    SrcLoc loc;                          // loop->keyword_loc, or loop->loc when that is unknown
    // filled by kept_walks only
    int number {0};                      // 0, 1, ... in pre-order of the function's body: the suffix of its ghost names
    std::vector<const Stmt*> enclosing;  // the loops (form != DoOnce) around `loop`, outermost first; empty: a walk in no loop
};
// THE one definition.  `f` is read for its parameters and, when `f.body` is set, for a `goto` or label anywhere in it.
std::optional<KeptWalk> kept_walk(const Function& f, const Stmt& loop, KeptReject* why = nullptr);
// Every kept walk of `f`, in pre-order, with `number` and `enclosing`
std::vector<KeptWalk> kept_walks(const Function& f);
```
**A caller passes** the function and a `While` statement; **no kept walk** is `std::nullopt` (and `*why`, the first failing test in
the enum's order). Callers: `place_give_backs`, `check_program`, `lower.cpp` (`kept_walks(f)` once per method, then by `loop`), and
the reader in Part C (`loop_dereferences_list_node`, `encode.cpp`, runs today **before** `b_.loop` builds the statement [R: the
`stmk_for` arm, `c != nullptr && inv_ok && !loop_dereferences_list_node(...)`], so Part C must build the loop first; and `f.body` is
not set then, so the function-wide `goto` test is `check_program`'s backstop there).

Accepted shapes, positively [I]:
- the assignment: a `Stmt::Assign` with `var == v` and `expr` = `Deref(MemberAddr(Local v, m))` (the shape of `vir::link_chain`, one step),
  `m` a link (`is_node_link`) whose pointee structure is that of `I`'s parameter; or `expr` = `Local x`, `x` unmarked, not address-taken,
  declared by a `Decl` inside the loop's body whose initializer is `Deref(MemberAddr(Local v, m))`, and no other Assign or AssignE of `x`.
  Any `AssignE` of `v`, anywhere in the loop, is refused.
- a call: accepted only if the callee does not `deallocates`, not `holds_instance`, and every `contract_block_atoms` atom has a pointee
  that is bool, int, or a structure with `!holds_node`.
- a store: accepted only if the stored value's type is bool, int, or `!holds_node`.

## 2. The VIR statements (item 7) and `vir::place_give_backs`

```cpp
// Record 0077 items 5 and 7: one thing the lowering writes before a jump
struct KeptAction
{
    enum class Kind
    {
        Step,    // the step of `walk`: [K1] the fold on demand over the cursor, item 5's blocks and rows, the `package`, then `w_c := v`
        GiveBack // the give-back `G` of `walk`
    };
    Kind kind {Kind::Step};
    const Stmt* walk {nullptr}; // the loop statement of the kept walk
};

// in Stmt::Kind, appended after GhostCall:
        GiveBack // record 0077 item 7: `G` of the kept walk `walk`.  No `var`, `expr`, `addr` or child.  A direct statement of a Block.
// in struct Stmt:
    const Stmt* walk {nullptr};            // GiveBack
    std::vector<KeptAction> kept_actions;  // Break, Continue, Return: before the jump, in execution order (innermost first)

// Inserts the GiveBack statements and sets `kept_actions` in every function body of `p` (record 0077 items 5 and 7).  Call once,
// after the program is built and before check_program.  A program without a kept walk is not touched.
void place_give_backs(Program& p);
```
- **Who calls it, when:** `encode.cpp` `verify_encode`, on the line before `vir::check_program(program)` (edg-backend). Every self-test
  case that builds a kept walk calls it before `check_program` (il-analyst-L). There is **no VIR dump** in the tree [R: no printer in
  `src/vir`], so "the dump shows them" has nothing to do; the Viper shows them.
- **The back edge has no statement:** `loop()` writes that step from the `KeptWalk` itself (after today's fold on demand over `v` and
  its rows, before the leak rows), for the body's end and `continue` alike, after the `for` step. The normal exit's `w_c := v` likewise.
- **Jumps (item 7's second bullet; item 5):** marks, not statements, because a `return`'s `G` stands between its value and its rows,
  and the step of an outer walk stands in the landing. So:
  - `break` of the walk `L` itself: `{Step L}`.
  - `return` inside `L`: `{..., Step L, GiveBack L}`; inside walk `M` inside `L`: `{Step M, GiveBack M, Step L, GiveBack L}`. A walk whose
    region the `return` stands in but outside its loop: `{GiveBack}` only. **Lowering:** value first, then the list in order; where the
    `return` leaves a loop nested in `L`, the entries from `Step L` on stand in the landing at `L`'s level (table T-J).
  - `break` / `continue` of an enclosing loop, `switch` or `do ... while (0)` that stands after `L` and before its place and whose
    target construct contains the place: `{GiveBack L}`. A jump whose target lies between `L` and the place passes nothing: no entry.
- **The place** [rule item 7]: chain of Blocks from the one holding `L` out to the body of the innermost enclosing loop (form !=
  DoOnce), else the function's body; "mentions" = `collect_local_uses` holds the cursor's id (it reads invariants, measures and ghost
  statements [R: vir.cpp:3839]); the outermost block with a mention after the statement holding `L` wins, `G` after its last one; none:
  right after `L`. In each block the scan stops before the first later statement whose first leaf statement (a `Block`'s first,
  recursively: a `for` is `Block{init, While}` [R: encode.cpp `stmk_for`]) is an `Assign` of the cursor whose value does not mention it:
  `G` stands before that statement and no outer block is looked at. Where the slot is no Block (`if (c) while (...) ...;`), the slot
  becomes a new `Block{L, GiveBack}`. Two at one place: the higher `number` first.

## 3. `check.cpp` (mine)
- A `GiveBack` only as a direct statement of a Block in a verified function (`lemma_stmt_kind_ok`: false; `step_shape`: false).
- **Recompute and compare:** the `GiveBack`s and `kept_actions` of each function must be exactly what placement computes on the body with
  them ignored; a missing, extra or moved one, or one whose `walk` is no `kept_walk` loop, is a problem (this also catches a caller that
  forgot `place_give_backs`). `predicate_loop_rules` is unchanged and still runs on a kept walk.

## 4. Every walker over `vir::Stmt` and its answer for `GiveBack` [R: the list is a script over the four files]
| File:line, function | Owner | Answer |
|---|---|---|
| vir.cpp:485 `scan_assigned` | V | writes no VIR variable |
| vir.cpp:5359 `stmt` (static-address leaks) | V | nothing |
| check.cpp:8153 `lemma_stmt_kind_ok`, :11091 `step_shape` | V | false |
| check.cpp:8430 `stmt` | V | §3 |
| check.cpp:13904 `walk` (goto problems), :14705 `stmt` | V | nothing |
| **lower.cpp:22858 `stmt`** | L | the lowering of `G` |
| **lower.cpp:26056 `stmt_touches`** | L | `true` (folds, applies: moves heap) |
| **lower.cpp:26855 `writes_in`** | L | nothing, as for Fold and Unfold |
| **lower.cpp:3519 `find_flagged`, :14532 `nothing_runs` (returns `after`), :23135 `label_depths`, :23220 `collect_jumps`, :23274 `collect_gotos`, :26133 `exits_of`, :34351 `case_checks`** | L | nothing |

Walkers with a `default` or `if` chain see a childless statement and need nothing: `stmt_holds_fold` / `is_predicate_loop` (the loop
around holds `L`, whose invariant already makes it one), `stmt_holds_inserted_fold`, `collect_local_uses` (names no variable), `open_nodes`,
`encode.cpp list_derefs_stmt` (runs before placement). `kept_actions` needs no walker (no expression, no child).

## 5. `low::` (`src/vir/lowered.h`; `src/viper/emit.cpp`; builders in `lowered.cpp`)
```cpp
// LExpr::Kind, appended:
        Wand,        // `a --* b` (a: the left side, b: the right side).  Only as the whole condition of an invariant, of Package or Apply, the operand of
                     // PermOfWand, the resource of ForPermWand.  A side with a conjunct is an `and_` chain (printed in parentheses)
        PermOfWand,  // `perm(a)`, a: a Wand
        ForPermWand  // `forperm <binders> [a] :: b`, a: a Wand over the binders.  Only the whole condition of an Assert
E wand(E lhs, E rhs);
E perm_of_wand(E w);
E for_perm_wand(std::vector<LVar> binders, E w, E body);
// LStmt::Kind, appended:
        Package,     // `package <expr>` (expr: a Wand); then_body: the script (Fold, Unfold, Apply only; empty: no braces)
        Apply        // `apply <expr>` (expr: a Wand)
// in LStmt:
    std::vector<Check> more_checks; // further map entries of the statement's own line (K2: a script fold has two rows, by Silicon's reason)
```
- `check` is the first map entry of a `Package` / `Apply` line (ids `package.failed`, `apply.failed`; K1: all `internal`).
- **The wrapper:** `is_predicate_name` also accepts `PW_<name>__<id>`, so `pred_acc`, `perm_of_pred`, `for_perm_pred` serve it
  (`PW_node__0` wraps `PL_node__0`). The declaration is an ordinary `LPredicate`: `name` `PW_...`, `formal` `{"x", Ref}`, `body`
  `acc(PL(x), write) && ((x != null) ==> acc(lvloc(block_of(x)).lv, write))`, pushed after the `PL_` predicates; no new kind.
- `old[lhs](e)` (K2) is the existing `old_(e, "lhs")`; there is no `label lhs` statement.
- **Printed forms** (as the spike's `vpr/n1_rounds.kw.vpr`): `invariant acc(PW_x(v), write) --* acc(PW_x(w_h_0), write)`;
  `perm(acc(..) --* acc(..)) > none`; `assert forperm a: Ref, b: Ref [acc(PW_x(a), write) --* acc(PW_x(b), write)] :: (a == v) && (b == w_h_0)`
  (or `:: false`); `assert forperm x: Ref [PW_x(x)] :: false` (the existing ForPermPred).
- **For il-analyst-L:** `each_check` (lower.cpp:23440) must visit `more_checks`; `lreads_heap` (:13916) finds the `PredAcc` inside a
  wand by recursion; `poison_in` and `calls_in_lowered` reach a script through `then_body`.

## 6. Ghost locals (the lowering's; `LMethod::locals`)
`w_h_<n>`, `w_p_<n>`, `w_c_<n>`, all `Ref`, `n` = `KeptWalk::number` (always suffixed; user names are `v_...`, and no generated name
begins `w_` today [R: grep]). K2 later: `w_g<k>_<n>`, `w_n<k>_<n>`. Set to `null` at the method's start and at the top of the body of
each loop in `enclosing` (item 2); `w_p_<n> := v` at the top of the walk's own body (item 4). The K1 row of item 6 stands at the back edge
of `enclosing.back()`, or at the function's ends when `enclosing` is empty; the backstops at every end and every loop in `enclosing`.

## 7. Traps
- **A `for` step that assigns the cursor** runs after the body and after `continue`: the back-edge step must come after it. `step` may be a
  Block of Assigns; the body may be a single statement, not a Block.
- **`v = x`**: `x` read before the cursor moved; if the `Decl` follows an advance, two nodes are passed: the held row fails (`leak`).
- **A `for` initialization is not a statement of the outer block** (`Block{init, While}`): the "assigns without reading" test must look inside.
- **A second walk with the same cursor and no reassignment** (`while (p && p->v != 1) ...; while (p) ...`): both places end up together,
  the later walk's `G` first.
- **Loops inside:** an inner loop that opens the outer cursor's node is a predicate loop, not an ordinary one: `inner_loop`.
- **`DoOnce`** is no loop for `B`, `enclosing` and the resets, but is a `break` target.
- **`switch`:** `Case` markers are statements of the body's Block; a path that jumps to a case past `L` reaches `G` with `w_c == null`, and the
  guard skips it. A `break` of a switch around `L` and the place needs `GiveBack`; of a switch nested between them, nothing.
- **A `return` as the last mention** (`return n->value;`): `G` follows it as dead code and the `return` carries `GiveBack` itself.
- **The guard makes a second `G` harmless**: `perm(W) > none` is false after the `apply`.
