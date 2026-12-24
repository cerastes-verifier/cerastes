"""Record 0076 item 8: what Re-read H2 added to 839."""
from pg import edit
edit('internal/decisions/0076-function-pointers.md', [(
"so are those that the C++ runtime calls before `main` (`btowc`, `stdout`) and those that the linker defines (`_end`, `_edata`).",
"so are those that the C library's start-up or the C++ runtime looks up by name (`btowc`, `stdout`, `getenv`, `_dl_audit_preinit`) and those that the linker defines (`_end`, `_edata`); and in C++ every definition that a program writes in `namespace std` (g++ folds a call of `std::move` to its argument: Re-read H2)."),])
