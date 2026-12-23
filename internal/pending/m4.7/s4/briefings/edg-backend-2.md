# edg-backend-b (a fresh edg-backend), M4.7 session 4: build Part C's reader

Read first: `$S/briefings/common.md`; `$S/briefings/part-c.md` (the rule, C9 included: it answers your predecessor's eleven points; its defaults were taken but for the wording); **your predecessor's plan: `$S/edg-backend-state.md`** (tables of positions, sites and refusals with file:line; build in its order, each step compiling) and `$S/edg-backend-report-0.md` (what the probes showed; the probes: `$S/edg-backend/p/`); `$S/interface-notes.md` (the il-analyst's shapes; add asks there);
`$S/briefings/edg-backend-1.md` (the task's text, "Build" 1 to 7 and "Check yourself"); record 0076 items 1 to 9 and "Not built". Role `edg-backend-b`: reports `$S/edg-backend-b-report-<k>.md`, state `$S/edg-backend-b-state.md`, scratch `$S/edg-backend-b/`. Your files: `src/backend/**`, `src/driver/**`, `internal/encoding.md`, `internal/il-inventory.md`.
**The merge of `main` is committed (`b0b4fb58`): `src/` is open.** The il-analyst edits `src/vir` and `src/viper` beside you now. Your share: 1 Silicon run at a time.

Points the audit will attack, so build them with care and say in the report how each is closed:
- **a `K1 **` that becomes a `K2 **` without a word** at every site of the plan's section 3 (argument of a direct call, `return`, `?:`, initializer, assignment, `==`, through a structure member, at depth 2 and 3, through a compiler-generated cast, in C and C++), and a K taken from the IL's expression type instead of the VIR value;
- **a static initializer whose implementer is not registered**, or registered after the escaped functions or the marked edges were computed (also in a file with no call and no body that converts); `static` locals' initializers in functions nothing calls;
- **a byte copy or a pointer conversion** that carries a cell past its type (`memcpy`, `memset`, `(void *)pp`, `(char *)&s`, a `const void *` parameter of a vlibc routine; `free` of a structure that holds one stays accepted);
- **a `const` cell that slips in** when the address-taken gate goes; **an array on the way** that slips in through a structure member, a typedef or a pointer to an array;
- a structure whose type is read half-built (a K first met inside `struct_info`; mutual recursion between a structure and a contract type's contract).
Report 1 when the reader stands (as the task's text says: the design in short; the table; what is left; what you ran). Hand back there, or earlier at a question that blocks.
