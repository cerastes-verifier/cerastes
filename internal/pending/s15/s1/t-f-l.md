# Table T-F for Part L, first measure (edg-backend-b)

Binary: `build/cerastes` with Part L's gate in `encode.cpp` and the `encode_body` edit; **the lowering's freeze is NOT in this build**
(`src/vir/lower.cpp` unchanged at the time), so a `verified` below is to be confirmed once it is. Command per file and mode:
`memrun timeout 300 cerastes verify <file> --std=<mode> --keep-vpr=...` (`edg-backend-b/tf/run.sh`, outputs in `edg-backend-b/tf/out/`).
All [R]; both modes give the same outcome.
**Re-measured 16:12Z with the freeze in the lowering** (`frozen/partl`, the originals from `git show HEAD:`; `edg-backend-b/tf/out-partl/`): every outcome below is unchanged.

| File (tests/memory/negative/) | expect today | measured (c23 and c++20) | plan §2 |
|---|---|---|---|
| reject_struct_const_object.c | rejected unsupported_declaration @ L14 | **verified** (1 function) | known: verified |
| reject_struct_value_const_param.c | rejected unsupported_declaration @ L12 | **verified** (1 function) | known: verified |
| reject_case_const_address_taken.cpp (c++20 only) | rejected unsupported_expression @ L12 | **verified** (1 function) | known: verified |
| fnptr_const_address_taken.c | rejected unsupported_type @ L16 | **verified** (2 functions) | known: verified |
| fnptr_cell_reject_const_struct_local.c | rejected unsupported_declaration @ L23, @ L29 | L23 **no diagnostic** (accepted); L29 **rejected unsupported_declaration** (the `static const` text, unchanged). Outcome: `rejected cerastes-unsupported_declaration @ L29` | survey |
| fnptr_cell_reject_const_param_address.c | rejected unsupported_type @ L19, @ L23 | L19 (parameter) and L23 (contract-type local) both accepted; whole file **verified** (3 functions) | **not listed** (question) |
| fnptr_cell_reject_pointer_to_const_cell.c | rejected unsupported_type @ L23 | L23 accepted; whole file **`error lifetime @ L18`** (`uses pp after the object it points to may have ended`) | **not listed** (question) |

L18 of the last file is `param`'s own `return pp != NULL;` (a null test of a pointer parameter with no atom), never verified before because the file
was rejected: probe `edg-backend-b/tf/probe/param_only.c` (that function alone) gives the same `lifetime`; `local_only.c` (the function with
`&p`, the form of the flip) verifies. So the outcome is not the freeze's.

For the owner's question (the last three, not on the plan's flip list as `verified`):
1. `fnptr_cell_reject_const_struct_local.c` (survey): L23 lifts with the structure gate; the file keeps its L29 rejection, so the only change is
   that its L23 `expect:` line goes.
2. `fnptr_cell_reject_const_param_address.c`: both lines lift (the parameter through the `encode_body` edit, the local through the gate in
   `declaration()`); outcome `verified`. The narrow alternative (keep refusing a cell of a CONTRACT function type, L23 only) would keep one line.
3. `fnptr_cell_reject_pointer_to_const_cell.c`: the refusal at L23 lifts and the file then fails in `param`, a function the file was never able to
   verify. Outcomes: `error lifetime @ L18` as the file stands; or the program gets an atom on `param` (a change of the test's program, not only of its
   `expect:`).
