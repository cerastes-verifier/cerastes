# 0023 — In C with GNU, Clang or GCC emulation, an earlier enumerator named inside an enumerator list has the type of its initializer, not `int`: `enum { U = 2u, V = U > -1 };` folds `V` to 0

- **Labels:** `bug`
- **Found:** by the M4.2b2 audit (2026-10-22, P25: `V` folds to 0, C gives 1; cerastes record 0018 item 10; old
  handoff question 16). Reproduced on unmodified upstream `7d987c9fcd` (`main`, 2026-12-06) by the EDG box session of
  2026-12-06, built with the `linux-gcc-debug` preset in the `dev-env` image on Linux x86-64 (the earlier files here
  use a native macOS build; this decl_spec.c logic is not platform specific).
  Run again on upstream `6c9d69db9f` (`main`, 2026-12-23; `linux-clang-debug`) by M5b session 2: the same
- **Status:** open, not fixed (owner: fix only EDG bugs that block cerastes; cerastes rejects the enumerator
  references that observe it, record 0018 item 10)
- **Upstream issue:** not filed

## Summary

In C, an identifier declared as an enumeration constant has type `int` (C11 6.4.4.3, C23 6.7.3.3: `int` when its value
fits), so a later enumerator's initializer that names an earlier one sees an `int`. With `--gcc`, `--clang` or
`--gnu_version` (every mode where `gcc_mode` is set), `scan_enum_definition` (`decl_spec.c` line 5928) does not give
the enumerators a type while the list is scanned (`enum_con_type = NULL`, and line 6213 skips the assignment), "since
GNU C bases the type on the values". A reference to an earlier enumerator inside the list then has the type of that
enumerator's initializer expression. When the initializer is `unsigned` (`2u`), arithmetic and comparisons in the
later initializers are done in `unsigned int`: `U > -1` becomes `2u > 4294967295u`, 0, with the warning "integer
conversion resulted in a change of sign". GCC and clang both give 1. After the list is complete the enumerators have
the right type (`change_enum_constants_type`, line 6391): `_Generic(U, int: 1, default: 0)` is 1 after the
enumeration, so only references inside the list are wrong. The default C modes (`--c11`, `--c23`, no GNU emulation)
are correct.

## Reproducer

```c
enum { U = 2u, V = U > -1 };
_Static_assert(V == 1, "an enumerator is an int, so U > -1 is 1");
int main(void) { return 0; }
```

Command: `cpfe --c23 --gcc --no_wrap_diagnostics enum.c` (the `dev-env` base `bases/docker/dev-env/gcc`).

**Actual:**

```
"enum.c", line 1: warning: integer conversion resulted in a change of sign
  enum { U = 2u, V = U > -1 };
                         ^
"enum.c", line 2: error: static assertion failed with "an enumerator is an int, so U > -1 is 1"
```

**Expected:** no diagnostic, as with GCC 15.3.1 and clang 21.1.8 (`-std=c23`; `-std=c99`, `gnu11` and `c11` accept the variant
`enum { U = 2u, V = U > -1, K = 2u, KK = -1 < K };` with the same assertions).

## Confirmation

Upstream `7d987c9fcd`, `linux-gcc-debug`: `--c11 --gcc`, `--c23 --gcc`, `--c11 --clang`, `--c23 --clang` and
`--c11 --gnu_version=150000` all fail the assertion with the warning; `--c11` and `--c23` alone accept the program
(`V` is 1). The same file with the earlier enumerator's value used after the list
(`enum { A = 1, B = 2u }; _Static_assert(-1 < B, ""); _Static_assert(_Generic(B, int: 1, default: 0), "");`) is
accepted in every mode, so the typing after the list is right. Only references inside the list are wrong.

## Suggested fix

In `scan_enum_definition`, when `C_mode()` and the enumeration has no explicit underlying type, give each enumerator
constant the type `int` as it is scanned when its value fits in `int` (what the non-GNU branch at line 5946 does),
keeping the late `change_enum_constants_type` for the values GNU C types by the enumeration's representation. Not
pursued.

## Impact on cerastes

cerastes runs the C front end in GNU emulation, so the typing is seen: `enum { U = 2u, V = U > -1 };` verifies a
wrong value. Record 0018 item 10 rejects (`unsupported_expression`) a reference in a C enumerator initializer whose
node type differs from the enumerator's own, and `sizeof`, `_Alignof` and `typeof` of anything but a plain arithmetic
type there, so nothing observes the typing. Pointer arithmetic in an initializer (`(int)(long)((typeof(N) *)0 + 1)`)
is a further route the front end accepts and cerastes closes only because pointer types were rejected; M4.5 keeps
pointers out of C enumerator initializers (M4.2b2 audit note 1).
