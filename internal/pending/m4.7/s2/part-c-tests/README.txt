Part C's tests for the block-scope `extern` declaration (kept out of tests/ until Part C builds the form; not run, expectations are predictions).
tests/memory/fnptr_block_extern.c and negative/fnptr_block_extern_no_null.c: a block-scope `extern` of a file-scope function pointer with external linkage.
fnptr_reject_block_extern.c.part-a-pin: not in the tree: a block-scope `extern` with no definition in the unit is refused for every type
(`unsupported_declaration`, decision 0012) beside the function pointer's `unsupported_type`; fnptr_fence_global.c is Part A's global pin.
A `static` file-scope object redeclared by a block-scope `extern` is refused today too (base binary: "a static local variable is not supported").
