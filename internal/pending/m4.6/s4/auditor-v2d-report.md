# Soundness re-read V2d: the type search in a byte-range definition's body (2026-12-17, 13:29 to 13:41 UTC)

**Verdict: PASS (0 blocking).** No evaluated read of a `void *` parameter was accepted and no wrong program was shown to
verify. Five **unevaluated** forms that name a parameter are still accepted (should-fix: each is a fix or a listed limit
in record 0075 item 15), and the record text overstates the type search in two places. Marks: [R] read in code or in
output I produced this session; [I] inferred.

Binary: `build/m4.6/s4/audit-v2d/build/cerastes`, sha256 prefix `4010ed483c550ece` [R]. Every probe ran as
`build/cerastes verify --std=c23 --cerastes_verify_selftest=vlibc_source_fixture --cerastes_verify_selftest=silicon_timeout`
from the audit worktree (no Silicon). "Accepted" below means exit 3 with the one line "Silicon did not finish within 0
seconds" and no diagnostic; "refused" means exit 2 with the error quoted. 182 probes: 143 refused, 39 exit 3 (of which 4
are an internal inconsistency, N5, and the rest accepted: the controls and the forms listed in S1 to S5).

## The four questions

1. **Is `byte_param_in_type` positive identification?** Nearly; two kinds answer "free" while they can hold an expression.
   - [R] `src/backend/encode.cpp:36969-37056`: `void`/float/complex/imaginary/`nullptr_t` free; a pointer walks its pointee;
     a function type walks result, every parameter's `type` and `declared_type`, `this_class`, and is "named" without a
     supplement; an array is "named" when `is_vla`, `is_variable_size_array` or template-dependent, else element then
     bound (`find_local_expr_node(t, lerk_array_bound)`, the front end's own fetch, `third_party/edg/src/il_to_str.c:3800`,
     or `bound_constant` through `expr_node_from_constant`; unfetchable is "named"); `default: return true`; depth 32 and
     the 64-step guard are "named".
   - **Not positive (S5):** a typeref of kind `trk_for_type_attributes` is walked to its type and its attributes are not
     read (`:36996-37001`). An attribute argument holds an expression (`il_def.h:9720-9723`; the front end fetches it with
     `expr_node_from_attribute_arg`, `il.c:15223`). `sizeof(char __attribute__((aligned(sizeof(__s)))))` is accepted.
   - **Not accurate (N2):** an enumeration without an explicit underlying type is "free" (`:36985-36986`); its enumerators
     hold expressions. No accepted form: an enumeration declared in the body or in the parameter list is refused by another
     category first.
   - **Evaluated reads through a type or a declaration: none accepted.** The only evaluated expressions a C type holds are
     variable-length bounds; all 20 such probes are refused [R]: a VLA local, a pointer-to-VLA local, a VLA `typedef` (used
     or not), `sizeof` of a VLA type, `sizeof(*(char (*)[__n])__s)`, a cast to a variably modified type, `typeof` of a VLA
     type, a VLA compound literal (front-end error #975), a function pointer with a VLA parameter, a `static` pointer to a
     VLA. A store to the parameter (`__s = s;` and four variants) is refused (`unsupported_type`), a second conversion in a
     compound literal's initializer is "converted twice", and a `static` local initialized from the parameter
     (`(char*)__s`, `(size_t)__s`, `*(char*)__s`, `__s == 0`, `&__s`) is front-end error #28.
2. **The call at a local declaration** (`:33451-33463`).
   - [R] It is the last refusal before `new_local` and after every earlier one in `declaration()` (`:33247-33450` read),
     so no earlier category is pre-empted; the refusals after it (`:33466` onward) are pre-empted only for a declaration
     that names a parameter. "0 changed of 4283" in the builder's report 3 was **not re-run**.
   - [R] Searched and refused `byte_range` at the declaration: `typeof((char*)__s) q` in a `for` header, in a nested block,
     with `register`, through a local `typedef` that is used, `typeof_unqual`, an array of `typeof(*(char*)__s)`,
     `typeof(sizeof(__s)) z`. Refused earlier by another category: `char b[sizeof(__s)]` (`unsupported_expression`), a
     function-pointer or pointer-to-array local (`unsupported_type`), a block-scope struct, enum, function declaration or
     `extern`. A compound literal's type: an array one is refused (`(char[sizeof(__s)]){0}`: `unsupported_expression`;
     `(typeof(*(char*)__s)[2]){0, 0}`: `byte_range`); a **scalar** one is accepted (S4).
   - **Not searched:** a `static` local (S1: the branch at `:33284-33293` leaves through `static_local_decl` before the
     call), a `typedef` declaration (S2: `:33258-33262`), a ghost local (its own reader, `:33275-33279`; its three probes
     are refused by the expression checks), and the definition's own parameter types (S3).
3. **The `enk_constant` tightening** (`:37080-37090`) [R]: a constant that records an expression (`expr` or
   `local_expr_ref`) that `expr_node_from_constant` (`il.c:15172-15222`: null when the scope or the reference is not
   found) cannot fetch is now "named". A constant that records none is "free" whatever its kind (an aggregate or address
   constant is not opened); no accepted form found (`sizeof((size_t[1]){sizeof(__s)})`, `sizeof(&"..."[sizeof(__s)])`
   and three more are refused). No test reaches the new branch, and I found no C input that does: **not determined**
   whether it is reachable (settled by a self-test hook that hides the reference, if a pin is wanted).
4. **`tests/vlibc/string_src.c`** [R]: with `--cerastes_verify_selftest=silicon_timeout`, exit 3, "Silicon did not finish
   within 0 seconds", no diagnostic; the Viper has the six `f_vlibc_*` methods (memcmp, memcpy, memset, strcmp, strcpy,
   strlen) and is byte-identical (`cmp`) to `build/m4.6/s4/v2d/vpr/tests/vlibc/string_src.c.c23.vpr`. Not run with Silicon.

## Issues

Blocking: **none**.

Should fix (each an unevaluated mention of a `void *` parameter that is accepted; nothing is read through it; the record
says "every other mention, an unevaluated one included, is `byte_range`"):

- **S1. A `static` local's type and initializer are not searched.** `src/backend/encode.cpp:33284-33293`. Accepted [R]:
  `static typeof((char*)__s) q;` (also inside an `if` block, also through a local typedef), `static typeof(sizeof(__s)) z;`,
  `static typeof(*(char*)__s) b[4];`, `static size_t z = sizeof(__s);`, `static size_t z = alignof(typeof(__s));`,
  `static char b[4] = { sizeof(__s) == 8 };`, `static char* q = (typeof((char*)__s))0;`, and
  `static typeof((char*)__s) q; q = s;` (a store to it is accepted too; a read of it, `s = q;`, `q[0] = 0;`, is refused
  at the read, and so is a store to the integer one, `z = 1U;`: the head of `expr()` is not reached for the target of a
  pointer store statement [I]).
- **S2. A `typedef` declaration that nothing uses.** `:33258-33262`. Accepted [R]: `typedef typeof((char*)__s) T;`,
  `typedef typeof(__s) T;`, `typedef char F(typeof((char*)__s));`, a chain of two. A use of the typedef is refused.
- **S3. The definition's parameter types are not searched** (the parameters are set up at `:38786-38806` with no type
  search). Accepted [R]: `void* vlibc_memset(void* __s, typeof((int)sizeof(__s)) __c, size_t __n)` when `__c` is not
  mentioned in the body; with `(void)__c;` or `__c = 1;` it is refused at that line.
- **S4. A scalar compound literal whose type names the parameter.** Accepted [R]: `char* q = (typeof((char*)__s)){0};`,
  `size_t z = (typeof(sizeof(__s))){1U};`. The front end folds it to a constant (`is_compound_literal: TRUE`) held by a
  `dik_constant` initializer [R: `--il_display`, `out/il1.txt:9408-9436`]: no expression node carries the type, and
  `constant()` searches only an original that is `sizeof`/`alignof`/`__datasizeof` (`:14218-14227`), never a constant's
  own type.
- **S5. An attribute on a type name** (question 1). `:36996-37001`. Accepted [R]:
  `sizeof(char __attribute__((aligned(sizeof(__s)))))`, `alignof(...)` of the same, and
  `(void)(char __attribute__((aligned(sizeof(__s))))*)0;`. `internal/encoding.md:2166` and the comment at `:36962-36963`
  list `trk_for_type_attributes` among the kinds that only stand for another type.
- **S6. Two tests of the snapshot do not match the binary** [R]: `tests/vlibc/negative/string_src_memset_local_array_bound.c`
  expects `cerastes-byte_range @ L15` and gets `cerastes-unsupported_expression` at line 15;
  `string_src_memset_typeof_local.c` expects `cerastes-byte_range @ L15` and gets `cerastes-unsupported_type` at line 15.
  The record text says these earlier refusals stand, so the expect lines are the pre-registered ones and the suite
  cannot be green on this tree. The test owner's call (question 160, the reason in the header), not the encoder's.

Notes:

- **N1 (outside the diff, any program).** `return alignof(char __attribute__((aligned(8))));` in an ordinary function is
  accepted and encoded as `res := 8` [R: `gen_attr.c`], while `aligned` on a variable or a typedef is refused
  `unsupported_attribute` ("it can change what the code means"): `check_attributes` does not see an attribute on a type
  name. The value agrees with what GCC gives [I]. Not determined whether this is a recorded limit.
- **N2.** The comment at `:36960-36961` and `internal/encoding.md:2166` say an enumeration without an explicit underlying
  type "holds no expression"; enumerators do. Covered today by `unsupported_declaration` for an enumeration declared in
  a block or a parameter list (7 probes [R]).
- **N3. Fail-closed kinds give a diagnostic that says something untrue.** `sizeof(struct audS*)` (a file-scope struct) and
  C23 `auto q = s;` in a byte-range body are `byte_range` with "a `void *` parameter ... is named in ..." though none is
  named [R]. Sound; the text could say "or a type that cannot be shown free of them". vlibc's `src/string.c` uses neither.
- **N4. Invariant 2.** Must-fail pins that pass on this binary [R]: the function type and the array bound in a type
  (`string_src_memset_sizeof_function_type.c`, `..._sizeof_array_bound.c`: `byte_range` @ L14) and the declaration site
  (`..._typeof_cast_local.c`: `byte_range` @ L15, "named in a type of the local variable `q`"). The `enk_constant`
  tightening has none (question 3).
- **N5.** A definition whose second parameter is written as an enumeration compatible with `int`
  (`enum { audK = sizeof(__s), audM = -1 } __c`, `enum : int { ... } __c`) gives `cerastes-internal_inconsistency` at
  `vlibc/string.h` line 83 plus `unsupported_declaration` at the definition, exit 3, "the program was not checked", no
  Viper written [R]. Fail closed, but an internal error reachable from a source file, reported at the header's line.

## Reproduced, and not

Reproduced [R]: the binary's hash; the three `byte_range` pins and the two "stands" refusals of the builder's report 3;
`string_src.c` reaching Viper with a `.vpr` identical to the builder's; the builder's own probe list (`typeof((char*)__s) q;`,
`typeof(sizeof(__s)) q;`, `sizeof(char (*)[sizeof(__s)])` refused; `typeof(__n) q;` accepted; `sizeof(struct ...)` fail
closed).

Not run: `cerastes --selftest`, `cerastes-vir-selftest`, `regen_vpr.py`, `vprdiff.py`, `rejections.py`, `rejtexts.py`
(the "nothing existing changed" claims), `scripts/format.sh --check`, any Silicon run. Not read: `internal/encoding.md`
beyond the diff's one paragraph; record 0075's text; `static_local_decl` past its first 28 lines; the pointer-store
statement path (S1's last clause is from probes). Not probed: C++ forms (`decltype`, alias, member function type): a
vlibc source file is verified only as C [I].

## Files

- Probes: `build/m4.6/s4/auditor-v2d/probes/`, `probes2/` ... `probes7/` (`audv2d_*.c`), generators `gen.py`, `gen2.py` ...
  `gen7.py`; verdict lines in `results-1.txt` ... `results-7.txt`; each tool output and kept `.vpr` in `out/`.
  To re-run one: copy it into `build/m4.6/s4/audit-v2d/tests/vlibc/negative/` and run `run1.sh <name without .c>`.
- IL evidence: `il1.c`, `il2.c`, `out/il1.txt`, `out/il2.txt` (`scripts/cerastes-fe.sh --c23 --il_display`).
- Housekeeping: every `audv2d_*.c` is removed from the audit worktree's `tests/vlibc/negative` again (0 left); no file
  of the m4.6 worktree's repository was edited; no z3, java or cerastes process of mine is running.
- Seen at the end and left alone (not mine): a `build/cerastes verify /tmp/tmpmna3jf1y/p.c ...
  --cerastes_verify_selftest=library_fixture` of the m4.6 worktree's own build with its Silicon `java` (pgid 2103906) and
  three `z3`. My runs used only `build/m4.6/s4/audit-v2d/build/cerastes`; `ps` shows no process with `audit-v2d` or
  `auditor-v2d` in its arguments.
- Time box: about 12 of the 30 minutes used; the remainder was not needed for the scoped questions.
