# M4.5f3 planning survey: the VeriFast ports and the row's consumers (2026-12-10)

A read-only Explore agent's report (Opus), kept verbatim below this line. Nothing was built or run. `VF/` is `~/Documents/verifast` (`generic2` @ `0fb63506`), `WT/` the worktree `.claude/worktrees/m4.5f5`.

---

# M4.5f3 survey: ghost sequences, lemmas and their consumers

Everything here was read only. Nothing was edited, built or run, and I did not call the advisor tool, as you asked. Each claim is tagged [read: path:line] or [inferred].

The VeriFast tree is `~/Documents/verifast`, branch `generic2` at `0fb63506` [read: `git log -1` in that tree]. Below, `VF/` means `/home/mborland/Documents/verifast/` and `WT/` means `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5/`.

## 0. What matters most for the planner

1. **The three ports do not use `bin/list.gh`.**
   - `reverse.c` and `sum_full.c` declare their own `inductive ints = ints_nil | ints_cons(int, ints)` and their own fixpoints. `reverse.c` also proves its own two lemmas [read: VF/tutorial_solutions/reverse.c:14-28,84-118; sum_full.c:14-28,56-61].
   - `push_all.c` uses no sequences at all. Its predicates take an `int count`, and it has four spatial `lseg` lemmas [read: VF/tutorial_solutions/push_all.c:14-18,36-120].
   - `list.gh` is in scope in every file through `prelude.h:5` (`//@ #include "list.gh"`) [read: VF/bin/prelude.h:5]. It has no `sum` fixpoint, and neither does any other `bin/*.gh` [read: grep of VF/bin/*.gh].
2. **The "port inventory" in `internal/notes/m4.5.md` no longer exists.** The file says it "was `build/m4.5a/ports.md` in M4.5a's worktree (gitignored, and gone with it)" [read: WT/internal/notes/m4.5.md:14]. Section 5 rebuilds the consumer list from the files that replaced it.
3. **vlibc has no string contracts today.**
   - There is no `string.h` anywhere in `third_party/vlibc`. `include/vlibc/stdlib.h` is the only header [read: `find third_party/vlibc`].
   - vlibc's CLAUDE.md puts `<string.h>`'s contracts and `vlibc_strlen/memcpy/memcmp/strcmp` in M4.6 [read: WT/third_party/vlibc/CLAUDE.md:143-146,190].
   - The only string contracts that exist are VeriFast's own `bin/string.h`, quoted in section 3.
4. **No Viper `Seq[` appears anywhere in `src/`, `internal/encoding.md` or `tests/viper-smoke`** [read: negative grep]. Sequences would be new to the encoder.
5. **A planning directory for M4.5f3 already exists:** `WT/internal/pending/m4.5f3/planning/`, with `README.md`, `verifast.md`, `abduction.md`, `fusion.md`, `frontends.md` and `cerastes-side.md` [read: ls].
   - It covers wands, fold synthesis and unknown-length buffers.
   - It does not cover how sequences or lemmas would be spelled in C++.
   - The owner's directions (wands instead of `lseg`; strings by wands first, with the other front ends' fallback; "explore the space" for ghost values; EDG fork additions "completely fine") are at [read: WT/internal/notes/m4.5f.md:62-80] and [read: WT/internal/questions.md:1852-1892].

---

## 1. The three VeriFast originals

| File | Lines | VeriFast run |
|---|---|---|
| `/home/mborland/Documents/verifast/tutorial_solutions/reverse.c` | 169 | `verifast_both -c -disable_overflow_check reverse.c` [read: VF/testsuite.mysh:452] |
| `/home/mborland/Documents/verifast/tutorial_solutions/sum_full.c` | 140 | `-disable_overflow_check` [read: VF/testsuite.mysh:449] |
| `/home/mborland/Documents/verifast/tutorial_solutions/push_all.c` | 206 | `-disable_overflow_check` [read: VF/testsuite.mysh:451] |

The cerastes sources table agrees on all three [read: WT/internal/pending/m4-replan/d-port-sources.md:8]. All three files are 150–210 lines. You asked for every annotation line from files over 150 lines; since they are short, I quote each in full.

### 1.1 `reverse.c` (full) [read: VF/tutorial_solutions/reverse.c:1-169]

```c
#include "stdlib.h"

struct node {
    struct node *next;
    int value;
};

struct stack {
    struct node *head;
};

/*@

inductive ints = ints_nil | ints_cons(int, ints);

fixpoint int ints_head(ints values) {
    switch (values) {
        case ints_nil: return 0;
        case ints_cons(value, values0): return value;
    }
}

fixpoint ints ints_tail(ints values) {
    switch (values) {
        case ints_nil: return ints_nil;
        case ints_cons(value, values0): return values0;
    }
}

predicate nodes(struct node *node, ints values) =
    node == 0 ?
        values == ints_nil
    :
        node->next |-> ?next &*& node->value |-> ?value &*& malloc_block_node(node) &*&
        nodes(next, ?values0) &*& values == ints_cons(value, values0);

predicate stack(struct stack *stack, ints values) =
    stack->head |-> ?head &*& malloc_block_stack(stack) &*& nodes(head, values);

@*/

struct stack *create_stack()
    //@ requires true;
    //@ ensures stack(result, ints_nil);
{
    struct stack *stack = malloc(sizeof(struct stack));
    if (stack == 0) { abort(); }
    stack->head = 0;
    //@ close nodes(0, ints_nil);
    //@ close stack(stack, ints_nil);
    return stack;
}

void stack_push(struct stack *stack, int value)
    //@ requires stack(stack, ?values);
    //@ ensures stack(stack, ints_cons(value, values));
{
    //@ open stack(stack, values);
    struct node *n = malloc(sizeof(struct node));
    if (n == 0) { abort(); }
    n->next = stack->head;
    n->value = value;
    stack->head = n;
    //@ close nodes(n, ints_cons(value, values));
    //@ close stack(stack, ints_cons(value, values));
}

int stack_pop(struct stack *stack)
    //@ requires stack(stack, ?values) &*& values != ints_nil;
    //@ ensures stack(stack, ints_tail(values)) &*& result == ints_head(values);
{
    //@ open stack(stack, values);
    struct node *head = stack->head;
    //@ open nodes(head, values);
    int result = head->value;
    stack->head = head->next;
    free(head);
    //@ close stack(stack, ints_tail(values));
    return result;
}

/*@

fixpoint ints ints_append(ints values1, ints values2) {
    switch (values1) {
        case ints_nil: return values2;
        case ints_cons(h, t): return ints_cons(h, ints_append(t, values2));
    }
}

lemma void ints_append_nil_lemma(ints values)
    requires true;
    ensures ints_append(values, ints_nil) == values;
{
    switch (values) {
        case ints_nil:
        case ints_cons(h, t):
            ints_append_nil_lemma(t);
    }
}

lemma void ints_append_assoc_lemma(ints values1, ints values2, ints values3)
    requires true;
    ensures ints_append(ints_append(values1, values2), values3) == ints_append(values1, ints_append(values2, values3));
{
    switch (values1) {
        case ints_nil:
        case ints_cons(h, t):
            ints_append_assoc_lemma(t, values2, values3);
    }
}

fixpoint ints ints_reverse(ints values) {
    switch (values) {
        case ints_nil: return ints_nil;
        case ints_cons(h, t): return ints_append(ints_reverse(t), ints_cons(h, ints_nil));
    }
}

@*/

void stack_reverse(struct stack *stack)
    //@ requires stack(stack, ?values);
    //@ ensures stack(stack, ints_reverse(values));
{
    //@ open stack(stack, values);
    struct node *n = stack->head;
    struct node *m = 0;
    //@ close nodes(m, ints_nil);
    //@ ints_append_nil_lemma(ints_reverse(values));
    while (n != 0)
        //@ invariant nodes(m, ?values1) &*& nodes(n, ?values2) &*& ints_reverse(values) == ints_append(ints_reverse(values2), values1);
    {
        //@ open nodes(n, values2);
        struct node *next = n->next;
        //@ assert nodes(next, ?values2tail) &*& n->value |-> ?value;
        n->next = m;
        m = n;
        n = next;
        //@ close nodes(m, ints_cons(value, values1));
        //@ ints_append_assoc_lemma(ints_reverse(values2tail), ints_cons(value, ints_nil), values1);
    }
    //@ open nodes(n, _);
    stack->head = m;
    //@ close stack(stack, ints_reverse(values));
}

void stack_dispose(struct stack *stack)
    //@ requires stack(stack, ints_nil);
    //@ ensures true;
{
    //@ open stack(stack, ints_nil);
    //@ open nodes(_, _);
    free(stack);
}

int main()
    //@ requires true;
    //@ ensures true;
{
    struct stack *s = create_stack();
    stack_push(s, 10);
    stack_push(s, 20);
    int result1 = stack_pop(s);
    assert(result1 == 20);
    int result2 = stack_pop(s);
    assert(result2 == 10);
    stack_dispose(s);
    return 0;
}
```

**Ghost features in `reverse.c`** (all [read: the file above]):
- **A user inductive type:** `inductive ints` (l.14), matched by `switch` in fixpoints and lemmas.
- **Fixpoints:** `ints_head` (16-21), `ints_tail` (23-28), `ints_append` (84-89), `ints_reverse` (113-118), each by structural recursion.
- **Predicates with a sequence value parameter:** `nodes(struct node *node, ints values)` (30-35) and `stack(struct stack *stack, ints values)` (37-38).
  - The bodies use the conditional assertion `node == 0 ? ... : ...`, the field points-to `|->` and `malloc_block_node/stack`.
  - They bind `?next`, `?value`, `?values0` and equate them by constructor: `values == ints_cons(value, values0)`.
- **`?values` binders in a `requires`** whose scope reaches the `ensures` (55-56, 69-70, 123-124).
- **Sequence terms in contracts:**
  - `ints_nil` (44, 149)
  - `ints_cons(value, values)` (56)
  - `values != ints_nil` (69)
  - `ints_tail(values)` and `result == ints_head(values)` (70)
  - `ints_reverse(values)` (124)
  - A literal sequence in a `requires`: `stack(stack, ints_nil)` (149).
- **Two lemmas**, both pure (`requires true`) and proved by structural induction with a recursive call in the `switch` arm:
  - `ints_append_nil_lemma` (91-100)
  - `ints_append_assoc_lemma` (102-111)
- **Lemma calls as ghost statements:** l.130 (before the loop) and l.141 (in the loop body).
- **A loop invariant** (l.132) with two instances of the same predicate, each with an existential binder (`?values1`, `?values2`), plus a pure equation over fixpoints that names the precondition's ghost `values`.
- **A ghost `assert` that binds new names mid-proof:** `//@ assert nodes(next, ?values2tail) &*& n->value |-> ?value;` (l.136).
- **`open`/`close`:** 49, 50, 58, 64, 65, 72, 74, 78, 126, 129, 134, 140, 143, 145, 152, 153. The wildcards `open nodes(n, _)` (143) and `open nodes(_, _)` (153) also appear.
- **C `assert`s in `main` that need the contents** (165, 167): `result1 == 20` and then `result2 == 10`.
- No `lseg`, no `list.gh` entity, and no loop `requires`/`ensures`.

**The `list.gh` counterparts** (not used by the file) [read: VF/bin/list.gh]:
- `ints` corresponds to `list<t>`, `ints_head` to `head`, `ints_tail` to `tail`, `ints_append` to `append`, `ints_reverse` to `reverse`.
- The lemmas correspond to `append_nil` (a `lemma_auto` in `list.gh`) and `append_assoc` (a plain `lemma`).
- With `list.gh`, the call at l.130 would be automatic, since `append_nil` is `lemma_auto` [inferred].

### 1.2 `sum_full.c` (full) [read: VF/tutorial_solutions/sum_full.c:1-140]

```c
#include "stdlib.h"

struct node {
    struct node *next;
    int value;
};

struct stack {
    struct node *head;
};

/*@

inductive ints = ints_nil | ints_cons(int, ints);

fixpoint int ints_head(ints values) {
    switch (values) {
        case ints_nil: return 0;
        case ints_cons(value, values0): return value;
    }
}

fixpoint ints ints_tail(ints values) {
    switch (values) {
        case ints_nil: return ints_nil;
        case ints_cons(value, values0): return values0;
    }
}

predicate nodes(struct node *node, ints values) =
    node == 0 ?
        values == ints_nil
    :
        node->next |-> ?next &*& node->value |-> ?value &*& malloc_block_node(node) &*&
        nodes(next, ?values0) &*& values == ints_cons(value, values0);

predicate stack(struct stack *stack, ints values) =
    stack->head |-> ?head &*& malloc_block_stack(stack) &*& nodes(head, values);

@*/

struct stack *create_stack()
    //@ requires true;
    //@ ensures stack(result, ints_nil);
{
    struct stack *stack = malloc(sizeof(struct stack));
    if (stack == 0) { abort(); }
    stack->head = 0;
    //@ close nodes(0, ints_nil);
    //@ close stack(stack, ints_nil);
    return stack;
}

/*@

fixpoint int ints_sum(ints values) {
    switch (values) {
        case ints_nil: return 0;
        case ints_cons(value, values0): return value + ints_sum(values0);
    }
}

@*/

int nodes_get_sum(struct node *node)
    //@ requires nodes(node, ?values);
    //@ ensures nodes(node, values) &*& result == ints_sum(values);
{
    //@ open nodes(node, values);
    int result = 0;
    if (node != 0) {
        int tailSum = nodes_get_sum(node->next);
        result = node->value + tailSum;
    }
    //@ close nodes(node, values);
    return result;
}

int stack_get_sum(struct stack *stack)
    //@ requires stack(stack, ?values);
    //@ ensures stack(stack, values) &*& result == ints_sum(values);
{
    //@ open stack(stack, values);
    int result = nodes_get_sum(stack->head);
    //@ close stack(stack, values);
    return result;
}

void stack_push(struct stack *stack, int value)
    //@ requires stack(stack, ?values);
    //@ ensures stack(stack, ints_cons(value, values));
{
    //@ open stack(stack, values);
    struct node *n = malloc(sizeof(struct node));
    if (n == 0) { abort(); }
    n->next = stack->head;
    n->value = value;
    stack->head = n;
    //@ close nodes(n, ints_cons(value, values));
    //@ close stack(stack, ints_cons(value, values));
}

int stack_pop(struct stack *stack)
    //@ requires stack(stack, ?values) &*& values != ints_nil;
    //@ ensures stack(stack, ints_tail(values)) &*& result == ints_head(values);
{
    //@ open stack(stack, values);
    struct node *head = stack->head;
    //@ open nodes(head, values);
    int result = head->value;
    stack->head = head->next;
    free(head);
    //@ close stack(stack, ints_tail(values));
    return result;
}

void stack_dispose(struct stack *stack)
    //@ requires stack(stack, ints_nil);
    //@ ensures true;
{
    //@ open stack(stack, ints_nil);
    //@ open nodes(_, _);
    free(stack);
}

int main()
    //@ requires true;
    //@ ensures true;
{
    struct stack *s = create_stack();
    stack_push(s, 10);
    stack_push(s, 20);
    int sum = stack_get_sum(s);
    assert(sum == 30);
    int result1 = stack_pop(s);
    assert(result1 == 20);
    int result2 = stack_pop(s);
    assert(result2 == 10);
    stack_dispose(s);
    return 0;
}
```

**Ghost features in `sum_full.c`** [read: the file above]:
- The same `ints`, `ints_head`, `ints_tail`, `nodes(node, ints)` and `stack(stack, ints)` as `reverse.c` (14-38).
- **One new fixpoint, `ints_sum`** (56-61). It is used in `result == ints_sum(values)` (67, 81).
- **`?values` binders** at 66, 80, 90, 104. The same sequence terms appear: `ints_nil`, `ints_cons`, `ints_tail`, `ints_head`, `!= ints_nil`.
- **A recursive C function** (`nodes_get_sum`, 65-77) with a sequence-valued contract. There is no loop, no lemma and no `lseg`.
- **`open`/`close`:** 49, 50, 69, 75, 83, 85, 93, 99, 100, 107, 109, 113, 121, 122.
- **Content asserts in `main`:** 134, 136, 138.
- **`list.gh`:** there is no `sum` in `list.gh` (its fixpoints are head, tail, length, append, reverse, mem, nth, distinct, take, drop, remove, remove_nth, index_of, map, forall, exists, update, all_eq, count) [read: VF/bin/list.gh:9-12 and the grep of `fixpoint` lines].
- **Why a getter alone is not enough** [inferred]: in VeriFast's `sum.c` (the M4.5f2 sibling), `nodes_get_sum` ensures only `nodes(nodes, count)` and states no content [read: VF/tutorial_solutions/sum.c:48-49]. The content fact is what `sum_full.c` adds.
  - A `nodes_sum` getter could carry `ints_sum`.
  - But `main`'s `result2 == 10` after two pops needs the second element, which only a sequence (or one getter per position) gives.

### 1.3 `push_all.c` (full) [read: VF/tutorial_solutions/push_all.c:1-206]

```c
#include "stdlib.h"

struct node {
    struct node *next;
    int value;
};

struct stack {
    struct node *head;
};

/*@

predicate nodes(struct node *node, int count) =
    node == 0 ? count == 0 : 0 < count &*& node->next |-> ?next &*& node->value |-> ?value &*& malloc_block_node(node) &*& nodes(next, count - 1);

predicate stack(struct stack *stack, int count) =
    stack->head |-> ?head &*& malloc_block_stack(stack) &*& 0 <= count &*& nodes(head, count);

@*/

struct stack *create_stack()
    //@ requires true;
    //@ ensures stack(result, 0);
{
    struct stack *stack = malloc(sizeof(struct stack));
    if (stack == 0) { abort(); }
    stack->head = 0;
    //@ close nodes(0, 0);
    //@ close stack(stack, 0);
    return stack;
}

/*@

predicate lseg(struct node *first, struct node *last, int count) =
    first == last ?
        count == 0
    :
        0 < count &*& first != 0 &*&
        first->value |-> ?value &*& first->next |-> ?next &*& malloc_block_node(first) &*&
        lseg(next, last, count - 1);

lemma void nodes_to_lseg_lemma(struct node *first)
    requires nodes(first, ?count);
    ensures lseg(first, 0, count);
{
    open nodes(first, count);
    if (first != 0) {
        nodes_to_lseg_lemma(first->next);
    }
    close lseg(first, 0, count);
}

lemma void lseg_to_nodes_lemma(struct node *first)
    requires lseg(first, 0, ?count);
    ensures nodes(first, count);
{
    open lseg(first, 0, count);
    if (first != 0) {
        lseg_to_nodes_lemma(first->next);
    }
    close nodes(first, count);
}

lemma void lseg_add_lemma(struct node *first)
    requires lseg(first, ?last, ?count) &*& last != 0 &*& last->value |-> ?lastValue &*& last->next |-> ?next &*& malloc_block_node(last) &*& lseg(next, 0, ?count0);
    ensures lseg(first, next, count + 1) &*& lseg(next, 0, count0);
{
    open lseg(first, last, count);
    if (first == last) {
        close lseg(next, next, 0);
    } else {
        lseg_add_lemma(first->next);
    }
    open lseg(next, 0, count0);
    close lseg(next, 0, count0);
    close lseg(first, next, count + 1);
}

@*/

int stack_get_count(struct stack *stack)
    //@ requires stack(stack, ?count);
    //@ ensures stack(stack, count) &*& result == count;
{
    //@ open stack(stack, count);
    struct node *head = stack->head;
    //@ nodes_to_lseg_lemma(head);
    struct node *n = head;
    int i = 0;
    //@ close lseg(head, head, 0);
    while (n != 0)
        //@ invariant lseg(head, n, i) &*& lseg(n, 0, count - i);
    {
        //@ open lseg(n, 0, count - i);
        n = n->next;
        i++;
        //@ lseg_add_lemma(head);
    }
    //@ open lseg(0, 0, _);
    //@ lseg_to_nodes_lemma(head);
    //@ close stack(stack, count);
    return i;
}

/*@

lemma void lseg_append_lemma(struct node *first)
    requires lseg(first, ?n, ?count) &*& lseg(n, 0, ?count0);
    ensures lseg(first, 0, count + count0);
{
    open lseg(first, n, count);
    if (first != n) {
        open lseg(n, 0, count0);
        close lseg(n, 0, count0);
        lseg_append_lemma(first->next);
        close lseg(first, 0, count + count0);
    }
}

@*/

void stack_push_all(struct stack *stack, struct stack *other)
    //@ requires stack(stack, ?count) &*& stack(other, ?count0);
    //@ ensures stack(stack, count0 + count);
{
    //@ open stack(stack, count);
    //@ nodes_to_lseg_lemma(stack->head);
    //@ open stack(other, count0);
    //@ nodes_to_lseg_lemma(other->head);
    struct node *head0 = other->head;
    free(other);
    struct node *n = head0;
    //@ open lseg(head0, 0, count0);
    if (n != 0) {
        //@ close lseg(head0, head0, 0);
        while (n->next != 0)
            /*@
            invariant
                lseg(head0, n, ?count1) &*&
                n != 0 &*& n->value |-> ?nValue &*& n->next |-> ?next &*& malloc_block_node(n) &*& lseg(next, 0, count0 - count1 - 1);
            @*/
        {
            n = n->next;
            //@ lseg_add_lemma(head0);
            //@ open lseg(next, 0, count0 - count1 - 1);
        }
        //@ open lseg(0, 0, _);
        n->next = stack->head;
        //@ lseg_add_lemma(head0);
        //@ lseg_append_lemma(head0);
        stack->head = head0;
    }
    //@ lseg_to_nodes_lemma(stack->head);
    //@ close stack(stack, count0 + count);
}

void stack_push(struct stack *stack, int value)
    //@ requires stack(stack, ?count);
    //@ ensures stack(stack, count + 1);
{
    //@ open stack(stack, count);
    struct node *n = malloc(sizeof(struct node));
    if (n == 0) { abort(); }
    n->next = stack->head;
    n->value = value;
    stack->head = n;
    //@ close nodes(n, count + 1);
    //@ close stack(stack, count + 1);
}

int stack_pop(struct stack *stack)
    //@ requires stack(stack, ?count) &*& 0 < count;
    //@ ensures stack(stack, count - 1);
{
    //@ open stack(stack, count);
    struct node *head = stack->head;
    //@ open nodes(head, count);
    int result = head->value;
    stack->head = head->next;
    free(head);
    //@ close stack(stack, count - 1);
    return result;
}

void stack_dispose(struct stack *stack)
    //@ requires stack(stack, 0);
    //@ ensures true;
{
    //@ open stack(stack, 0);
    //@ open nodes(_, _);
    free(stack);
}

int main()
    //@ requires true;
    //@ ensures true;
{
    struct stack *s = create_stack();
    stack_push(s, 10);
    stack_push(s, 20);
    stack_pop(s);
    stack_pop(s);
    stack_dispose(s);
    return 0;
}
```

**Ghost features in `push_all.c`** [read: the file above]:
- **Predicates with an integer value parameter** (not a sequence): `nodes(node, int count)` (14-15) and `stack(stack, int count)` (17-18). The bodies hold pure clauses (`0 < count`, `0 <= count`).
- **`lseg(first, last, count)`** (36-42): two pointer parameters plus a value parameter, guarded by `first == last ? ... : ...`.
- **Four spatial, recursive lemmas.** Each consumes and produces predicate chunks and recurses on `first->next`:
  - `nodes_to_lseg_lemma` (44-53)
  - `lseg_to_nodes_lemma` (55-64)
  - `lseg_add_lemma` (66-79), whose `requires` binds `?last`, `?count`, `?lastValue`, `?next`, `?count0` and holds bare field chunks
  - `lseg_append_lemma` (109-120)
- **Lemma calls:** 89, 99, 102, 129, 131, 146, 151, 152, 155.
- **Loop invariants:**
  - l.94: `lseg(head, n, i) &*& lseg(n, 0, count - i)`. This names the precondition ghost `count`.
  - ll.139-143: a segment, the open node's raw fields and the suffix. It names the binder `?count1` inside the invariant and the precondition ghost `count0`.
- **The loop condition dereferences the node** (`while (n->next != 0)`, l.138).
- **`free(other)` while its nodes live on** (l.133).
- **Wildcards:** `open lseg(0, 0, _)` (101, 149) and `open nodes(_, _)` (192).
- No `list<int>` and no fixpoint. The `count` arithmetic is mathematical, since the file runs under `-disable_overflow_check`.
- **Library counterpart:** a generic `lseg<T>` in `VF/bin/lseg.gh`. The earlier survey found no `lseg_add` lemma there [read: WT/internal/pending/m4.5f3/planning/verifast.md:63].

### 1.4 The `bin/list.gh` declarations that correspond to what the ports and string specs use [read: VF/bin/list.gh:19-202, 266-275]

```c
inductive list<t> = nil | cons(t, list<t>);

fixpoint t head<t>(list<t> xs) {
    switch (xs) {
        case nil: return default_value<t>;
        case cons(x, xs0): return x;
    }
}

fixpoint list<t> tail<t>(list<t> xs) {
    switch (xs) {
        case nil: return nil;
        case cons(x, xs0): return xs0;
    }
}

fixpoint int length<t>(list<t> xs) {
    switch (xs) {
        case nil: return 0;
        case cons(x, xs0): return 1 + length(xs0);
    }
}

lemma_auto void length_nonnegative<t>(list<t> xs);
    requires true;
    ensures length(xs) >= 0;

fixpoint list<t> append<t>(list<t> xs, list<t> ys) {
    switch (xs) {
        case nil: return ys;
        case cons(x, xs0): return cons(x, append(xs0, ys));
    }
}

lemma_auto void append_nil<t>(list<t> xs);
    requires true;
    ensures append(xs, nil) == xs;

lemma void append_assoc<t>(list<t> xs, list<t> ys, list<t> zs);
    requires true;
    ensures append(append(xs, ys), zs) == append(xs, append(ys, zs));
    
lemma_auto(length(append<t>(xs, ys))) void length_append<t>(list<t> xs, list<t> ys);
  requires true;
  ensures length(append(xs, ys)) == length(xs) + length(ys);

fixpoint list<t> reverse<t>(list<t> xs) {
    switch (xs) {
        case nil: return nil;
        case cons(x, xs0): return append(reverse(xs0), cons(x, nil));
    }
}

lemma void reverse_append<t>(list<t> xs, list<t> ys);
    requires true;
    ensures reverse(append(xs, ys)) == append(reverse(ys), reverse(xs));

lemma_auto void reverse_reverse<t>(list<t> xs);
    requires true;
    ensures reverse(reverse(xs)) == xs;

fixpoint bool mem<t>(t x, list<t> xs) {
    switch (xs) {
        case nil: return false;
        case cons(x0, xs0): return x == x0 || mem(x, xs0);
    }
}

fixpoint t nth<t>(int n, list<t> xs) {
    switch (xs) {
        case nil: return default_value<t>;
        case cons(x, xs0): return n == 0 ? x : nth(n - 1, xs0);
    }
}

fixpoint list<t> take<t>(int n, list<t> xs) {
    switch (xs) {
        case nil: return nil;
        case cons(x, xs0): return n == 0 ? nil : cons(x, take(n - 1, xs0));
    }
}

lemma_auto void take_0<t>(list<t> xs);
    requires true;
    ensures take(0, xs) == nil;

lemma_auto(take(length(xs), xs)) void take_length<t>(list<t> xs);
    requires true;
    ensures take(length(xs), xs) == xs;

lemma_auto(length(take(n, xs))) void length_take<t>(int n, list<t> xs);
    requires 0 <= n && n <= length(xs);
    ensures length(take(n, xs)) == n;

fixpoint list<t> drop<t>(int n, list<t> xs) {
    switch (xs) {
        case nil: return nil;
        case cons(x, xs0): return n == 0 ? xs : drop(n - 1, xs0);
    }
}

lemma_auto void drop_0<t>(list<t> xs);
    requires true;
    ensures drop(0, xs) == xs;

lemma void drop_n_plus_one<t>(int n, list<t> xs);
    requires 0 <= n &*& n < length(xs);
    ensures drop(n, xs) == cons(nth(n, xs), drop(n + 1, xs));

lemma_auto(length(drop(n, xs))) void length_drop<t>(int n, list<t> xs);
    requires 0 <= n && n <= length(xs);
    ensures length(drop(n, xs)) == length(xs) - n;

lemma_auto(append(take(n, xs), drop(n, xs))) void append_take_drop_n<t>(list<t> xs, int n);
    requires 0<=n && n <= length(xs);
    ensures append(take(n, xs), drop(n, xs)) == xs;

fixpoint int index_of<t>(t x, list<t> xs) {
    switch (xs) {
        case nil: return 0;
        case cons(x0, xs0): return x0 == x ? 0 : 1 + index_of(x, xs0);
    }
}

lemma_auto(index_of(x, xs)) void mem_index_of<t>(t x, list<t> xs);
    requires mem(x, xs) == true;
    ensures 0 <= index_of(x, xs) && index_of(x, xs) < length(xs);

fixpoint bool all_eq<t>(list<t> xs, t x) {
    switch (xs) {
        case nil: return true;
        case cons(x0, xs0): return x0 == x && all_eq(xs0, x);
    }
}
```

**`list.gh` keeps lemma statements apart from their proofs.** It declares each lemma's statement with a `;` and no body. The proofs are in `VF/bin/list.c` (445 lines, e.g. `append_nil` at l.14-23 and `append_assoc` at l.25-33), with a `list.vfmanifest` [read: VF/bin/list.c:1-33; VF/bin/list.vfmanifest]. This is VeriFast's own form of "a lemma's statement separable from its proof", the design note at [read: WT/internal/notes/m4.5f.md:100-101].

---

## 2. How the sibling ports were done

The ports are under `WT/tests/memory/verifast/` [read: ls]:
- `cell.c` (100 lines, M4.5f1, record 0069)
- `stack.c` (114), `sum.c` (159), `popn.c` (172) (M4.5f2, record 0070)

**Which one to read:** `stack.c` has no loop. `sum.c` is the shortest port with a recursive predicate, a getter and a loop (`stack_dispose`). `popn.c` adds the only loop invariant with `cerastes_old_value` (`stack_popn`). Each file's header has an "Adaptation" paragraph that maps every VeriFast form.

### 2.1 How each VeriFast value parameter or binder became cerastes

All of this is from the ports' Adaptation comments [read: WT/tests/memory/verifast/stack.c:6; sum.c:6; popn.c:6; cell.c:6].

| VeriFast | cerastes port |
|---|---|
| `predicate nodes(struct node *node, int count)` | `CERASTES_PREDICATE bool nodes(struct node *n)` (one pointer, no value) plus the getter `CERASTES_PURE int nodes_count(n)` = `cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next))` with `CERASTES_DECREASES(nodes(n))` |
| `predicate stack(stack, int count)` | `stack(s)` plus the getter `stack_count(s)` = `cerastes_unfolding(stack(s), nodes_count(s->head))` |
| `predicate cell(c, int v) = c->x \|-> v &*& ...` | `cell(c)` = `cerastes_owns_block(c)`, getter `cell_value(c)` = `cerastes_unfolding(cell(c), c->x)` [read: cell.c:16-25] |
| `0 < count` (node case), `0 <= count` | the getters' `CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)`. The only value clause in a body is the overflow bound `nodes_count(n->next) < INT_MAX` (question 550) |
| `requires stack(stack, ?count)` … `ensures stack(stack, count + 1)` | `CERASTES_REQUIRES(stack(s) && stack_count(s) < INT_MAX)` … `CERASTES_ENSURES(stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) + 1)` |
| `?count` in a `requires`, used in an `ensures` | `cerastes_old_value(<getter>(p))` in the `ensures` |
| `stack(stack, count)` in an `ensures` (unchanged) | `stack(s) && stack_count(s) == cerastes_old_value(stack_count(s))` |
| `_` (`stack(stack, _)`, `nodes(n, _)`) | the bare instance (`stack(s)`, `nodes(n)`) |
| `requires stack(stack, 0)` | `stack(s) && stack_count(s) == 0` |
| `?v1`, `?v2` over two cells (swap) | `cell_value(c1) == cerastes_old_value(cell_value(c2))` and the converse [read: cell.c:69] |
| loop `invariant stack(stack, count - i) &*& i <= n` (`popn.c:105`) | `CERASTES_INVARIANT(stack(s) && i <= n && stack_count(s) == cerastes_old_value(stack_count(s)) - i)` (record 0070 items 9 and 10) |
| `invariant nodes(n, _)` | `CERASTES_INVARIANT(nodes(n))` plus `CERASTES_DECREASES(nodes_count(n))` |
| `open` / `close` | `CERASTES_UNFOLD(...)` / `CERASTES_FOLD(...)`. `close nodes(0, 0)` becomes `CERASTES_FOLD(nodes(NULL))` |

The record behind `cerastes_old_value`: it "stands in an ordinary function's `ensures`; `e` is a getter application or a direct form over bare parameters … It is the application's value in the entry state (`old(pg(args))`…)" [read: WT/internal/decisions/0069-predicates.md:156-160]. Record 0070 extended it to loop invariants [read: popn.c:6 item (12), "items 9 and 10"].

The macros as defined [read: WT/include/cerastes.h:55-65,148-152]:
- `CERASTES_REQUIRES(...)`, `CERASTES_ENSURES(...)`, `CERASTES_INVARIANT(...)`, `CERASTES_DECREASES(...)`, `CERASTES_CHECK(...)`, `CERASTES_FOLD(...)` and `CERASTES_UNFOLD(...)` expand to `[[cerastes::requires(...)]]` and so on.
- `CERASTES_PREDICATE` is `[[cerastes::predicate]] inline`, and `CERASTES_PURE` is `[[cerastes::pure]] inline`.
- `cerastes_old_value(e)` is `(*(__typeof__(e)*)cerastes_old_value_((e)))`.
- `cerastes_unfolding(P, e)` is `(cerastes_unfolding_(P), (e))` when verifying, and `(e)` otherwise.

Today's rejection of a value parameter:
- The pinned test is `WT/tests/memory/negative/pred_reject_two_parameters.c` (`// expect: rejected cerastes-predicate @ L13`, `CERASTES_PREDICATE bool cell_with(struct cell *c, int v)`) [read: that file:1-23].
- The encoder's messages: "it has several parameters (a value parameter or a second pointer: M4.5f3, question 548)" and "its parameter is not a pointer (a value parameter: M4.5f3, question 548)" [read: WT/src/backend/encode.cpp:9555,9590]. The same rule also appears at [read: WT/src/vir/check.cpp:1516; encode.cpp:10432,27534].

### 2.2 The full `sum.c` port [read: WT/tests/memory/verifast/sum.c:1-159]

```c
// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pre-registered from record 0070 items 1, 3 to 12 and the plan's section 5 Part E, before any run: verifies in both modes (the functions of VeriFast's tutorial_solutions/sum.c over `nodes(n)`, `stack(s)` and the getters `nodes_count` and `stack_count`; `stack_dispose`'s loop is Part D's predicate loop and `tests/memory/pred_loop_dispose.c` models it). UNSURE (not decided by the record, to settle at the first run): (a) `stack_is_empty`'s `ensures` `r == (stack_count(s) == 0)`: whether the reader takes an equality of a `bool` with a comparison over a getter application and whether Silicon proves it from the folded instance; (b) `nodes_get_sum`: the measure `nodes_count(n)` at the recursive call (item 12), the `fold` row of the value clause after the call, and the `long long` bound arithmetic through the getter's `ensures`; (c) `stack_get_sum`'s `r` that no clause reads
// Port of VeriFast's tutorial_solutions/sum.c (~/Documents/verifast at 0fb63506) to cerastes (record 0070, M4.5f2). VeriFast, from its source and its testsuite (not a run here): the tutorial's solution; `testsuite.mysh` line 445 verifies `sum.c` with `-disable_overflow_check` (the `int` sum overflows otherwise); audit E ran `~/Documents/verifast/bin/verifast` (dated 2026-10-07, its commit not determined) on copies of `sum.c` and `popn.c`: default options report "Potential arithmetic underflow. (Cannot prove INT_MIN <= (result + value).)" at (55,16-18) and `-disable_overflow_check` reports no error; the count is a ghost parameter of its two predicates (a mathematical integer, so `count + 1` and `count - 1` are not checked for overflow and `stack_push` needs no bound), `stack_pop` requires `0 < count`, and `stack_dispose` loops over `nodes(n, _)` and ends with `open nodes(0, _)`
// Adaptation: (1) `#include "stdlib.h"` is `<cerastes.h>`, `<limits.h>` and `<stdlib.h>` (vlibc's contracts). (2) The `/*@ ... @*/` block (lines 12 to 20): `predicate nodes(struct node *node, int count)` and `predicate stack(struct stack *stack, int count)` carry the count as a parameter, which cerastes's predicates cannot (question 548); they are the predicates `nodes(n)` and `stack(s)` and the getters `nodes_count(n)` and `stack_count(s)`, exactly as in `tests/memory/verifast/stack.c` (its Adaptation gives the reasons: the null guard of `nodes`, the value clause `nodes_count(n->next) < INT_MAX` of question 550, the getters' `ensures` `0 <= r && r <= INT_MAX`, the measure line of `nodes_count`, the prototype of `nodes`); the count clauses `0 < count` and `0 <= count` of VeriFast's predicates are the getters' `ensures`. (3) A parameter named like its predicate is renamed, since in C a parameter hides the predicate inside the contract (EDG error #109): `stack` and `node` are `s` and `n`, `nodes_get_sum`'s `nodes` is `n`, `create_stack`'s local `stack` is `s`. (4) The ghosts `?count` are `cerastes_old_value(stack_count(s))` (`cerastes_old_value(nodes_count(n))` in `nodes_get_sum`) in the `ensures`; `stack(stack, count)` there is `stack(s) && stack_count(s) == cerastes_old_value(stack_count(s))`, `count + 1` and `count - 1` are that value plus or minus one, `stack(stack, _)` is `stack(s)`, and `result` is `r`. (5) `//@ open` and `//@ close` are `CERASTES_UNFOLD` and `CERASTES_FOLD`, `close nodes(0, 0)` being `CERASTES_FOLD(nodes(NULL))` (the argument of a `fold` may be the null constant, P88 (c)); `open nodes(0, _)` after `stack_dispose`'s loop is `CERASTES_UNFOLD(nodes(n))` over the pointer `n`, which is null there. (6) `create_stack()` and `main()` are `(void)`, `malloc(...)` is converted by a C cast (C++ needs one), `stack == 0`, `n == 0` and `nodes != 0` are `== NULL` and `!= NULL`, `stack->head = 0` is `s->head = NULL` and `while (n != 0)` is `while (n != NULL)`, `if (...) { abort(); }` has its body on separate lines, and the `requires true;` and `ensures true;` clauses of `create_stack`, `stack_dispose` and `main` are absent. (7) `int nodes_get_sum` and `int stack_get_sum` return `long long` and `nodes_get_sum`'s `int result` is `long long result`, because cerastes checks `result += nodes->value` for overflow and an `int` sum of `int` values may overflow (VeriFast's `testsuite.mysh` gives `-disable_overflow_check` to every line of tutorial_solutions from 439 to 460 except overflow.c at 453); the `ensures` of `nodes_get_sum` states the bound `(long long)INT_MIN * nodes_count(n) <= r && r <= (long long)INT_MAX * nodes_count(n)` that makes the `+=` provable (the count is at most `INT_MAX`, so the product fits a `long long`); `stack_get_sum`'s `result` is `long long` too (`long long result = nodes_get_sum(head);`) and its `ensures` states no bound on `r`, as VeriFast's states none. (8) `nodes_get_sum` gains `CERASTES_DECREASES(nodes_count(n))` (a recursion has a measure; record 0070 item 12), and its recursive call's argument `nodes->next` goes through a local `next` (an argument that is not a variable is refused); `stack_get_sum`'s `stack->head` goes through a local `head` for the same reason. (9) `stack_is_empty`: `bool result = stack->head == 0;` is `bool result = head == NULL;` over the local `head`: with `stack->head` the local would be read only by annotations, which expand to nothing natively, and `-Wall -Wextra -Werror` refuses an unused variable (`(void)head;` is no use in C++20, EDG #550-D); `result == (count == 0)` is `r == (stack_count(s) == 0)`. (10) `stack_push` gains `stack_count(s) < INT_MAX` in its `requires`, since the `fold` of `nodes(n)` must prove its value clause (VeriFast's `count + 1` is a mathematical integer). (11) `stack_dispose`: `//@ invariant nodes(n, _);` is `CERASTES_INVARIANT(nodes(n))` (an instance in a loop invariant, item 10; the macro stands before the `while`, as in `tests/memory/pred_loop_dispose.c`) and the loop gains `CERASTES_DECREASES(nodes_count(n))` (every loop has a measure; a getter application over an instance of the invariant is a measure, item 12).
// Left out: nothing of the program; `stack(stack, count)`'s `0 <= count` and `nodes`'s `0 < count` are the getters' `ensures` (`0 <= r` and the value clause), and the ghost `_` counts are not stated.
// Line map (this file : VeriFast's):  9 : 1   13 : 3   14 : 4   15 : 5   16 : 6   18 : 8   19 : 9   20 : 10   22 : 14   24 : 14   25 : 14   26 : 15   27 : 14   28 : 14   29 : 15   30 : 15   32 : 14   33 : 15   34 : 15   35 : 15   37 : 17   38 : 18   39 : 18   40 : 18   42 : 17   43 : 17   44 : 18   45 : 18   46 : 18   47 : 18   49 : 22   50 : 24   51 : 25   52 : 26   53 : 27   54 : 27   55 : 27   56 : 28   57 : 29   58 : 30   59 : 31   60 : 32   62 : 34   63 : 35   64 : 36   65 : 37   66 : 38   67 : 39   68 : 40   69 : 41   70 : 42   71 : 43   72 : 44   73 : 45   75 : 47   76 : 48   77 : 49   78 : 49   80 : 50   81 : 51   82 : 52   83 : 53   85 : 54   86 : 55   87 : 56   88 : 57   89 : 58   90 : 59   92 : 61   93 : 62   94 : 63   95 : 64   96 : 65   98 : 66   99 : 67   100 : 68   101 : 69   103 : 71   104 : 72   105 : 73   106 : 74   107 : 75   108 : 76   109 : 77   110 : 77   111 : 77   112 : 78   113 : 79   114 : 80   115 : 81   116 : 82   117 : 83   119 : 85   120 : 86   121 : 87   122 : 88   123 : 89   124 : 90   125 : 91   126 : 92   127 : 93   128 : 94   129 : 95   130 : 96   131 : 97   133 : 99   134 : 100   135 : 102   136 : 103   137 : 104   138 : 106   140 : 105   141 : 108   142 : 109   143 : 110   144 : 111   145 : 112   146 : 113   147 : 114   148 : 115   150 : 117   151 : 120   152 : 121   153 : 122   154 : 123   155 : 124   156 : 125   157 : 126   158 : 127   159 : 128   (lines of this file with no VeriFast line: 10 (`#include <limits.h>`), 11 (`#include <stdlib.h>`), 79 (`CERASTES_DECREASES(nodes_count(n))`), 84 (`struct node *next = n->next;`), 97 (`struct node *head = s->head;`), 139 (`CERASTES_DECREASES(nodes_count(n))`))   (no counterpart: 2, 7, 11 to 13, 16, 19 to 21, 23, 33, 46, 60, 70, 84, 98, 101, 107, 116, 118, 119: blank lines, the `{` of a loop body (on its `while` line here), the `/*@ ... @*/` block replaced by the predicates and getters, and the `requires true;` / `ensures true;` clauses)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct stack {
  struct node *head;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

CERASTES_PREDICATE bool stack(struct stack *s)
{
  return cerastes_owns_block(s) && nodes(s->head);
}

CERASTES_PURE int stack_count(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
{
  return cerastes_unfolding(stack(s), nodes_count(s->head));
}

struct stack *create_stack(void)
    CERASTES_ENSURES(r, stack(r) && stack_count(r) == 0)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(stack(s));
  return s;
}

bool stack_is_empty(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(r, stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) && r == (stack_count(s) == 0))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  CERASTES_UNFOLD(nodes(head));
  bool result = head == NULL;
  CERASTES_FOLD(nodes(head));
  CERASTES_FOLD(stack(s));
  return result;
}

long long nodes_get_sum(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(n) && nodes_count(n) == cerastes_old_value(nodes_count(n)) &&
                        (long long)INT_MIN * nodes_count(n) <= r && r <= (long long)INT_MAX * nodes_count(n))
    CERASTES_DECREASES(nodes_count(n))
{
  long long result = 0;
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    result = nodes_get_sum(next);
    result += n->value;
  }
  CERASTES_FOLD(nodes(n));
  return result;
}

long long stack_get_sum(struct stack *s)
    CERASTES_REQUIRES(stack(s))
    CERASTES_ENSURES(r, stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)))
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  long long result = nodes_get_sum(head);
  CERASTES_FOLD(stack(s));
  return result;
}

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(stack(s) && stack_count(s) < INT_MAX)
    CERASTES_ENSURES(stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) + 1)
{
  CERASTES_UNFOLD(stack(s));
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  n->value = value;
  s->head = n;
  CERASTES_FOLD(nodes(n));
  CERASTES_FOLD(stack(s));
}

int stack_pop(struct stack *s)
    CERASTES_REQUIRES(stack(s) && 0 < stack_count(s))
    CERASTES_ENSURES(r, stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) - 1)
{
  CERASTES_UNFOLD(stack(s));
  struct node *head = s->head;
  CERASTES_UNFOLD(nodes(head));
  int result = head->value;
  s->head = head->next;
  free(head);
  CERASTES_FOLD(stack(s));
  return result;
}

void stack_dispose(struct stack *s)
    CERASTES_REQUIRES(stack(s))
{
  CERASTES_UNFOLD(stack(s));
  struct node *n = s->head;
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(nodes(n));
  free(s);
}

int main(void)
{
  struct stack *s = create_stack();
  stack_push(s, 10);
  stack_push(s, 20);
  stack_pop(s);
  stack_pop(s);
  stack_dispose(s);
  return 0;
}
```

The one loop invariant in the ports that carries an entry value is `popn.c`'s `stack_popn` [read: WT/tests/memory/verifast/popn.c:133-144]:

```c
void stack_popn(struct stack *s, int n)
    CERASTES_REQUIRES(stack(s) && 0 <= n && n <= stack_count(s))
    CERASTES_ENSURES(stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) - n)
{
  int i = 0;
  CERASTES_INVARIANT(stack(s) && i <= n && stack_count(s) == cerastes_old_value(stack_count(s)) - i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    stack_pop(s);
    i++;
  }
}
```

`cell.c` uses the same pattern without recursion [read: WT/tests/memory/verifast/cell.c:16-25]:

```c
CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int cell_value(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
}
```

---

## 3. M4.6's string originals and the contracts they need

**Paths:**
- `/home/mborland/Documents/verifast/tutorial_solutions/strlen.c` (25 lines)
- `/home/mborland/Documents/verifast/tutorial_solutions/memcpy.c` (42)
- `/home/mborland/Documents/verifast/tutorial_solutions/memcmp.c` (22)

There is also an unrelated `VF/examples/crypto_ccs/crypto_ccs/crypto/memcmp.c` [read: find]. The testsuite runs `memcpy.c` and `memcmp.c` without `-disable_overflow_check`, and `strlen.c` with it [read: VF/testsuite.mysh:475-477]. The cerastes table names these three as M4.6's [read: WT/internal/pending/m4-replan/d-port-sources.md:9].

### 3.1 `strlen.c` (full) [read: VF/tutorial_solutions/strlen.c:1-25]

```c
int strlen(char *s)
    //@ requires [?f]string(s, ?cs);
    //@ ensures [f]string(s, cs) &*& result == length(cs);
{
    int i = 0;
    for (;; i++)
        //@ requires [f]string(s + i, ?cs1);
        //@ ensures [f]string(s + old_i, cs1) &*& i == old_i + length(cs1);
    {
        //@ open [f]string(s + i, cs1);
        if (s[i] == 0) {
            break;
        }
    }
    return i;
}

int main()
    //@ requires true;
    //@ ensures true;
{
    int n = strlen("Hello, world!");
    assert(n == 13);
    return 0;
}
```

### 3.2 `memcpy.c` (full) [read: VF/tutorial_solutions/memcpy.c:1-42]

```c
void memcpy(char *dest, char *src, int count)
    //@ requires chars_(dest, count, _) &*& [?f]chars(src, count, ?cs);
    //@ ensures chars(dest, count, cs) &*& [f]chars(src, count, cs);
{
    for (int i = 0; ; i++)
        //@ requires chars_(dest + i, count - i, _) &*& [f]chars(src + i, count - i, ?cs0);
        //@ ensures chars(dest + old_i, count - old_i, cs0) &*& [f]chars(src + old_i, count - old_i, cs0);
    {
        //@ open chars_(dest + i, _, _);
        //@ open chars(src + i, _, _);
        if (i == count) {
            break;
        }
        dest[i] = src[i];
    }
}

void memcpy1(char *dest, char *src, int count) // Identical but uses array slice syntax.
    //@ requires dest[0..count] |-> _ &*& [?f]src[0..count] |-> ?cs;
    //@ ensures dest[0..count] |-> cs &*& [f]src[0..count] |-> cs;
{
    for (int i = 0; ; i++)
        //@ requires dest[i..count] |-> _ &*& [f]src[i..count] |-> ?cs0;
        //@ ensures dest[old_i..count] |-> cs0 &*& [f]src[old_i..count] |-> cs0;
    {
        //@ open chars_(dest + i, _, _);
        //@ open chars(src + i, _, _);
        if (i == count) {
            break;
        }
        dest[i] = src[i];
    }
}

void test()
    //@ requires true;
    //@ ensures true;
{
    char buffer1[7] = "Hello!";
    char buffer2[7];
    memcpy(buffer2, buffer1, 7);
    assert(buffer2[5] == '!');
}
```

### 3.3 `memcmp.c` (full) [read: VF/tutorial_solutions/memcmp.c:1-22]

```c
int memcmp(char *p1, char *p2, int count)
    //@ requires [?f1]p1[0..count] |-> ?cs1 &*& [?f2]p2[0..count] |-> ?cs2;
    //@ ensures [f1]p1[0..count] |-> cs1 &*& [f2]p2[0..count] |-> cs2 &*& (result == 0) == (cs1 == cs2);
{
    int result = 0;
    for (int i = 0; ; i++)
        //@ requires [f1]p1[i..count] |-> ?xs1 &*& [f2]p2[i..count] |-> ?xs2 &*& result == 0;
        //@ ensures [f1]p1[old_i..count] |-> xs1 &*& [f2]p2[old_i..count] |-> xs2 &*& (result == 0) == (xs1 == xs2);
    {
        //@ open chars(p1 + i, _, _);
        //@ open chars(p2 + i, _, _);
        if (i == count) {
            break;
        }
        if (p1[i] < p2[i]) {
            result = -1; break;
        }
        if (p1[i] > p2[i]) {
            result = 1; break;
        }
    }
    return result;
}
```

### 3.4 The predicates these use, from `VF/bin/prelude.h` [read: VF/bin/prelude.h:351-361, 1013-1046 and the lemmas between]

```c
predicate chars_(char *array, int count; list<option<char> > cs) =
    count == 0 ?
        cs == nil
    :
        char_(array, ?c) &*& chars_(array + 1, count - 1, ?cs0) &*& cs == cons(c, cs0);

predicate chars(char *array, int count; list<char> cs) =
    count == 0 ?
        cs == nil
    :
        character(array, ?c) &*& chars(array + 1, count - 1, ?cs0) &*& cs == cons(c, cs0);

lemma_auto void chars_split(char *array, int offset);
   requires [?f]chars(array, ?n, ?cs) &*& 0 <= offset &*& offset <= n;
   ensures
       [f]chars(array, offset, take(offset, cs))
       &*& [f]chars(array + offset, n - offset, drop(offset, cs))
       &*& append(take(offset, cs), drop(offset, cs)) == cs;

lemma_auto void chars_join(char *array);
    requires [?f]chars(array, ?n, ?cs) &*& [f]chars(array + n, ?n0, ?cs0);
    ensures [f]chars(array, n + n0, append(cs, cs0));

lemma_auto void chars_inv();
    requires [?f]chars(?array, ?count, ?cs);
    ensures [f]chars(array, count, cs) &*& length(cs) == count;

predicate string(char *s; list<char> cs) =
    character(s, ?c) &*&
    c == 0 ?
        cs == nil
    :
        string(s + 1, ?cs0) &*& cs == cons(c, cs0);

lemma_auto void string_to_body_chars(char *s);
    requires [?f]string(s, ?cs);
    ensures [f]chars(s, length(cs), cs) &*& [f]character(s + length(cs), 0) &*& !mem('\0', cs);

lemma_auto void string_to_chars(char *s);
    requires [?f]string(s, ?cs);
    ensures [f]chars(s, length(cs) + 1, append(cs, cons('\0', nil))) &*& !mem('\0', cs) &*& index_of('\0', append(cs, cons(0, nil))) == length(cs);

lemma_auto void chars_separate_string(char *s);
    requires [?f]chars(s, ?n, ?cs) &*& mem('\0', cs) == true;
    ensures [f]string(s, take(index_of('\0', cs), cs)) &*& [f]chars(s + index_of('\0', cs) + 1, n - index_of('\0', cs) - 1, drop(index_of('\0', cs) + 1, cs));
```

The slice form `a[i..n] |-> cs` on `char` is sugar for `chars` [read: WT/internal/pending/m4.5f3/planning/verifast.md:80, which marks the equivalence as shown only by the `memcpy1` example].

### 3.5 VeriFast's library contracts for the four M4.6 functions [read: VF/bin/string.h:11-14, 35-48]

```c
void memcpy(void *array, void *array0, size_t count);
    //@ requires chars_(array, count, _) &*& [?f]chars(array0, count, ?cs0);
    //@ ensures chars(array, count, cs0) &*& [f]chars(array0, count, cs0);
    //@ terminates;

size_t strlen(char *string);
    //@ requires [?f]string(string, ?cs);
    //@ ensures [f]string(string, cs) &*& result == length(cs);
    //@ terminates;

int memcmp(char *array, char *array0, size_t count);
    //@ requires [?f]chars(array, ?n, ?cs) &*& [?f0]chars(array0, ?n0, ?cs0) &*& count <= n &*& count <= n0;
    //@ ensures [f]chars(array, n, cs) &*& [f0]chars(array0, n0, cs0) &*& (result == 0) == (take(count, cs) == take(count, cs0));
    //@ terminates;

int strcmp(char *s1, char *s2);
    //@ requires [?f1]string(s1, ?cs1) &*& [?f2]string(s2, ?cs2);
    //@ ensures [f1]string(s1, cs1) &*& [f2]string(s2, cs2) &*& (result == 0) == (cs1 == cs2);
    //@ terminates;
```

The same header also specifies:
- `strcpy` with `append(cs, {0})` (l.6-9)
- `memchr` and `strchr` with `mem` and `index_of` (l.50-67)
- `memset` with `all_eq` (l.69-72)
- `strdup` (l.74-77)

### 3.6 What a content specification needs, per function [inferred from the quotes above]

| Function | Ghost forms used | Sequence operations needed |
|---|---|---|
| `strlen` | a predicate with a sequence output `string(s; cs)`; a fraction `[?f]`; `?cs`; a loop `requires`/`ensures` with `old_i` (the start of this iteration, not the function's entry: [read: WT/internal/notes/consumer-audit-2026-12-04.md:40-41]); `s + i` only in specifications [read: same file:37-39] | `length(cs)`; the predicate's own `cons` (its body); implicitly `!mem('\0', cs)` (`string_to_body_chars`). The cerastes framing would need a notion of "where the terminator is", i.e. a ghost length [read: WT/internal/notes/references.md:252-253] |
| `memcpy` | `chars_(dest, count, _)` (uninitialized), `chars(src, count, ?cs)`; a loop spec over the suffix `[i..count)` with `?cs0`; each `open` peels one `cons` | sequence equality of `dest` and `src` contents (`cs`), `length == count` (`chars_inv`), the suffix as `drop(i, cs)`, and `take`/`drop`/`append` for split and join (`chars_split`/`chars_join`) |
| `memcmp` | two fractional slices `p1[0..count] \|-> ?cs1`; the loop spec over suffixes `?xs1`, `?xs2` | sequence equality `cs1 == cs2` (tutorial); the library form `take(count, cs) == take(count, cs0)` with `count <= n`; the loop needs `cons` decomposition (`xs == cons(h, t)`, `h == p1[i]`) |
| `strcmp` (vlibc, M4.6) | two `string`s | equality of the two content sequences |

**Mapping onto Viper's built-in `Seq[Int]`** [inferred]:
- `length` is `|s|`, `nth` is `s[i]`, `take`/`drop` are `s[..n]`/`s[n..]`, `append` is `++`, `cons(x, s)` is `Seq(x) ++ s`, `mem` is `x in s`, and `==` is extensional equality.
- `index_of` and `all_eq` have no built-in form. Each needs a recursive function or a quantifier.

**Two constraints from cerastes's own notes:**
- Pointer arithmetic in a `pure` body or its own contract stays rejected (M8). A string function for a contract is therefore "written with an index (`len_from(s, i)` reading `s[i]`), not with `s + 1`" [read: WT/internal/notes/m4.6.md:51-54].
- No test today has a `len_from`- or `strlen`-style pure function [read: grep of tests/].

### 3.7 vlibc: no current string contracts

`third_party/vlibc` has one header, `include/vlibc/stdlib.h`, and `src/` holds only `alloc_core.c`, `alloc_glue.h` and `alloc_glue_posix.c` [read: find]. A grep for `strlen|memcpy|memcmp|strcmp` in vlibc finds:
- `memcpy` calls inside `alloc_core.c` (l.173, 230, 420)
- `strcmp` in tests
- the CLAUDE.md plan [read: grep]

So no contract exists. vlibc's CLAUDE.md says:

> "Functions that can be written in C (`strlen`, `memcpy`, `memcmp`, `strcmp` and their neighbours) get verified implementations in `src/`, named `vlibc_strlen`, `vlibc_memcpy` and so on, with the standard names' contracts" [read: WT/third_party/vlibc/CLAUDE.md:143-146]

and "M4.6: `<string.h>`'s contracts, and `vlibc_strlen`, `vlibc_memcpy`, `vlibc_memcmp`, `vlibc_strcmp`" [read: same file:190].

For style, the contracts that do exist (`stdlib.h`) look like this [read: WT/third_party/vlibc/include/vlibc/stdlib.h:45,51]:

```c
void* malloc(size_t __size) CERASTES_REF_TO_UNINIT CERASTES_ENSURES(__r, __r == NULL || cerastes_owns_block(__r, __size));
void free(void* __ptr CERASTES_REF_TO_UNINIT) CERASTES_REQUIRES(__ptr == NULL || cerastes_owns_block(__ptr));
```

Other M4.6 facts that bear on these contracts:
- `memcpy` has `restrict` parameters, and every `restrict` parameter is rejected (question 332) [read: WT/internal/notes/m4.6.md:18-19].
- A heap `char` buffer (`malloc(n)`) stays refused until M4.6 [read: WT/internal/notes/m4.6.md:39-40,76-79].

---

## 4. The exact sum today: a pure function plus an index, without sequences

Record 0062 gives `pure` functions their meaning as Viper functions, with applications in contracts, invariants and checks: "M4's acceptance asks for the exact array sum 'by a recursive `pure` function' (question 227)" [read: WT/internal/decisions/0062-pure-functions.md:95-96]. Item 1 lists "the exact sum with its loop … the tutorial section 'The exact sum'" [read: same file:110-112].

Silicon's spike S46 (d) found that the loop verifies "unaided" [read: same file:485].

`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5/tests/memory/pure_sum.c` (full) [read: lines 1-29]:

```c
// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0062 items 6, 7 and 9 (S46 (d)): the exact sum. sum_to is a recursive pure function over reads_range with a bound ensures and decreases(n); the loop's invariant applies it at i, unaided (no written step), and the return's postcondition r == sum_to(a, n) follows at the loop's exit
// Pre-registered from record 0062 (Part D), before the code: verifies
#include <cerastes.h>

CERASTES_PURE long long sum_to(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1];
}

long long sum(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == sum_to(a, n))
{
  long long s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && s == sum_to(a, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    s = s + a[i];
    i = i + 1;
  }
  return s;
}
```

**The limit that is pinned as M4.5f3's to lift (lemmas).** `WT/tests/memory/negative/pure_check_unfold_limit.c` says:

> "// expect: error check @ L19 … the pinned false alarm: without the intermediate check, check(sum_to(a, 2) == a[0] + a[1]) is not proved (Silicon unfolds the function one step at a time); M4.5f3's lemmas lift it" [read: that file:1-4]

Its twin `pure_check_unfold_steps.c` shows the workaround, a written step `check(sum_to(a, 1) == a[0])`: "lemmas are M4.5f3's" [read: WT/tests/memory/pure_check_unfold_steps.c:4].

---

## 5. The port inventory rows, and the full consumer list

**The inventory itself is gone.** `internal/notes/m4.5.md` contains no rows. Line 14 reads:

> "The VeriFast port inventory was `build/m4.5a/ports.md` in M4.5a's worktree (gitignored, and gone with it); its conclusions are below per session." [read: WT/internal/notes/m4.5.md:14-20]

The only file-level conclusions kept there are about `malloc_block.c`, `insertion_sort.c`, the `-disable_overflow_check` count and `functions.c`.

What took its place:

**(a) `plan.md`'s row** [read: WT/plan.md:216]:

> "| **M4.5f3 Lemmas and ghost sequences** | lemma functions and ghost sequences for content specifications (M4.6's string contracts); ports `reverse.c`, `sum_full.c`, `push_all.c`, which need a predicate's value parameter and a list segment (`lseg(first, last, count)`): its planning applies the consumer rule; its record decides how much is in M4 (a lemma's statement kept separable from its proof: `internal/notes/references.md`) |"

M4.6's row needs M4.5f3 [read: WT/plan.md:217; WT/internal/notes/m4.6.md:48]. The consumer rule is at [read: WT/plan.md:173-177].

**(b) The sources table** [read: WT/internal/pending/m4-replan/d-port-sources.md:8-9]:

> "| M4.5f3 | `tutorial_solutions/reverse.c` (169), `sum_full.c` (140; an inductive type and fixpoints), `push_all.c` (206) |"
> "| M4.6 | `tutorial_solutions/strlen.c` (25), `memcpy.c` (42), `memcmp.c` (22): index loops over `char`; `s + i` appears only in their specifications |"

**(c) M4.5f3's block in `m4.5f.md`** [read: WT/internal/notes/m4.5f.md:81-90]:

> "**Sent here by M4.5f2's plan (§1; rejected at the predicate, tag `predicate`):** a value parameter or a second pointer parameter of a predicate. The ports need both: `nodes(node, values)` and `stack(stack, values)` over ghost sequences (`reverse.c:30`, `sum_full.c:30`), and the list segment `lseg(first, last, count)` with its inductive lemmas (`push_all.c:36-117`: `nodes_to_lseg_lemma`, `lseg_add_lemma`, `lseg_append_lemma`). … **What M4.5f2 leaves it:** instances, getter applications and `cerastes_old_value` in loop invariants (record 0070 items 9 and 10: `reverse.c:132`'s two lists in one invariant are two instances over two locals); the predicate loop's rule that every outside pointer the loop uses is an invariant instance's argument (item 11)."

**(d) The consumer audit** [read: WT/internal/notes/consumer-audit-2026-12-04.md:24-25, 37-46, 106, 255-263]:
- M4.5f3 ports `reverse.c`, `sum_full.c`, `push_all.c`; M4.6 ports `strlen.c`, `memcpy.c`, `memcmp.c`.
- "The other ports refer to a **precondition ghost** inside a loop invariant: `popn.c:105` …; `push_all.c:94` `count - i` and `:142` `count0 - count1 - 1`, bound at `:84` and `:125`; `reverse.c:132` `ints_reverse(values) == …`, bound at `:123`."
- Note 3: "So M4.5f2 (popn) and M4.5f3 (reverse, push_all) must design a binding."
- Its line numbers for `push_all.c` (`:84`, `:94`, `:125`, `:142`) differ by up to 10 from the file as read (the binder is at :84 and :125, the invariants at :94 and :139-142). It cites `:36-117` for `lseg` and its lemmas. Minor drift [inferred from my read].

**Every consumer that a note, record or pinned test sends to M4.5f3 for sequences, lemmas, value parameters, `lseg`/segments or measures:**

| # | Consumer | What it needs | Evidence |
|---|---|---|---|
| 1 | port `reverse.c` | sequence value parameter, `?` binders, fixpoints `ints_append`/`ints_reverse`/`head`/`tail`, 2 pure lemmas, an invariant with 2 instances plus a binder plus `old` ghost, content asserts in `main` | §1.1; m4.5f.md:83,89 |
| 2 | port `sum_full.c` | sequence value parameter, fixpoint `ints_sum`, content asserts in `main` | §1.2; d-port-sources.md:8 |
| 3 | port `push_all.c` | `int` value parameter, `lseg` (second pointer parameter), 4 spatial recursive lemmas, binders in invariants | §1.3; m4.5f.md:83-84 |
| 4 | M4.6's string contracts (`strlen`, `memcpy`, `memcmp`, `strcmp`; ports `strlen.c`, `memcpy.c`, `memcmp.c`) | content sequences; unknown-length string (wands first, else quantified permissions with a length) | m4.5f.md:58-59, 67-71; m4.6.md:31-32, 67-75; plan.md:216 |
| 5 | a range in a predicate body (`owns_range` in a body; VeriFast's `a[0..n] \|-> ?vs`), if M4.6's strings need it; also a string payload in a node | a liveness amount as an instance parameter | m4.5f.md:102-106; m4.6.md:55-56, 59-65; m8.md:363-366; pin `tests/memory/negative/pred_reject_body_range.c:4` |
| 6 | a walk that keeps its list or tree in a loop (`leak` at the back edge) | wands (owner) or segments | m4.5f.md:34-36, 107-111; record 0071:254; m8.md:479; pin `tests/memory/negative/own_list_loop_walk_keeps.c:4` |
| 7 | D5: a loop body that writes a node and refolds (`termination`) | another measure (ghost size or wand) | m4.5f.md:39-40, 107-111; record 0071:257; pin `own_list_limit_loop_write_refold.c:4` |
| 8 | a recursive call on a subtree written or borrowed before it (`termination`) | a measure that survives a change of hands | m4.5f.md:26-31, 36-37; pin `own_tree_rec_limit_borrow_then_recurse.c:4`; record 0073:239 |
| 9 | a call into a recursion cycle from a loop (`termination`) | same | m4.5f.md:38-39, 112-116; pin `own_nodes_limit_loop_calls_cycle.c:4`; record 0073:245 |
| 10 | the unmapped Silicon error at an instance measure (exit 3) | a row at the `decreases` clause | m4.5f.md:43-54; record 0073:310 |
| 11 | the pinned `sum_to` unfold-step false alarm | lemmas | `pure_check_unfold_limit.c:4`, `pure_check_unfold_steps.c:4` |
| 12 | permutation proofs for the sorts (sortedness only today) | ghost sequences | `tests/memory/quicksort_array.c:4` ("VeriFast's quicksort.c also proves the permutation, which needs ghost sequences, M4.5f3"); `tests/long/memory/merge_sort_array.c:4`; `tests/long/memory/insertion_sort_array.c:4` |
| 13 | array values: a structure value with more than 7 array elements by value, and contract reads of `t.v[1].y` / `f().v[i]` / `v.m[i][j]` of values | "array values as ghost sequences" | record 0063:111 ("M4.5f3 (questions 295 and 309: array values as ghost sequences)"); record 0064:338,846,853,895-919; m4.5f.md:92-99; `src/vir/check.cpp:2613,6893`; `src/backend/encode.cpp:639,1735,1744,2368,23608,29566,29604`; pins `matrix_value_limit_eight.c`, `matrix_value_reject_reads.c`, `array_rows_struct_elem_value_limit.c`, `struct_array_reject_limit.c`, `struct_array_reject_result_decay.c`, `struct_member_array_struct_reject_forms.c` |
| 14 | a lemma's statement separable from its proof | a design note, not a consumer | m4.5f.md:100-101; questions.md:1861-1865 |
| 15 | ghost values in C++ syntax: sequences, value parameters, `?vs` binders; R7 spec-only entities; EDG fork work allowed | design survey | m4.5f.md:71-73; questions.md:1866-1873; `internal/upstream/attribute-registration.md` App. A rows at l.872, 878, 884, 888, 890, 891, 899, 900, 905 |

All 19 test files that name M4.5f3 [read: `grep -rln M4.5f3 tests/`]:
- `tests/long/memory/insertion_sort_array.c`
- `tests/long/memory/merge_sort_array.c`
- `tests/memory/negative/array_rows_struct_elem_value_limit.c`
- `tests/memory/negative/matrix_value_limit_eight.c`
- `tests/memory/negative/matrix_value_reject_reads.c`
- `tests/memory/negative/own_list_limit_loop_write_refold.c`
- `tests/memory/negative/own_list_loop_walk_keeps.c`
- `tests/memory/negative/own_nodes_limit_loop_calls_cycle.c`
- `tests/memory/negative/own_tree_rec_limit_borrow_then_recurse.c`
- `tests/memory/negative/pred_reject_body_range.c`
- `tests/memory/negative/pred_reject_predicate_forms.c`
- `tests/memory/negative/pred_reject_two_parameters.c`
- `tests/memory/negative/pure_check_unfold_limit.c`
- `tests/memory/negative/struct_array_reject_limit.c`
- `tests/memory/negative/struct_array_reject_result_decay.c`
- `tests/memory/negative/struct_member_array_struct_reject_forms.c`
- `tests/memory/pure_check_unfold_steps.c`
- `tests/memory/quicksort_array.c`
- `tests/memory/verifast/cell.c`

The user documentation also names M4.5f3 [read: WT/doc/modules/ROOT/pages/annotations.adoc:1074; memory.adoc:2728,2731,2742].

---

## 6. `internal/notes/m8.md` and `internal/notes/m4.8.md`: grep for lemma, sequence, ghost, value parameter, binder, lseg, wand

**Neither file contains "lemma", "lseg" or "wand"** [read: grep -i]. Most other hits are false matches: "unsequenced"/"Sequencer", "Consequences", "by-value parameter", and quantifier binders.

**`m8.md`:**

| Line | Matched | One-line summary |
|---|---|---|
| 41 | binder | quantifier: applications under a `forall` binder and `cerastes_forall` naming a function with a contract (questions 265, 266) go to M8 |
| 46 | binder | quantifier: question 259's narrowings (a read the binder does not index) go to M8 |
| 92, 114, 253 | "sequenced" | false hit (unsequenced modification and calls) |
| 140 | binder | Part F puts members under the quantifier binder |
| 145 | binder | `check.cpp` text "members and globals under a binder: M4.5e3's and M8's" |
| 230, 231 | binder | table rows: quantifier forms under a binder go to M8 (no port uses a quantifier) |
| 301 | binder | the tail of M4.5e2: quantifier forms including "under a binder a second index …" go to M8 |
| 371 | ghosts | an `owning`/`ref_to_uninit`/`must_init`/`not_invalidating`/`restrict` pointer as an instance's argument is rejected, M8 ("the owner ghosts `held_v` know nothing of a fold") |
| 388 | value parameter | the direct form `cerastes_unfolding(P(a), E)` whose value names a call, a variable or any parameter other than the instance pointer is M8 ("a value parameter would leave the synthesized getter without a bounding `requires`") |
| 405 | value parameter | "(A predicate's value parameter or second pointer parameter is M4.5f3's; an `owning` field that closes a cycle is M4.5f4's …)" |
| 462 | "by-value parameter" | false hit (a named object of a structure that holds a list is rejected, M8) |

Related lines in `m8.md` found by grepping for "M4.5f3" and "old_value":
- 366: "M4.5f3's record may take a range for M4.6's strings" (ranges in a predicate body otherwise M8).
- 414-415: "two null instances of one nullable predicate at one call or in one invariant (a false alarm at the strict `a != b` row)" is M8.
- 417-424: getters in a `check`, `cerastes_old_value` in a `requires`/`decreases`/pure contract, and an application in a measure's arithmetic are M8.
- 449-452: a getter application in an invariant not over an earlier instance of the same invariant, and `cerastes_old_value` over an assigned parameter, are M8.
- 479: "a loop that walks a list and keeps it reports `leak` at its back edge (segments: M4.5f3)".

**`m4.8.md`:**

| Line | Matched | One-line summary |
|---|---|---|
| 18, 20, 22, 84 | "sequenced"/"Sequencer" | false hits (unsequenced reporting and the Sequencer key) |
| 27 | ghosts | sixteen rows of audit A3's probe table are not tests, including "ghosts per cell, `cerastes_old` and `decreases`" (should-fix not taken) |
| 253 | "Consequences" | false hit |
| 255 | ghost | the false alarm of written atoms on moved pointers: "per-place liveness amounts at the loop head, or the share named by the parameter's ghost amount" (M4.8) |

Nothing in `m4.8.md` sends a sequence, lemma, value parameter or segment form to M4.5f3 or to M8 [read: grep].

---

## 7. Observations for the plan [inferred unless tagged]

1. **Two `nodes` instances in one invariant.** `reverse.c`'s invariant holds `nodes(m, ?values1)` and `nodes(n, ?values2)`. At entry `m == NULL`, and for an empty stack `n == NULL` too. Today "two null instances of one nullable predicate … in one invariant" is a listed M8 false alarm at the `a != b` row [read: WT/internal/notes/m8.md:414-415]. The port would meet it.
2. **`push_all.c` dereferences the node in its loop condition** (`n->next != 0`, l.138). For lists owned through fields, a node dereference in a loop condition is rejected as M8 [read: WT/internal/notes/m8.md:469]. Whether the same applies to a user predicate's loop is not stated in what I read.
3. **With Viper's built-in `Seq`, `reverse.c`'s two lemmas may not be needed.** `append_nil` and `append_assoc` follow from Viper's sequence axioms, and `list.gh` already makes `append_nil` automatic. The ports' only remaining lemmas would then be `push_all.c`'s spatial `lseg` lemmas, which the owner has replaced with wands [read: WT/internal/questions.md:1852-1860]. The remaining lemma consumers would be the `sum_to` unfold pin and any lemma M4.6's string proofs need. This is unverified: whether Silicon proves `rev(cons(v, t)) ++ vs1 == rev(t) ++ (Seq(v) ++ vs1)` without help is what a spike would show.
4. **Getters can carry part of `sum_full.c`, but not all of it.** A `nodes_sum` getter in the style of `nodes_count` could carry `ints_sum`. A head getter could carry `ints_head`. But `main`'s `result2 == 10` after two pops (both `reverse.c:167` and `sum_full.c:138`) needs the whole sequence. So the asserts in `main` are what force real sequences in these ports.
