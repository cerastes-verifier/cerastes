# Audit M4, the re-read of the repair: m4 `22c7689392ff` to m5 `a9b29d320b24`

Soundness-auditor (Opus), 2026-12-28, 20:21Z to 20:35Z. [R] = read in code or output I produced; [I] = inferred.
Binary `frozen/m5/cerastes` (sha256 938c86de.., as in SHA256SUMS). New probes `audit-m4/m5/p/`, `audit-m4/m5/q/`; outputs `audit-m4/m5/out/`; the bool bytes `audit-m4/m5/bytes/`.

## Verdict
**PASS: the hole is closed, and I found no other clause of the form asked for.** One new test must go into the commit (issue 1), and one assumption should be written down (issue 2).

## Issues
1. **Note, already answered: the snapshot holds no C test of the two-cast clause** (`const_mem_reject_truth_enum.c` has one cast, which m4 refused already).
   The working tree has one since: `tests/memory/negative/const_mem_reject_truth_cast_chain.c`. Refused at its line 19 on m5 in C23 and C++20, verified on m4 in C23, so it does pin the repair [R]. It must be in the commit.
2. **Note, not this rule's: a `bool` member at a byte other than 0 and 1.** With gcc 15.2 no such byte is read alike with 0 or 1 (bytes 2, 3, 254, 255; `==`, through `int`, through `bool`; -O0 and -O2) [R].
   With clang 21 one is: it compares the low bit, so byte 2 over `false` makes `a->flag == cerastes_old(a->flag)` read true, and `q/o1_const_byte.c`, which cerastes verifies, exits 8 at -O2 (0 at -O0) [R].
   I do not count it as a hole: the byte is no value of `bool`, so the clause itself has undefined behaviour when it is read (clang's sanitizer reports the load, in the C function's own check first [R]). It is the same for a member that is not `const` (`q/o2_mutable_byte.c` verifies and exits 8 alike [R]), so it is the model's assumption that a `bool` cell holds 0 or 1.
   I found no text that says so for code outside the unit, as record 0018 item 12 does for enumerations [R, grep]; it belongs beside that.

## The acceptance test: why equal results mean equal members [R, code; the two functions are alike]
- **`Convert`:** integer to integer, no function type, and the target holds every value of the operand's representation (`bits`, `is_signed`, with `is_enum` cleared). So it is one to one on every bit pattern, not only on the enumeration's range. The second condition, on the value ranges, leaves no `conversion` row to lean on. A chain is one to one because each link is.
- **`BoolToInt`:** 0 or 1; what is below it can only be the read of a `bool` or `cerastes_old`, since `ToBool` and comparisons are not peeled. A target that is an enumeration is refused where the cast is read.
- **`ReportAt`:** its operand's value; it moves an error's position.
- **Characters:** all 256 bytes are values, and the promotion to `int` keeps them.
- **Conversions that leave no node** (`encode.cpp`, the conversion reader): the same integer type, `bool` to `bool`, and a pointer that gains qualifiers. None changes a value.

## Probes, all rerun [R]
- **Refused now, as asked:** w1 to w6, x3, en3, en4, en7; t1 to t6, t8; e1, e3, e4, f5, h7. New: an `owning` parameter with two casts (v3), `unsigned __int128` cut to `unsigned long` (v4), `(int)(bool)` (v1), `(long)(short)` (v2), a cast on one side only (u6, u7), into a narrower enumeration (u4, u5).
- **Plain `L == cerastes_old(L)` verifies for 31 of 32 member kinds:** `bool`, every character type, `short` to `long long` and their unsigned types, `wchar_t`, enumerations (plain, negative, fixed over 8 and 64 bits, scoped), pointers, pointers to pointers, function pointers. The 32nd (an enumerator outside `int`) is refused at its declaration.
  The truth form of the same 32: refused, but for `bool`, where it says the whole value and verifies.
- **Accepted and right:** `bool` through `unsigned char` (u9), an enumeration into a wider one (u3), a pointer that gains `const` (v5).
- **Every other outcome of Audit M3's and my probes is unchanged,** guards included, but for lossy casts and truth clauses that gave a `conversion`, `check` or `permission` error and are refused now (l1, l2, l3, l6, en8, en9, i4, t2, f8, h8), and `h1`, which prints one message in place of two.
- **Between the claim and the clause:** `encode.cpp` asks the rule of a function with no body in a verified file and of a contract type, `check.cpp` of a VIR function with no body and a trusted reason, which is what such a function becomes; claims come from the same `ensures_` list that the lowering reads. Unions and anonymous members are refused (u1, u2). Nothing found.

## Not run
The self-test, `run_tests.py`, the lint (`lint_viper.py` changed in this snapshot, not judged), the comparison with the base.
