"""Question 836: the page's sentences (after pages_weak, pages_pack)."""
from pg import edit, P
edit(P + 'verifying.adoc', [(
"""And every `#pragma pack` there: compilers
  read some of its forms differently, so a structure could have another layout than the one verified.
""",
"""And every `#pragma pack` there: compilers
  read some of its forms differently, so a structure could have another layout than the one verified. And `#ident`: gcc copies its string into the
  assembler's text.
* *Names and registers:* in your own files, a function or a variable whose name in the object file is one that the languages reserve for the compiler
  (`+__name+`, `+_Name+`): it can be the function behind an operator (`+__divti3+`) or a `static` pass:[C++] function's own. A `register` variable with an
  asm label (`+register int a __asm__("ebx")+`): two such variables share the register.
""")])
