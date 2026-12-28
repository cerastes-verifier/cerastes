# test-mutator-B5 finding 1 (2026-12-27): frozen/dev18 refuses a program that only includes <filesystem> or <condition_variable> (accepted on base, c1, dev17)
Fails closed, not unsound. It takes a LANDED must-verify test: tests/scalar/constant_written_library_header.cpp (`<condition_variable>`; its negative twin falls with it),
and the draft drafts/commit2/tests/scalar/constant_written_library_filesystem.cpp (and twin).
dev18: `<__memory/shared_ptr.h>` line 202, unsupported_expression, "the size of a class of the library (std::__1::__shared_ptr_emplace<...>::_Storage::_Data)".
By edg-backend-C3's work list the change is "reject_library_size no longer excused by position" (inference from the message; I built nothing). Its briefing says:
"if a verified test falls, undo it and tell me".
17 other headers tried (memory string vector map functional future regex iostream thread locale any variant optional chrono sstream algorithm): accepted.
