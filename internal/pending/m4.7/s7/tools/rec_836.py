"""Record 0076 item 8 and the inventory as 836's commit has them."""
from pg import edit
edit('internal/decisions/0076-function-pointers.md', [(
"and a definition of a compiler's helper (`__divti3`) replaces an operator.",
"and a definition of a compiler's helper (`__divti3`) replaces an operator, a `static` one of a C file too (gcc binds its own calls to it), and a variable of that name in C++, which no compiler mangles. So the rule is about the symbol: every C function and file-scope variable, `static` ones included; in C++ a function with C linkage, every function with internal linkage that is no member (g++ leaves the name of a `static` function of an `extern \"C\"` block as it is, also where a typedef gives its type: Re-read F) and a variable of the global namespace.")])
