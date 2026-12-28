I built and ran nothing. `E` is `encode.cpp` on `m5b`; [I] marks inference. The `m5b-fork` worktree disappeared while I was reading (so did `m5b-lane` and `vlibc-more`), so I read the fork at 9a224d16f2 with `git show`. The plan does not depend on that worktree. I did use stderr redirects (`2>&1`, `2>/dev/null`), but wrote no file.

## Still open from the first read

**Blocking**
- **Resolved:** 2, 4, 5, 6.
- **1, partly:** clause (g) accepts any kind that "has a row". It must say "meets the condition its row states".
- **3, partly:** T-V exists, but filters out the constants that matter (New 6).

**Unsound**
- **Resolved:** 4 to 9. For 4, M9 breaks strings again (New 2).
- **1, partly:** the predecessor is now judged, but `B = <expr>` that folds to predecessor + 1 and loses its expression passes as "without an initializer". Require a null `enum_value_range` (`decl_spec.c:6294`, shown at `il_display.c:769`).
- **2, partly:** a member's own initializer that folds to 0 still gets `implicit_aggr_element` (`decl_inits.c:2975`, 3031). Today `reject_struct_default_member_init` hides this. Use value 2 where there is no initializer, not the flag.
- **3, partly:** see New 3.

**Should fix**
- **Resolved**, except that C3 does not repeat the `static_assert` exception that C2 keeps.

## New problems introduced by the revision

1. **M9 is defeated by parentheses (§2).**
   - Take `(+5)` with unary plus forgotten in M5. The operand is wider than the literal, but the parenthesis scanner then stamps its own range on the constant. The ranges match and the mark survives.
   - The scanner (`expr.c`, about 30729) must compare first, and clear on a mismatch, before it widens.

2. **M9's comparison is undefined, and the obvious one is wrong.**
   - `cmp_source_positions` (`basics.h:1003`) compares only `seq` and `column`. Inside a macro both are the outermost invocation's, so `#define N +5` passes. Compare `orig_seq` and `orig_column` too.
   - The range is decidable for a plain token: `copy_constant` keeps both positions. The check must come before the stamps at `overload.c:27435` and `expr.c:58324`.
   - It wrongly clears two forms the plan wants marked, because `clear_constant` nulls their positions: `"a" "b"` (`literals.c`, about 2735) and the converted `f<3>` (`folding.c:2258`). The carry must take the positions along.
   - Ordinary macro literals and the `1` in `-1` are safe.

3. **M4 is too wide and too narrow.**
   - "Every site that sets the expression to NULL" includes `folding.c:2832`. That line runs unconditionally, also after the same-type copy at 2299 that must keep the mark. Say "a non-NULL expression".
   - The path a search misses is a raw copy (`il.c:21655`, 21659, 22767). It keeps `local_expr_ref` TRUE, but the scope's entry names the original. Lookup can then return NULL [I].
   - `constant_as_written` (`E:51257`) accepts the flag alone, and `constant_value` then reads the bare value. C1 (a) must require the node that was found, not the flag.
   - New constants built from an old value are safe: they start at `clear_constant`.

4. **Clause (f) is unsound.** With the expression lost, `K ? &g : &h` and `a + K` with K folded to 0 both give a named base and offset zero. That accepts by absence, which D1 rejects. Value 3 of the field is free: set it where `&name` or a decay is written, and clear it by M5.

5. **Clause (e) cannot judge indices.** `array_element` and the repeat `count` are plain numbers (`il_def.h:5347` to 5581), not constants. Move both to T-N, which lacks them.

6. **"T-V: none expected" is probably false, and T-V would not show it.**
   - It selects constants by position, but shared, converted and front-end-made constants have none. Select by reachability from the test's scopes.
   - The elements of a temporary `S{1, 2}` need `FrontEndsOwn` today (comment above `E:51257`). M3 forbids them a mark, so C3 must judge them through their container.
   - `__null` has no clause, though verified tests use `NULL` (`fnptr_ct_spellings_cpp.cpp`).
   - Floats, strings and `nullptr` are covered. `ck_dynamic_init` and pointers to members rest on (g).

7. **T-V comes too late.** A finding changes §2 after Commit R and the advisor's only call. A first pass without the field can run in A0 on the pin's front end.

8. **T-W's first pass is not a script.**
   - The display does show template arguments, bounds and scope references. It cannot show which functions cerastes verifies, which `orig_type` conversions it accepts, or what today's readers do with a kept expression.
   - Build an unmodified `cerastes` against `F` in the lane and run the 62 programs. `build.sh` builds only `cerastes-fe`.

9. **§0's command list for `C` is too short.** It allows only `worktree add` and `fetch .`, but the plan also needs `worktree remove` and `bundle create`.

## Held

- `nullptr_keyword` with zero is sound: it is set only at `expr.c:45938`, and conversions drop it.
- Paths and tools exist on `m5b`, and §8's fast-forward is possible.
- `~/Documents/compiler` is a symlink to `C`, so Commit 1's push command is right.
- `constexpr-string` and its recordings exist on upstream, so 0036 can start there.
- T-I is executable as described.

**Not checked:** suite hours, the event code, the crash sites.

### Critical Files for Implementation
Fork files are relative to the root of `/home/matt/Documents/cerastes/edg-compiler` at 9a224d16f2.
- src/expr.c
- src/folding.c
- src/il.c
- src/overload.c
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/src/backend/encode.cpp