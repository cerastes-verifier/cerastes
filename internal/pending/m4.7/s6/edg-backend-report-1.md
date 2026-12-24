# edg-backend report 1, M4.7 session 6: Table S0 and Table A0 (2026-12-24)

**Outcome: no STOP for item 19** (no output found through which another file could hand back the address and that the new test would not see). Two points need a ruling before Step 4 (decisions A and B below). No file under `src/` or `tests/` edited.

Binaries: copies of today's `build/cerastes`, `build/cerastes-fe` in `$S/edg-backend/bin/`. Probes: `$S/edg-backend/s0/{gen.py,gen2.py,p*/,out*/,run.sh}`, `$S/edg-backend/a0/`. Every verifier run through `memrun`, `--std=c23` unless said.

## Table S0 (item 19)

`output_sites` (vir.cpp) = `ensures` atoms of `contract_atoms` with `amount >= requires count` (atoms without a `requires` partner; block atoms and instances excluded). Probe shape: a static local of type A (or `int`, `char`) handed out by `where()`, the output of another type from a function without a body, a false `CERASTES_CHECK`.

| # | output kind on a function without a body | in `output_sites` (via) | today [R] | under item 19 [I] |
|---|---|---|---|---|
| 1 | result `owns(*r)`, other struct | yes (none) | verified, false (p01) | refused |
| 2 | result `owns(*r)`, struct over an `int` static | yes (none) | **verified, false** (a0: m03) | refused |
| 3 | result `reads(*r)` | yes | verified (p10) | refused |
| 4 | result `live(r)` | yes | error permission at the write (p09) | refused |
| 5 | member of the result's pointee `owns(r->x)`, local's own type | yes (none; path) | error check, sound: the cover sees it (m01, m02) | listed, unchanged |
| 5b | the same, a type the local lacks | yes | refused already (p05b) | refused |
| 6 | struct by value, member's pointee `owns(*r.p)` | yes (field step) | verified, false (p05) | refused |
| 7 | behind the result `owns(*r->p)` | yes (member, load) | verified, false (p06) | refused |
| 8 | `B**` result, `owns(*r) && owns(**r)` | yes | verified (p14) | refused |
| 9 | function-pointer cell `K *` | yes | verified (p13) | refused |
| 10 | range atom on the result; on a formal without `requires` | - | refused by existing rules (p07b, p07) | - |
| 11 | string atom on the result (`char *`) | - | refused (s03; its message says "pointer to something other than char", odd) | - |
| 12 | unpartnered atom on a formal, out-param `**pp`, global `*g`, global struct, by-value formal member `*h.p` | - | refused: "no owns of the same ... in the requires" (p02, p03, p04, s04, s06) | - |
| 13 | predicate instance | no | refused on a function without a body (p15, p19) and in a function type (t06) | - |
| 14 | `owns_block(r)`, and an `owning` result (a block atom only) | **no** | verified (r11, r12a) | **unchanged: not seen** |
| 15 | partnered atoms (`requires` + `ensures`), no load on the way | no | a fixed place, nothing new can be returned | - |
| 16 | partnered atoms through a load (`**pp`, `*g`, `h->p`, `gs.p`), and the block form | no | `permission` "without saying it is the object its requires took (write `*pp == old(*pp)`)" (p16, p17, p18, n03, q01, q02, r22; guard false in `requires`: r20 also "on a path where its requires did not take it"); with `*pp == cerastes_old(*pp)` it cannot re-point (r23 verified) | - |
| 17 | pointer read from an element (`*a[0]`, `*h->p[0]`) | - | refused unsupported (n01, n02, n04) | - |

Row 14: a `static` local is never a heap block, so a function that returns it under `owns_block`/`owning` breaks its contract (the caller's `free` would be undefined behaviour). It is inside "a function without a body meets its contract", so I do not count it as a STOP. Rule (B) still covers a block beside an `owns` output.

Rows 16: decision 0045 item 5's rule (lower.cpp about 13300) is what closes them, not item 19; the new test must not be read as covering them. Side observation (pre-existing, fail closed): with the tie missing and a handed-out static in the unit, cerastes prints `internal check` errors (exit 3) beside the `permission` error.

**(iii) `fnptr_ext_<k>` and (ii) the dispatcher** carry the function type's contract, so the same rows: result of another type verified today (t01), refused under 19; formal/out-param/global unpartnered refused by the existing rule (t02, t03, t04), range (t07), instance (t06); partnered loaded: the tie (t05). `refuse_handed_out_static` looks at `fnptr_ext` only (`note_without_body` for `synth->fn_ext`), and the message names the type (`getter_t`, s07). That suffices [I]: `fnptr_ext` counts as calling every escaped function, so it carries every static the dispatcher carries, with the same output atoms.

## Table A0 (item 20)

IL after `peel_place` (strips `eok_reference_to`, `eok_lvalue_adjust`, compiler-generated `eok_cast`). "Local init today": accepted by the reader and checker unless said (shown without Silicon, `silicon_timeout`). "Arg today": argument beside an instance. C and C++ give the same verdicts [R].

| form | IL node (C23; C++20 where it differs) | pure read | arg today |
|---|---|---|---|
| `1`, enum, `'a'`, `NULL`/`0`/`nullptr`/`(void*)0`, `sizeof(T)`, `_Alignof` | `enk_constant` `ck_integer` | yes | accepted |
| `-1`, `+1`, `~0` | `enk_constant` `ck_integer` (folded) | yes | reader accepts, **check.cpp refuses** (VIR is not `Const`: `-1` is `Unary(Neg, Const)`) |
| `long` from `i`, `int` from `short` | `eok_cast~cg(var)` | yes | accepted (peeled) |
| `i - 1`, `a + b * 2`, `/ % & \| ^ << >>`, `-i`, `(long)i` | `eok_subtract`/`add`/`multiply`/`divide`/`remainder`/`and`/`or`/`xor`/`shiftl`/`shiftr`/`negate`/`cast` | yes | refused |
| `!b`, `a && b`, `\|\|` | C `eok_bool_cast~cg(eok_not/land/lor(..))`; C++ `eok_not/land/lor(eok_bool_cast~cg(var))` | yes | refused |
| `==`, `!=`, `<`, pointer comparison, `p != NULL` | `eok_eq`/`ne`/`lt`.. (C: `bool_cast~cg` around for `bool`; C++: `cast~cg` around for `int`) | yes | refused |
| `c ? x : y`; `x ?: y` | `eok_question(c,x,y)`; `eok_question(x,x,y)` | yes | refused |
| `p->m`, `s.m`, `(*p).m` | `eok_points_to_field`, `eok_dot_field`, `dot_field(eok_indirect)` | yes | refused |
| `a[i]`, `s.a[i]`, `p->a[i]`, `1[a]` | `eok_subscript(var, i)`; `eok_subscript(eok_array_to_pointer~cg(field), i)` | yes | refused |
| `*p` | `eok_indirect(var)` | yes | refused |
| global `g` | `enk_variable` | yes (needs `reads(g)`) | refused |
| local whose address is taken | `enk_variable` | yes | item 17 shape read into a local; other address-taken refused |
| `n->next`, plain link | `eok_points_to_field` | yes | refused |
| `o->next`, `owning` link | `eok_points_to_field` | only as 0073 item 11 | accepted (item 11) |
| `&g`, `"ab"` | `enk_constant` `ck_address` / string | **no** (address) | reader accepts, check.cpp refuses |
| function designator `h`, `&h` | `enk_constant` `ck_address` | not needed | **accepted today** (VIR `Const`: `f_kf(c, 1)`) |
| `&x`, `&p->m`, `&a[i]`, `p->a` (decay), `p + 1`, `a - 1`, `p - q` | `eok_address_of`, `eok_array_to_pointer~cg`, `eok_padd`, `eok_psubtract`, `eok_pdiff` | no | refused |
| `*(p + 1)` | `eok_indirect(eok_padd)` | no (padd not on the list; write `p[1]`) | refused |
| `=`, `+=`, `++`, `,`, call, `__builtin_expect` | `eok_assign`, `eok_add_assign`, `eok_pre/post_incr`, `eok_comma`, `eok_call` | no | refused |
| `({ ... })`, `(int){3}`, `_Generic`, `sizeof(int[i])`, `__extension__ i` | `enk_statement`, `enk_temp_init`, `enk_c11_generic`, `enk_sizeof`, plain `var` | no, no, no, no, yes | refused except `__extension__` |
| `volatile` read; C++ reference | the types are `unsupported_type` | cannot occur | - |

Local-initializer refusals: `_Generic`, `(x, y)` (`comma_without_effect`), `({...})`, `__builtin_expect` (`call_without_contract`), VLA `sizeof`, volatile. All other forms are accepted as initializers.

Note: the plan lists `sizeof` as refused. A folded `sizeof` is a constant and is accepted today; only the VLA form is `enk_sizeof`. Nothing to change.

### Flip lines written with the local by hand [R] (`a0/flip/`)
- `pred_reject_call_stand_alone_forms.c` L73 (`int v1 = v + 1;`): **verified**.
- The same file L81 (`struct cell *g1 = g;`): **error permission** "reads `g` without owning it: `global_argument` needs `reads(g)` or `owns(g)`".
- `pred_reject_call_address_taken_argument.c` L51 (`struct cell *d1 = d;`): **verified**.

### Pins that stay
None is touched, **provided decision A**: L87 (inner call not pure), the eight stand-alone pins (position), `own_tree_reject_*_macro` (no rewrite for a macro void call; `id(LEFT(t))` reads an `owning` member), `callarg_call_result` (call), `callarg_deep`, `callarg_address_taken`, `holder_deep` (each reads an `owning` member). `holder_deep_store` is a store target, not an argument.

## Decisions for the orchestrator
- **A (needed).** A pure read refuses any read of an `owning` or marked member or variable, at any depth, except the whole argument `v->m` of 0073 item 11. Without the member half, `t->left->left`, `a->s->root` and `t->left` with `t` address-taken would be accepted and three pins would flip. I will build this unless told otherwise.
- **B.** Three shapes the record does not settle. My proposal: accept `eok_bool_cast` of a pointer (the conversion is a comparison with null) and `x ?: y` over pure operands (it is `eok_question`); refuse `p - q` and every pointer arithmetic, also under `*`.

## Step 4 design (for your information)
- The pure-read path is tried only where today refuses (reader or check.cpp), so today's accepted arguments (unmarked variables, VIR-`Const` constants, function designators, item 11, item 17) keep their Viper. Constants whose VIR is not `Const` (`-1`, `+1`, `~0`) get a local.
- Only calls in `item11_calls` get locals, as today; a macro void call stays refused.
- Order: today links are read first, then address-taken locals; item 20 says argument order. I will use one loop in argument order and let the differential show whether any existing program mixes the two.
