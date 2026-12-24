"""Question 839 (a): the page's sentence (after pages_838)."""
from pg import edit, P
edit(P + 'verifying.adoc', [(
"""such as `memmove` or `strlen`: it may write a call of `memmove` for a loop that shifts an array, and would call yours.""",
"""such as `memmove` or `strlen`: it may write a call of `memmove` for a loop that shifts an array, and would call yours; or one that a compiler knows,
  such as `abs`, `isdigit` or `toupper`: it may use the library's meaning in place of your definition, without a word. Nor one that the
  C library's start-up, the pass:[C++] runtime or the linker uses (`stdout`, `fflush`, `getenv`, `+_end+`), nor, in pass:[C++], anything in `namespace std`. Give yours another name.""")])
