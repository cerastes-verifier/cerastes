# Spike report: zero-terminated strings of unknown length (M4.5f3 / M4.6 planning)

**Where the files are now:** the main fixtures are kept in `spikes/str/` (`pre.vpr`, the S1 predicate, walk, lemmas,
callers, `upcase` and `tail`; S2a's body, callee, callers and `upcase`; S2a+'s and S2b's callers; `runs.log` with every
run's verdict and time); the must-fail twins, the scale files and S3's three failing files were not kept (their results
are below). This report is M4.6's input (`internal/notes/m4.6.md`). The scratchpad path below is the planning session's.

Run 2026-12-10, 09:03 to about 09:40 New York time, on the Linux workstation. Pinned Silicon 1.1-SNAPSHOT (6b540aa4) and Z3 4.16.0 from `build/env.sh`. One Silicon process at a time, `timeout 300`, wall time measured by `run.sh` (the whole JVM run). All files are in `/tmp/claude-1000/s/110239650614/scratchpad/spikes/str/`, and every run is in `runs.log` there with its `.out`.

Plan mode was on in this session. These spikes ran on the coordinator's relayed owner approval ("Run them now"). Nothing in the repository was edited, built or committed. I called no advisor.

**Conventions.**
- Every `.vpr` here is hand-written in cerastes's emitted style.
- `pre.vpr` is the Block domain and its four tagged axioms, copied from cerastes's own output for `tests/memory/forall_search.c` (`ref_search.vpr`), with the fields renamed `v_char`/`d_char`. Char cells use the range -128..127, as stand-ins for M4.6's char cells.
- No file holds an `inhale`, an `assume` or a new axiom [ran: grep; each main file has exactly the domain's 4 axioms]. The only bodiless method is `alloc_arr_char`, cerastes's existing trusted allocation contract copied from `s45_c_search.vpr`.
- Predicate files run with `--exhaleMode=2`, as cerastes runs them.

## 0. Reference and memcpy

- [ran] `build/cerastes verify tests/memory/forall_copy_loop.c --keep-vpr=.../ref_copy.vpr`: **verified, 7.0 s**. This is the memcpy shape over a known n: `owns_range(dst, n)`, `reads_range(src, n)`, and `cerastes_forall(same_at, dst, src, n)` both as the invariant over `i` and in the `ensures`. Since `src` is read-only, `dst[i] == src[i]` in the post-state is `dst[i] == old(src[i])`. A copy loop needs no notion of unknown length and nothing new.
- [ran] `forall_search.c`: verified, 3.9 s. Its emitted rows are the template for S2.

## S1: recursive predicate plus magic wand. Works, including callers and writes.

### The Viper [ran: verbatim from `s1_pred2.vpr`, `s1h_walk_wandleak.vpr`]

```
predicate P_str(p: Ref) {
  (p != null) && (p == loc(block_of(p), offset_of(p))) && (0 <= offset_of(p)) && (offset_of(p) < len(block_of(p)))
  && acc(p.v_char) && acc(p.d_char) && p.d_char && ((-128) <= p.v_char) && (p.v_char <= 127)
  && ((p.v_char != 0) ==> acc(P_str(loc(block_of(p), offset_of(p) + 1))))
}
function pg_slen(p: Ref): Int
  requires acc(P_str(p), wildcard)
  ensures (0 <= result) && ((offset_of(p) + result) < len(block_of(p)))
  decreases P_str(p)
{
  unfolding acc(P_str(p), wildcard) in ((p.v_char == 0) ? 0 : (1 + pg_slen(loc(block_of(p), offset_of(p) + 1))))
}
// C: size_t strlen(const char *s) { const char *q = s; while (*q) q++; return q - s; }
method f_strlen_walk(p_s: Ref, amt: Perm) returns (res: Int)
  requires (none < amt) && (amt < write)
  requires (p_s != null) && (p_s == loc(block_of(p_s), offset_of(p_s))) && (0 <= offset_of(p_s)) && (offset_of(p_s) <= len(block_of(p_s)))
  requires acc(P_str(p_s), amt) && acc(lvloc(block_of(p_s)).lv, amt)
  requires len(block_of(p_s)) <= 9223372036854775807
  ensures acc(P_str(p_s), amt) && acc(lvloc(block_of(p_s)).lv, amt)
  ensures pg_slen(p_s) == old(pg_slen(p_s))
  ensures res == pg_slen(p_s)
  decreases
{
  var v_q: Ref
  var t_prev: Ref
  var g_c: Int
  var kl: Perm
  v_q := p_s
  g_c := 0
  kl := perm(lvloc(block_of(p_s)).lv)
  package acc(P_str(v_q), amt) --* (acc(P_str(p_s), amt) && (pg_slen(p_s) == g_c + old[lhs](pg_slen(v_q))))
  label lh_0
  while (unfolding acc(P_str(v_q), amt) in (v_q.v_char != 0))
    invariant acc(lvloc(block_of(p_s)).lv, kl)
    invariant (v_q != null) && (block_of(v_q) == block_of(p_s)) && (offset_of(p_s) <= offset_of(v_q)) && (v_q == loc(block_of(v_q), offset_of(v_q)))
    invariant acc(P_str(v_q), amt)
    invariant g_c == offset_of(v_q) - offset_of(p_s)
    invariant len(block_of(p_s)) <= 9223372036854775807
    invariant (offset_of(v_q) - offset_of(p_s)) + pg_slen(v_q) == old(pg_slen(p_s))
    invariant acc(P_str(v_q), amt) --* (acc(P_str(p_s), amt) && (pg_slen(p_s) == g_c + old[lhs](pg_slen(v_q))))
    decreases P_str(v_q)
  {
    unfold acc(P_str(v_q), amt)
    t_prev := v_q
    assert v_q != null
    assert (v_q != null) ==> (perm(lvloc(block_of(v_q)).lv) > none)
    assert !(((offset_of(v_q) + 1) < 0) || (len(block_of(v_q)) < (offset_of(v_q) + 1)))
    v_q := loc(block_of(v_q), offset_of(v_q) + 1)
    g_c := g_c + 1
    package acc(P_str(v_q), amt) --* (acc(P_str(p_s), amt) && (pg_slen(p_s) == g_c + old[lhs](pg_slen(v_q)))) {
      fold acc(P_str(t_prev), amt)
      apply acc(P_str(t_prev), amt) --* (acc(P_str(p_s), amt) && (pg_slen(p_s) == (g_c - 1) + old[lhs](pg_slen(t_prev))))
    }
  }
  apply acc(P_str(v_q), amt) --* (acc(P_str(p_s), amt) && (pg_slen(p_s) == g_c + old[lhs](pg_slen(v_q))))
  assert !(((offset_of(v_q) - offset_of(p_s)) < (-9223372036854775808)) || (9223372036854775807 < (offset_of(v_q) - offset_of(p_s))))
  res := offset_of(v_q) - offset_of(p_s)
  label l_end
  assert forperm a: Ref, b: Ref, c: Int [acc(P_str(a), amt) --* (acc(P_str(b), amt) && (pg_slen(b) == c + old[lhs](pg_slen(a))))] :: false
  assert forperm x: Ref [P_str(x)] :: (x == p_s)
}
```

**Permission amounts.** The predicate body holds write permission. A reader holds a fraction of the instance, `acc(P_str(s), amt)` with cerastes's `none < amt < write`, and Viper scales it. The getter takes `wildcard`, as cerastes's getters do. The block's liveness token `lv` stays outside the predicate: one token per block cannot be split across nodes.

### Verdicts

| file | what | verdict | time |
|---|---|---|---|
| s1a_walk (first try) | walk, no well-formedness `requires` outside the predicate | FAIL: "Loop invariant ... might not hold on entry. Assertion v_q != null might not hold." | 2.6 s |
| s1a_walk | walk, `requires` well-formedness row added | **verified** | 2.7 s |
| s1a_walk2 / s1h_walk_wandleak | as printed above (block-length bound, `q - s` overflow row, wand with ghost count `g_c`, both leak rows) | **verified** | 3.7 / 2.6 s |
| s1b_measure_slen | `decreases pg_slen(v_q)` instead of the instance measure | **verified** | 3.3 s |
| s1c_noinv | without the invariant `(q - s) + pg_slen(q) == old(pg_slen(s))` | FAIL: "Postcondition of f_strlen_walk might not hold. Assertion pg_slen(p_s) == old(pg_slen(p_s)) might not hold." | 3.8 s |
| s1d_index_lenbound | index form `while (s[n] != 0) n++` with an inserted ghost cursor `g_cur == loc(block_of(s), offset_of(s) + n)` | **verified** | 2.6 s |
| s1d_index_nocursor_fail | index form reading `s[n]` without the cursor | FAIL: "While statement might fail. There might be insufficient permission to access loc(block_of(p_s), offset_of(p_s) + v_n).v_char" | 2.6 s |
| s1d_index (and `_nolenbound_fail`) | no block-length bound | FAIL: "Assertion !(v_n + 1 < 0 \|\| 18446744073709551615 < v_n + 1) might not hold." and the `res <= SIZE_MAX` postcondition | 3.4 s |
| s1k_upcase | in-place write over an owned string (`if ('a' <= *s && *s <= 'z') *s -= 32; s++`), the same wand shape at full permission | **verified** | 2.6 s |
| s1j_tail | `strlen(s + 1)` from a function holding `P_str(s)` with `s[0] != 0`: inserted `unfold`, call, `fold` | **verified** | 2.6 s |

Must-fail twins, each failing where expected [ran]:
- `assert false` at the end: "Assertion false might not hold".
- `ensures res == pg_slen(p_s) + 1`: postcondition.
- The `fold` dropped from the package: "Applying wand might fail. There might be insufficient permission to access P_str(t_prev)".
- `decreases 5`: "Loop might not terminate. Termination measure might not decrease or might not be bounded."
- `decreases P_str(p_s)`: "insufficient permission to access P_str(p_s)".
- upcase storing 0 instead: "Packaging wand might fail. Assertion pg_slen(p_s) == g_c + old[lhs](pg_slen(v_q)) might not hold."

**Findings.**
1. The tutorial's wand loop works at a fraction (`amt`), with the `old[lhs]` value clause [ran].
2. The instance measure `decreases P_str(v_q)` holds across `package` [ran]. That settles the doubt in `references.md` §8 item 4 for this shape.
3. The value clause in the wand alone does not give `pg_slen(s) == old(pg_slen(s))`. The encoder must also emit the invariant `(q - s) + pg_slen(q) == old(pg_slen(s))` [ran: s1c].
4. **The wand leak row works, with one constraint** [ran].
   - Silver accepts `forperm` over the wand shape, but only with bare quantified arguments. `offset_of(a)` in the pattern is refused: "Quantified arguments can only be used directly (s1e_wand_leak.vpr@62.96--62.123)".
   - So the wand's value clause must use a ghost count variable (`g_c`), not `offset_of(q) - offset_of(s)`.
   - With that, the row fails on a wand that was packaged and never applied: s1e_wand_leak_d/_e "Assert might fail. Assertion (forperm a: Ref, b: Ref, c: Int [...] :: false) might not hold", and s1h_walk_noapply_fail.
   - It holds when the wand is applied (s1e_wand_noleak, s1h).
   - Silicon reports only the first failing assertion per path, so the wand row must come before the predicate row.
5. The index form needs an encoder-inserted ghost cursor. The cell `s[n]` sits n levels deep in the predicate [ran].
6. Writes through the walk work with no user invariant: each node's fold re-checks "non-zero implies a next node" locally [ran: s1k].

### Callers [ran: `s1_lemmas.vpr`, `s1f_caller_local.vpr`, `s1g_callers_sym_pass.vpr`]

Two verified lemma methods (ghost code, no inhale; 27 lines together, emitted once per program):

```
method l_range_to_str(B: Block, lo: Int, hi: Int, amt: Perm)   // hi = the zero's slot
  requires (none < amt) && (0 <= lo) && (lo <= hi) && (hi < len(B))
  requires forall k: Int :: { loc(B, k) } ((lo <= k) && (k <= hi)) ==> acc(loc(B, k).v_char, amt)
  requires forall k: Int :: { loc(B, k) } ((lo <= k) && (k <= hi)) ==> acc(loc(B, k).d_char, amt)
  requires forall k: Int :: { loc(B, k) } ((lo <= k) && (k <= hi)) ==> (loc(B, k).d_char && ((-128) <= loc(B, k).v_char) && (loc(B, k).v_char <= 127))
  requires loc(B, hi).v_char == 0
  requires forall k: Int :: { loc(B, k) } ((lo <= k) && (k < hi)) ==> (loc(B, k).v_char != 0)
  ensures acc(P_str(loc(B, lo)), amt) && (pg_slen(loc(B, lo)) == hi - lo)
  decreases hi - lo
{
  if (lo < hi) {
    l_range_to_str(B, lo + 1, hi, amt)
  }
  fold acc(P_str(loc(B, lo)), amt)
}
method l_str_to_range(B: Block, lo: Int, hi: Int, amt: Perm)
  requires (none < amt) && (0 <= lo) && (lo <= hi) && (hi < len(B))
  requires acc(P_str(loc(B, lo)), amt) && (pg_slen(loc(B, lo)) == hi - lo)
  ensures forall k: Int :: { loc(B, k) } ((lo <= k) && (k <= hi)) ==> acc(loc(B, k).v_char, amt)
  ensures forall k: Int :: { loc(B, k) } ((lo <= k) && (k <= hi)) ==> acc(loc(B, k).d_char, amt)
  decreases hi - lo
{
  unfold acc(P_str(loc(B, lo)), amt)
  if (lo < hi) {
    l_str_to_range(B, lo + 1, hi, amt)
  }
}
```

**Call site with a range** (a filled local `char buf[4] = "abc"`, or a range parameter whose zero slot `k` is known). Three inserted lines:

```
l1 := <S44's amount rule> / 2
l_range_to_str(block_of(v_buf), 0, 3, l1)
t_n := f_strlen_walk(v_buf, l1)
l_str_to_range(block_of(v_buf), 0, 3, l1)
```

The callers verified [ran]:
- (i) the local buffer, 4.4 s;
- (i') `strlen(buf + 1)` in a function holding `owns_range(buf, m)` with `buf[k] == 0` and no zero before k, 3.3 s together with (ii);
- (ii) `h(s)` holding `P_str(s)` that passes `amt / 2` directly.

After the round trip:
- the caller still knows `buf[1] == 98`;
- it holds write permission again and stores `buf[0] = 'x'`.

Both hold because the caller keeps `1 - amt` of every cell, so the values are framed without a value function [ran].

Twins [ran]:
- no zero in the buffer: "The precondition of method l_range_to_str might not hold. Assertion loc(block_of(v_buf), 3).v_char == 0 might not hold.";
- wrong length: "Assertion t_n == 4 might not hold";
- back-conversion dropped: "Assertion !(perm(loc(block_of(v_buf), 0).v_char) != write || ...) might not hold";
- vacuity: `assert false` fails;
- wrong symbolic result: postcondition fails;
- a zero outside the held range: "Contract might not be well-formed. There might be insufficient permission ...".

**The caller's burden.** The C user writes nothing. The encoder inserts the conversion pair at every call where the argument is covered by a range atom or array, plus an `unfold`/`fold` for a substring of a held string (s1j). It needs the zero's slot (`hi`) as a term: a constant for a literal, a contract fact for a range parameter. For a filled buffer whose zero slot is not a known term, it needs `fz` (below) as `hi` [inferred].

## S2a: quantified range plus a ghost length parameter. Works; the caller must supply the ghost.

The string atom over `p` and ghost `g_n` (verbatim; `requires` and `ensures` alike):

```
  requires (p_s != null) && (p_s == loc(block_of(p_s), offset_of(p_s))) && (0 <= offset_of(p_s)) && (offset_of(p_s) <= len(block_of(p_s)))
  requires (0 <= g_n) && ((offset_of(p_s) + g_n) < len(block_of(p_s)))
  requires forall k: Int :: { loc(block_of(p_s), k) } ((offset_of(p_s) <= k) && (k <= (offset_of(p_s) + g_n))) ==> acc(loc(block_of(p_s), k).v_char, amt)
  requires forall k: Int :: { loc(block_of(p_s), k) } ((offset_of(p_s) <= k) && (k <= (offset_of(p_s) + g_n))) ==> acc(loc(block_of(p_s), k).d_char, amt)
  requires forall k: Int :: { loc(block_of(p_s), k) } ((offset_of(p_s) <= k) && (k <= (offset_of(p_s) + g_n))) ==> loc(block_of(p_s), k).d_char
  requires forall k: Int :: { loc(block_of(p_s), k) } ((offset_of(p_s) <= k) && (k <= (offset_of(p_s) + g_n))) ==> (((-128) <= loc(block_of(p_s), k).v_char) && (loc(block_of(p_s), k).v_char <= 127))
  requires loc(block_of(p_s), offset_of(p_s) + g_n).v_char == 0
  requires forall k: Int :: { loc(block_of(p_s), k) } ((offset_of(p_s) <= k) && (k < (offset_of(p_s) + g_n))) ==> (loc(block_of(p_s), k).v_char != 0)
  requires acc(lvloc(block_of(p_s)).lv, amt)
```

**Bodies** [ran: `s2a_body.vpr`]. Both bodies are the existing search-loop rows, with the range `[off, off + g_n]` and no wand, lemma or ghost cursor:
- index form: `while (loc(block_of(v_s), offset_of(v_s) + v_n).v_char != 0)`, invariant `(0 <= v_n) && (v_n <= g_n)` plus the emitted permission, flag and value-frame invariants, `decreases g_n - v_n`;
- walk form: `offset_of(v_q) <= offset_of(p_s) + g_n` and `decreases (offset_of(p_s) + g_n) - offset_of(v_q)`.

Results:
- `ensures res == g_n` and the first-order `s[res] == 0 && forall k in [0, res): s[k] != 0` verify: s2a_callee **3.0 s**.
- Callers (s2a_all), **verified, 3.9 s**:
  - a local `"abc"` passes the constant `3`;
  - `strlen(buf + 1)` with a known zero slot passes `p_k - 1`;
  - a pass-through `h(s, g_n)` passes its own `g_n`;
  - the substring `tail(s)` passes `g_n - 1` (s2a_tail, 3.2 s).
- In-place `upcase` over the owned atom (s2a_upcase): **verified, 2.7 s**. It needed two invariants that the encoder does not generate today: `forall k in [q, s + g_n]: s[k] == old[lh_0](s[k])` (the unwritten suffix) and `forall k in [s, q): s[k] != 0` (a user would write it as a `cerastes_forall`).

Twins [ran]:
- caller passes 2 for `"abc"`: "The precondition of method f_strlen_walk might not hold. Assertion loc(block_of(v_buf), offset_of(v_buf) + 2).v_char == 0 might not hold.";
- passes 4: "Assertion offset_of(v_buf) + 4 < len(block_of(v_buf)) might not hold.";
- off-by-one `ensures`: fails, at the first-order row's well-formedness;
- vacuity fails;
- walk without the upper-bound invariant: "insufficient permission to access v_q.v_char";
- upcase storing 0: "Loop invariant (forall k ... v_char != 0) might not be preserved".

**What a caller passes as `g_n`**:
- a literal: its length, a constant;
- a filled buffer with a known zero slot: that slot minus the offset;
- a string received from its own caller: its own ghost (± the offset of a substring).
A C user would have to write it only where none of these is a term. S2a+ removes that case.

## S2a+: S2a with the ghost supplied by the encoder from a first-zero function. Works, with no user annotation.

```
function fz(B: Block, i: Int, hi: Int): Int
  requires (0 <= i) && (i < hi) && (hi <= len(B))
  requires forall k: Int :: { loc(B, k) } ((i <= k) && (k < hi)) ==> acc(loc(B, k).v_char, wildcard)
  requires exists k: Int :: { loc(B, k) } (i <= k) && (k < hi) && (loc(B, k).v_char == 0)
  ensures (i <= result) && (result < hi)
  ensures loc(B, result).v_char == 0
  ensures forall k: Int :: { loc(B, k) } ((i <= k) && (k < result)) ==> (loc(B, k).v_char != 0)
  decreases hi - i
{
  (loc(B, i).v_char == 0) ? i : fz(B, i + 1, hi)
}
```

The function verifies, including the existential step of its recursive call and its termination [ran]. Its arguments at a call site are the block, the argument's offset, and the end of the range the caller holds. The three calls in s2ap_all:

```
t_n := f_strlen_walk(v_buf, fz(block_of(v_buf), offset_of(v_buf), offset_of(v_buf) + 4) - offset_of(v_buf), l1)
t_n := f_strlen_idx(t_arg, fz(block_of(t_arg), offset_of(t_arg), offset_of(p_buf) + p_m) - offset_of(t_arg), l1)
res := f_strlen_walk(p_s, fz(block_of(p_s), offset_of(p_s), offset_of(p_s) + g_n + 1) - offset_of(p_s), amt / 2)
```

- All verified in **4.4 s** [ran].
- Twin, a buffer with no zero: "Precondition of function fz might not hold. Assertion (exists k: Int :: ... loc(block_of(v_buf), k).v_char == 0) might not hold." [ran]. That is the right error at the right call.
- Wrong `ensures` and vacuity twins fail [ran].
- `cerastes_strlen(s)` in a caller's C contract would denote the `fz` term it passed [inferred].

## S2b: range over the rest of the block, `slen` as a heap function. Body works; callers break.

The atom: well-formedness with `offset_of(p_s) < len(block_of(p_s))`, then the same four quantified rows over `[off, len(block_of(p_s)))`, then `exists k: Int :: { loc(block_of(p_s), k) } (offset_of(p_s) <= k) && (k < len(block_of(p_s))) && (loc(block_of(p_s), k).v_char == 0)`. The result is `ensures res == fz(block_of(p_s), offset_of(p_s), len(block_of(p_s))) - offset_of(p_s)`.

- Body, both forms, with the first-order `ensures`: **verified 3.7 s** [ran].
- Local caller and pass-through: **verified 4.4 s** [ran].
- **The failing case** [ran: s2b_sym_bounded_fail]. A function holding `owns_range(buf, m)` of a block that may be longer calls `strlen(buf + 1)`: "The precondition of method f_strlen_idx might not hold. There might be insufficient permission to access loc(block_of(t_arg), k).v_char".
- It verifies only if its own contract adds `offset_of(buf) + m == len(block_of(buf))` (s2b_sym_toend, 3.97 s). So every string-holding function would have to claim the whole tail of its block. A `reads_range(buf, n)` of a larger block can never call `strlen`.
- Twins: no zero (the `exists` precondition fails), wrong length, vacuity — all fail [ran].

## S3: wand over a quantified range. Does not work in this pin, and adds nothing.

Built on S2b's atom (the flag and type-range rows dropped for brevity): the loop holds only `R(q) = [off(q), len)` plus the wand `R(q) --* R(s)`, repackaged each iteration with `apply R(prev) --* R(s)` inside. Three forms [ran], each FAIL:
- **s3, value clause `old[lhs](fz(B, off(q), len))` in the wand.** "Precondition of function fz might not hold. There might be insufficient permission to access loc(block_of(p_s), k).v_char", at the inner `apply`'s `old[lhs]`. 4.7 s.
- **s3b, permissions-only wand, the value carried as the invariant `fz(B, off(q), len) == old(fz(B, off(s), len))`.**
  - The loop verifies, but after the final `apply` the values are lost: "Postcondition of f_strlen_walk might not hold. Assertion res == fz(block_of(p_s), offset_of(p_s), len(block_of(p_s))) - offset_of(p_s) might not hold." 44.6 s.
- **s3c, wand right side carrying `fz(s) == old(fz(s))`.** Even the first `package` (left side equal to the right side's permissions) fails: "Packaging wand might fail. Assertion fz(...) == old(fz(...)) might not hold". The loop then has no wand: "Magic wand instance not found".

S2b already splits and rejoins the range without any wand. S3 only adds a packaging step, and in this Silicon it loses the values [ran]. Not pursued further.

## Cross-cutting findings

1. **Block-length bound** [ran]. In any encoding, `strlen`'s `size_t` count (`n++` row and `res <= 18446744073709551615`) and the `q - s` overflow row cannot be proved without a bound on the block's length. The spikes add `requires len(block_of(p_s)) <= 9223372036854775807` (PTRDIFF_MAX). cerastes has no such fact today; S51's spikes used a precondition. It is a model-level question for M4.6, independent of the string encoding.
2. **Restated value rows in a read callee's `ensures` are the cost at concrete call sites.** Each file below has the `strlen` walk, the allocation contract and one caller, `char buf[N]` filled by N individual stores:

| caller with an N-char literal | N = 4 | N = 32 | N = 128 |
|---|---|---|---|
| S1 (lemmas + walk + caller) | 4.4 s | 12.3 s | **timeout (300 s)** |
| S2a, `ensures` restating flags, range, zero and non-zero rows | 3.0 s | 41.8 s | not run |
| S2a, `ensures` = permissions + `res == g_n` only | — | **10.8 s** | **timeout (300 s)** |
| S2a+ (`fz` argument), the same trimmed `ensures` (zero row kept) | 3.3 s | 15.2 s | not run |
| S2a+ with the full `ensures` (whole file, all callers) | 4.4 s | 145 s | not run |
| S2b (whole file; full `ensures`) | 4.4 s | **269 s** | not run |

   - Dropping those rows is sound: a read-only callee's `ensures` gets weaker, and the caller keeps `1 - amt` of every cell, so the values stay framed. The caller still proved `t_n == 31` and `buf[1] == 98` [ran].
   - My trimmed S2b attempt was invalid, not an encoding result: it removed the `exists` row that `fz` in its `ensures` needs, and failed after 255 s on well-formedness [ran].
   - Both encodings blow up at 128 individual stores [ran: S1 and trimmed S2a both hit the 300 s timeout]. The cost is the literal's initialization as 128 stores, which cerastes would emit differently (a static initializer with quantified facts) [inferred].
3. **Strings inside data structures** [inferred, not spiked]. S1's `P_str(field)` nests in a structure predicate as `P_nodes` does. S2a would need the ghost length stored per string pointer: a ghost field, which cerastes does not have, or the S2b tail, which is ruled out. The S1 lemmas above are a verified bridge between the two forms.

## Comparison

| | S1 predicate + wand | S2a range + ghost parameter | S2a+ (ghost from `fz`) | S2b rest of block | S3 wand over range |
|---|---|---|---|---|---|
| strlen body verifies (walk / index) | yes / yes with a ghost cursor [ran] | yes / yes [ran] | same as S2a | yes / yes [ran] | no, values lost [ran] |
| callers holding a range | yes, via 2 lemmas (27 lines, once) + 3 inserted lines per call [ran] | yes, the ghost is a term the encoder must find [ran] | yes, automatic: `fz` over the held range [ran] | only if the range reaches the block's end [ran] | n/a |
| callers holding a string | pass the instance; `unfold`/`fold` for `s + 1` [ran] | pass own ghost ± offset [ran] | same | yes [ran] | n/a |
| in-place writes | yes, no user invariant [ran] | yes, with 2 more invariants (suffix frame, prefix non-zero) [ran] | same as S2a | not run | n/a |
| C user writes | `string(s)` atom, `strlen(s)` names `pg_slen` | `string(s)`, `strlen(s)` names the ghost | same, nothing at calls | same as S2a | — |
| new encoder machinery | predicate, getter, `package`/`apply` per iteration (fixed shape), ghost count, ghost prev, ghost cursor for index loops, the value-frame invariant, wand leak row (bare arguments), 2 lemmas and their insertion, `unfold`/`fold` for substrings | 2 rows on a range atom, 1 Viper ghost parameter per string pointer, the ghost at each call; nothing else (existing range rows) | S2a + one function `fz` | rest-of-block atom + `exists` | wand + range |
| time (bodies) | 2.6 to 3.7 s | 3.0 s | 3.0 s | 3.7 s | 4.7 to 44.6 s, failing |
| time (32-char literal caller) | 12.3 s | 10.8 s (trimmed `ensures`) | 15.2 s (trimmed) | 269 s | — |
| risks | wands new to every record and lint rule; Silicon's wand history; random access `s[i]` needs a conversion first; the leak row needs bare arguments | strings inside structures need a ghost field; `fz` unrolls on concrete heaps; functions returning a string need a ghost result | `fz` cost on large concrete heaps (145 s with the full `ensures`) | over-claims the block; breaks bounded callers; slowest | does not verify |

## Recommendation

**Wands work for strings of unknown length** [ran]. S1 verifies:
- both loop forms;
- read-only and in-place writing callees;
- literal, range, substring and pass-through callers;
- the leak rows, and termination by an instance measure;
- every must-fail twin fails at the expected row.

So the owner's "try wands first" is answered: the wand route is viable.

Does it offer a benefit over the range route, given the extra machinery? For **parameters and locals** (what M4.6's `strlen`/`strcpy`/`strcmp`-style code needs), the evidence says no, and S2a with an encoder-supplied ghost (S2a+) is the better default:
- its bodies are cerastes's existing range-loop rows unchanged, plus two atom rows, with no wand, lemma or ghost cursor;
- random access `s[i]` works directly;
- callers need no conversion; the ghost is a constant, the caller's own ghost, or `fz` over the held range, all automatic;
- with the read callee's value rows trimmed, it matches S1's speed (10.8 s against 12.3 s at 32 chars) [ran].

S1's real advantages [ran for writes, inferred for structures]:
- in-place writing loops need no user invariant;
- a string nests naturally inside a structure predicate.

The second is the one question to settle before committing: if M4.6 must put `char *` strings inside owned structures, S2a needs ghost fields or the S1 predicate there. The S1 lemmas `l_range_to_str` / `l_str_to_range` verify and could bridge a structure's `P_str` to S2a's range at its boundary.

Reject S2b (fails bounded callers, 269 s at 32 chars) and S3 (does not verify) [ran].

Also for the plan, whichever encoding is chosen:
- add a block-length bound fact;
- emit no restated value rows in a read range callee's `ensures`;
- any wand shape must carry its counts as ghost variables, so the `forperm` leak row can match it.

## Not done

- S1 with `wildcard` instead of a fraction (expected: the caller cannot regain write permission) [inferred only].
- S1 and S2a for functions that return a pointer into the string (`strchr`): S2a needs a ghost result for the returned string's length [inferred]. Not built.
- Strings inside structure predicates (S1 nesting; S2a ghost field) [inferred only].
- A literal as cerastes would really emit it (static storage with a trusted initializer) instead of N stores. The 128-char cost above is of the stores.
- S2b's trimmed-`ensures` timing (the attempt was malformed; not rerun, as S2b is rejected anyway).
- S2a with its full `ensures`, S2a+ and S2b at 128 chars (the trimmed S2a and S1 already time out there).
- No mutation run; no `cerastes verify` of any S1/S2 shape (the encoder does not produce them); no `--moreJoins` variants (none were needed).
- `strcpy` with a destination of capacity `pg_slen(src) + 1` / `g_n + 1` [inferred: a range count from a getter or a ghost is legal Viper]. Not built.
