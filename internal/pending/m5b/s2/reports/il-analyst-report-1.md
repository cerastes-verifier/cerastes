# il-analyst report 1: T-A, the IL column (done)

Table: `build/m5b/s2/ila/table-TA-il.md` (under `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/`); matrix `ila/matrix.txt`; probes `ila/probes/<position>/<form>.*`. Pin 76cfd06573, no prover ran. [R]

**Outcome: the front end drops attributes in many accepted positions and `cerastes verify` writes Viper (D rows).** Beyond the attribute-declarations of the notes [R, table "Dropped positions"]:
- attribute-declarations at file/namespace/linkage/class scope and after `__extension__` (block-scope ones are HELD, as statement attributes);
- before `static_assert` (file and block), before `using enum`, before `extern "C" ...` (declaration and block);
- before a class/enum head with no declarator or a forward declaration, after `}` or `struct S @;`, before `struct {..};`, `enum E : int @`;
- `(@ void)` and `(void @)`;
- every type-id: sizeof, alignof, casts, static_cast, compound literal, decltype cast (C++ `new`, `_Generic`, offsetof, template argument: latent, refused today);
- block scope `int @ x = 0;` for omp / unknown std / unknown GNU only (file scope and members are held);
- C++ file-scope OpenMP `threadprivate` / `declare target`, `[[using omp: ...]]`.

**For A2's carrier:** several dropped rows get NO attribute diagnostic at all today (unknown GNU attribute: none; `[[gnu::constructor]]`, `__attribute__((constructor))`, `alignas` before `static_assert` / `using enum`: none; `[[gnu::constructor]];` in C: only #169). So the fork cannot just raise #2803/#1835/#1866; a new event or diagnostic must be raised at each drop. [R]

**Other findings (yours to route):**
1. Held in the IL but cerastes does not check them (G): attributes on `using` declarations / directives (`using-decl.attributes`, file and block) and on namespaces (`namespace.source_corresp.attributes`); unknown, omp, constructor forms all write Viper. A cerastes-side gap (0011 item 7 says namespace attributes are recorded nowhere: they are recorded). [R]
2. `alignas` / `aligned` in type-ids: EDG drops it, g++-16 applies it. `using T = int * alignas(16);` + `CERASTES_CHECK(alignof(T) == alignof(int *))` writes `assert 8 == 8`; g++ gives 16 != 8 (warning only; clang rejects). [R `ila/al/b.cpp`, `nb.cpp`]
3. `mode`/`aligned` in type-ids: EDG applies them (no entry), clang-21 ignores them: `sizeof(int __attribute__((mode(__QI__))))` is 1 for EDG and gcc, 4 for clang. [R]
4. No D row where a compiler runs a `constructor` attribute; omp on D rows changes no sequential behaviour. [R, compile to IR/asm]

Not run: K&R/old-style (C23 error), modules, `__declspec` (front-end error everywhere in this mode), the A1 prefix walk beyond `__extension__` and `extern "C"` (edg-fork-a's part (b)).
