# Re-read S2 (question 823, `refs/tmp/m4.7-s6-c823`): FAIL

**Verdict: FAIL.** 823 closes Audit S's B1, and I could not break the whole-object case. The **leaf case** (821's half of the same function, `output_listed`) still lists an output it does not cover. When the output is a *member place* (`owns(r->in)`), a wrong program verifies.
- It is not a regression: the Viper for `b3`, `b4` and `b5` is byte-identical on `frozen/base`, `s2` and `s3` [R].
- The fix is small, refuses more, and changes no existing accepted program [R, scan below].

Audited with `frozen/s3` (sha facc6254…), 03:25Z to 03:37Z. [R] = run or read by me; [I] = inferred. I cannot write in `$W`, so this text is the whole report. Probes are in `/tmp/claude-1000/s/623121422651/scratchpad/s2/` (copy it if you want it).

## Blocking

### B1. The leaf case at a member place: the cover can never be true
Code: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6/s3-wt/src/vir/vir.cpp:4110-4142`, `case Cover::Leaf` at 4127. It checks the leaf types, but not that the output is the result itself (`k.path` empty).

**Form 1, no array** (`b4/this.c`):
```c
#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
struct box { int in; };
struct box *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->in));
struct pair *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct pair s;
    return &s;
}
int use(void)
{
    struct box *p = get();
    struct pair *q = where();
    int *a = &q->b;
    int *b = &p->in;
    *a = 3;
    *b = 5;
    CERASTES_CHECK(*a == 3);
    return *a;
}
```
`b4/other.c`:
```c
#include <stdio.h>
struct pair { int a; int b; };
struct box { int in; };
struct pair *where(void);
int use(void);
struct box *get(void) { struct pair *o = where(); void *v = &o->b; return v; }
int main(void) { int v = use(); printf("use() = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
```

**Form 2, an array member** (`b3`): as form 1 with `struct box { int in[2]; };` and `int *b = &p->in[1];`. The other file is only `struct box *get(void) { void *p = where(); return p; }`, item 19's own text.

**Results**
- [R] cerastes: both `verified`, rc 0, in C23 and in C++20 (`b8`, `b9`).
- [R] Binaries: `use() = 5`, no diagnostic with `-Wall -Wextra`, gcc-16 and clang-21 at -O0, -O2 and -O3.
- [R] These also verify, and their binaries contradict them:
  - `b5`: form 1 through a function type (`fnptr_ext`).
  - `b7`: `struct box { int k; struct { int in; } w; }`, where the other file returns `where()` itself.
  - `b13`: `reads(r->in)` with a check of `a != b`.
- [R] Control `b6`: the same program with `int *get(void)` and `owns(*r)` fails its `check`, as it should.

**Why**
- [R, emitted Viper] The cover is `loc(member(res, 0), 0) == loc(member(loc(GB_s, 0), k), 0)`.
- [I, from the axiom] `member_inv` (`src/viper/prelude.cpp:220`) makes the parent and index of a member unique. For `k = 1` the equality is therefore false, and the permission is always given.
- [I] For the array, `len(member(res, 0)) == 2` contradicts the leaf's `len == 1`. `atom_pointee` turns the array type into `int`, so the type test does not see it.
- [I] The whole-object case is safe at a member place, because no axiom gives `GB_s` a parent or an index.

**Fix I would make**, in `output_listed`:
1. In the leaf case, also require `k.path.empty()`.
2. In both cases, refuse an output whose place is an array (`k.atom->a->type.pointee->is_array()`). Today a `static int s` beside `owns(r->in)` with `int in[2]` is accepted and verifies a false check (`c2` [R]). There the other file also breaks its contract, since it promises two `int`s, so I do not count it as a separate hole.

**What the fix flips:** nothing accepted today [R]. I scanned `s3/vpr` (15460 files) and `s3/st` (5179) for a method without a body whose cover has a member place: 0 hits. The scan finds all my probes that have one.

**Tests it needs:** must-fail pins for forms 1 and 2 and for the function type, plus an rc self-test case for each of the two conditions.

**Record item 19:** the sentence "With one type the address of the local and of each of its sub-objects is a leaf that the cover lists" holds only where the output is the result itself. `internal/encoding.md` and the comments at `vir.cpp:4129` and in `vir.h` say the same.

## Should fix
1. **The pages claim more than the code gives until B1 is fixed.**
   - `verifying.adoc:1719`: "unless cerastes can list every address of the local that the result could be, it rejects the local" is false for B1.
   - `memory.adoc:1779`: "Two outputs are accepted: a pointer to…" does not mention member places, which the code also accepts. With the fix, the leaf half becomes true as written.
2. **An accepted form has no test.** A whole-object output at a member place (`owns(r->in)` where the local has one address) is accepted. The scan finds no test or self-test case of it; only the refused two-leaf form is pinned. Pin `p01` (one-member structure) and `p02` (`static int`), or refuse the form too.

## Question 1: the attacks that failed
**Accepted, and the false `check` is reported** [R, Silicon]:
- one-leaf structure and `int` at a member place (`p01`, `p02`, `p03h`), and an array member of one element (`p03d`)
- a nested one-leaf local (`c3`) and a one-leaf local at a deeper place (`b12`)
- two locals of one type, and two calls of one getter
- enumeration, function-pointer, `__int128` and `unsigned char` leaves
- `reads`, `live`, `extern "C"` and a function type

**Refused** [R]:
- by rule (C): the inner structure's type, `char *` or `unsigned *` beside an `int`, and a pointer inside a structure returned by value
- as unsupported: base class, empty base or member, bit-field, union, virtual function, reference result, reference member, pointer to member, pointer to array, `owns(r[1])`, `live(&r->in)`

**Fails closed** [R]: a pointer swapped through `int **` (`p05`) gives a `permission` error, plus an internal check (rc 3).

**Not run by me:**
- `bool` and data-pointer locals: test-mutator-c's tests pass in `run-s3.log`.
- Over-aligned types: il-analyst-c's probes say refused.
- A scalar through a pointer one past it: I treat that as a broken contract [I].

## Question 2: nothing accepted before is lost [R]
- **Viper:** no file is gone against `t1`, `l1` or `s2`.
  - Against `s2`, only `static_local_ext_same_type_struct{,_value}.c` differ (4 programs, 8 files with maps); their source changed.
  - Against `t1`, the other differences are seven `pred_arg_*` tests whose sources also changed.
  - Against `l1`, only Part L's tests differ.
- **Self-test:** against `t1`, 0 common files differ and 3 cases are new. My run gives 5179 / 1590 and 0 problems, which matches `check.sh`'s two pins.
- **Rejections:** the only new rows from this commit are its own new tests.
- **By reading:** the change only adds a condition to `output_listed`, so it can only refuse more. No inhale, assume or axiom is added, and `lower.cpp` is untouched.
- **The 20 tests:** `run-s3.log` says 60 passed, 0 failed. I read the log and did not rerun them.

## Question 3: the messages
- All three wordings are true in the ten refusals I read. For B1's programs after the fix, the third one ("another address inside the local") will be chosen, and it is right.
- "May hand out" is acceptable. For a counter whose address nobody takes (`m5`) it is still only a guess by type, which is the known over-refusal 825.
- The way out works: form 1 with the variable at file scope and named in the contracts verifies (`w1` [R]). There a `get` that returns it breaks its contract.

## Question 4: the pages
The gap of question 824 is named in `verifying.adoc`, with a way out. `memory.adoc` reaches it only through its link. The overclaim is should-fix 1.

## Not done
- I built no fix and no mutant.
- I did not compare the rejection texts (`rejtexts`) for `s3`.
- No process of mine is left running.

