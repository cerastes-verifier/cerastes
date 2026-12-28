# EDG's lowering to C as an oracle route and a reference: one probe

Written 2026-12-27 by the main session, at the owner's suggestion: "EDG is a transpiler so if there are things in
C++ that we don't have reference semantics for, we could also compile it into C and see if that is easier to reason
about or if the reference semantics already exist."

**What was done:** the EDG tree's documentation was read in part, and one probe program was lowered, compiled and
run. The three files are in `research/edg-lowering-probe/`. Nothing else was built; cerastes's tree was not changed
(`git status` clean after the run).

## 1. What exists [read]

- **EDG is under cerastes's own licence.** `LICENSE.txt` of the fork: "The EDG Compiler Project is under the Apache
  License v2.0 with LLVM Exceptions". Its code, its documentation and its runtime library are [port] in the
  README's classes, with no restriction.
- **The lowering phase** (`src/lower_il.c`, 23,255 lines; `lower_init.c`, `lower_eh.c`, `lower_name.c`): "It
  rewrites any C++ IL constructs in the scope as semantically equivalent C IL constructs."
- **The C-generating back end** (`src/c_gen_be.c`, 12,278 lines) writes that IL as C to a `.int.c` file
  (`--gen_c_file_name`), with `#line` directives back to the source. Its own documentation calls it "a fake 'back
  end' that is useful as a way of testing the front end".
- **Its documentation is a written account of what each construct becomes**: `doc/source/lower_il.rst`, 3,917
  lines, with sections on class types, virtual function tables, covariant return types on virtual functions,
  constructor and destructor wrapper code, calls, expression temporaries, `new` and `delete`, constructors and
  destructors for arrays, pointers to members, related class casts, runtime type information, exceptions,
  `thread_local`, object lifetimes. Two ABIs are supported: a "cfront-like ABI" of EDG's own and (by the generated
  names in the probe) the Itanium one.
- **A runtime library** for the lowered code: `lib_src/` (`array_new.c`, `delete.c`, `guard.c`, `eh_util.c`,
  `exception.c`, `del_virt.c`, `dtor_list.c`, `main.c` and more).
- **In cerastes:** the stock build has it (`build/edg/bin/cpfe`, also `eccp`, `edg_munch`, `edg_prelink`);
  `scripts/cpfe.sh` runs it. cerastes's own front end is configured without it: `BACK_END_IS_C_GEN_BE=0`,
  `DO_IL_LOWERING=0`, "keep C++ IL; lowering drops prototype instantiations" (decision 0002). `process.md` already
  warns that a probe run without `--no_code_gen` leaves a `.int.c` behind.

## 2. The probe

`probe.cpp` (21 lines): an abstract class with a pure virtual function, a derived class, `new` and `delete` through
the base pointer, and a reference bound into a temporary that is destroyed at the end of its full expression and
then read:

```cpp
const int& r = pick(Box(7));   // pick returns b.v; ~Box() sets v = -1
return a + r;                  // undefined in C++: the temporary is gone
```

Commands (EDG pin `9a224d16f2`; g++ and gcc of this workstation):

```
scripts/cpfe.sh --c++20 --gen_c_file_name probe.int.c probe.cpp      # exit 0; 144 lines of C
gcc -std=gnu17 -w -c probe.int.c                                     # ok
g++ -std=c++20 -g -fsanitize=address,undefined probe.cpp && ./a.out  # the native run
gcc/g++ -fsanitize=address,undefined probe.int.c stub.c && ./a.out   # the lowered run
```

`stub.c` defines the two symbols of EDG's runtime that the object needs (`__curr_eh_stack_entry`,
`__eh_curr_region`); libstdc++ supplied `operator new`, `operator delete`, `__cxa_pure_virtual` and the type-info
tables.

| Run | Result |
|---|---|
| native C++, AddressSanitizer | **`stack-use-after-scope`** at `probe.cpp:21`, exit 1 |
| lowered C, the same sanitizers | **no report**, exit 8 (the area 9, plus the -1 the destructor wrote) |

## 3. What the lowered C looks like [read: `probe.int.c`]

- **The virtual call** `p->area()`:
  `(*((int (**)(const struct Shape *const))((p->__vptr) + 0)))(p)`.
  The table is `const long _ZTV2Sq[5] = {0L, (long)&_ZTI2Sq, (long)_ZNK2Sq4areaEv, (long)_ZN2SqD1Ev, (long)_ZN2SqD0Ev}`:
  function addresses stored as `long` and cast back at the call. The pure virtual slot of the base's table holds
  `__cxa_pure_virtual`, a runtime routine.
- **`new Sq(3)`**: `_Znwm(16)`, the constructor's body in place, then the address of the base subobject, which is a
  named member (`->__b_5Shape`).
- **`delete p`**: a call through slot 2 of the table (the deleting destructor), guarded by a null test.
- **The temporary `Box(7)`** is a variable of the whole function (`auto struct Box __T...`), initialized in place,
  with `_ZN3BoxD1Ev(&__T...)` called at the end of the full expression. The later read through `r` is a read of a
  live C variable. That is why the lowered run is clean.
- **Every function carries exception bookkeeping** (`__curr_eh_stack_entry`, region tables), try block or not.
- **It is GNU C**, not ISO C: `__attribute__((__weak__))`, `__attribute__((__nothrow__))`, `__asm__(".align 2")`,
  `# n` line directives. `gcc -std=c17 -pedantic-errors` stops on the line directives (41 errors).

## 4. What it is good for, and what not [inferred from the above]

**Good for:**

1. **A second executable route for every C++ test.** Compile natively with g++ and clang, and through EDG's C, and
   compare what the programs do. This checks the front end that cerastes trusts (its parse, overload resolution,
   template instantiation, constant evaluation) against other compilers on every test, which only probe programs
   do today. The tools are already built.
2. **Seeing what EDG decided.** The lowered C names the overload that was selected (the mangled callee) and holds
   the constants that were computed: the evidence U1 (compile-time values) and U3 ("the overload actually
   selected") need.
3. **A written, licence-compatible operational account of C++'s object model**, by the front end cerastes uses:
   `lower_il.rst`. For the units on the free store, temporaries, construction and destruction, and virtual
   functions it is a better source for us than BRiCk, which is ideas only.
4. **A cross-check of a unit's Lean semantics** on programs with defined behaviour: three runs must agree (the
   semantics, the native compilers, the lowered C).

**Not for:**

1. **What is undefined in C++.** Lowering produces C that implements the defined cases; it does not preserve the
   undefined ones as undefined C. The probe shows it for the lifetime of a temporary; the same holds, by the shape
   of the output, for an object used after its destructor ran while its storage is alive, and for C++17's
   evaluation order (the lowering picks one order). So a unit's stuck states come from the standard, not from the
   lowering. And native g++ or clang with sanitizers sees more C++ undefined behaviour than any oracle run on the
   lowered C can.
2. **Independence from the front end.** The lowered C shares EDG's reading of the program with cerastes. It is
   independent of cerastes's encoder, not of its front end; g++ and clang are the independent side.
3. **The strict C oracles, as the output stands.** It is GNU C in the Itanium ABI: tables of `long` holding
   function addresses, calls through casts, weak symbols, inline `__asm__`. Integer-to-function-pointer casts are
   the corner of C the reference semantics treat least (CH2O makes pointer-integer casts undefined), so "the
   reference semantics already exist" holds least exactly where the lowering leans most. Whether Cerberus or
   `ccomp` accepts it was **not tried**; nor was EDG's other ABI (the cfront-like one, whose tables may be typed
   structures) or a configuration without GNU extensions.
4. **cerastes's own verification route for M7** (verify the lowered C with the C encoder). Not recommended: the
   typed block model refuses the idioms the output is made of (a base subobject reached through its enclosing
   structure, tables of integers cast to functions), decision 0002 turns lowering off because it drops the
   prototype instantiations M5 needs, and messages must point at C++ lines (invariant 7; the `#line` directives
   would help there). This is M7's planning to decide; the note is only that the probe speaks against it.

**A precedent with a proof:** chapter 11 of Ramananandro's thesis is a compiler from his κ++ to a language with
virtual tables, proved to preserve semantics in Coq. That is the same kind of lowering, verified for his subset;
EDG's is unverified and far wider.

## 5. To try in the oracle's spike

1. The 67 verified `.cpp` tests with a `main`: native against lowered, outputs and exit codes compared.
2. Cerberus and `ccomp` on a lowered file, as it is and with EDG configured for the cfront-like ABI.
3. Linking against EDG's own runtime (`lib_src`) instead of the stub.
