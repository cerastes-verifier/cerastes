# 0039 — An attribute on a `using enum` declaration in a class is an internal error

- **Labels:** `bug`
- **Found:** cerastes M5b keep-written, half A (2026-12-27). Reproduced on unmodified upstream `6c9d69db9f` (`main`,
  2026-12-23), `linux-clang-debug` preset, clang 21, `EDG_CPFE_USE_ASAN=OFF`, Linux x86-64
- **Status:** fixed on branch `0039`, commit `7f1982a3cb` on upstream `6c9d69db9f`
- **Upstream issue:** not filed

## Summary

In Clang mode an attribute before a class-scope `using enum` declaration ends in a failed assertion. At namespace and block
scope the attribute is dropped without a diagnostic, in every mode.

## Reproducer

```c++
enum class E { a };
struct S { [[maybe_unused]] using enum E; };
```

Command: `cpfe --clang --c++20 x.cpp`. (Without `--clang` the front end says "expected a declaration" at the attribute.)

**Actual:** `internal error: assertion failed at: "class_decl.c", line 34352 in scan_class_definition`.

**Expected:** a diagnostic at the attribute. The grammar has no attribute there. Clang 21 accepts it with a warning
("ISO C++ does not allow an attribute list to appear here"), at class scope and at namespace scope; GCC 16 rejects both
("expected unqualified-id before 'using'"). Without the attribute the front end accepts the program.

## Confirmation

`scan_class_definition` in `src/class_decl.c` scans the attributes that may stand on a using-declaration and puts them back
("The unscanned attributes will be dealt with later"). The `using enum` path calls `using_enum_declaration` without taking
them up, and the assertion at the end of the member declaration, `!unscanned_attributes_pending()`, fails.

## Fix

Branch `0039`, commit `7f1982a3cb` "Diagnose an attribute before a using-enum-declaration": the class-scope path takes up the
attributes that were put back, and `disallow_attributes` diagnoses them there and at namespace and block scope ("attributes
are not allowed here"): a warning in Clang mode, an error otherwise, as before a using-declaration. **This changes what is
accepted:** outside Clang mode `[[maybe_unused]] using enum E;` at namespace or block scope was silently accepted and is an
error now, as in GCC. Tests `GH-using-enum-attribute{,-error}.sft.cpp` under `tests/tests/changes/`: all three cases fail
before and pass after. `changes` in both 64-bit configurations: no other difference.

## Impact on cerastes

None on soundness (`cerastes verify` ends with an internal error). At namespace scope a written attribute vanished; since
the pin move cerastes refuses every attribute that the IL does not show (record 0074).
