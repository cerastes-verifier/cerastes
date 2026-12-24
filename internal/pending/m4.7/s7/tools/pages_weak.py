"""Question 832: every #pragma weak and #pragma redefine_extname (record 0011 item 4, the Verifying page)."""
from pg import edit, P
edit('internal/decisions/0011-verify-driver.md', [(
"     (e) `#pragma push_macro` and `#pragma pop_macro` whose argument is not one plain string literal in parentheses;\n",
"""     (e) `#pragma push_macro` and `#pragma pop_macro` whose argument is not one plain string literal in parentheses;
     (e2) every `#pragma weak` and every `#pragma redefine_extname` (question 832, M4.7 session 7), at the end of the run where nothing else was reported. Both change which function a name stands for at link time, and the front end does not see all of it: it does not expand a macro in them and the compilers do, it marks nothing for a name that is declared later or is a C++ mangled name, and it gives a name to a
     function with internal linkage without a word (`#pragma weak pub = count`; wrong `check`s verified: record 0076 item 8). Read by cerastes's recorder on the front end's pragma handler, which runs in every position, inside bodies too;
"""),])
edit(P + 'verifying.adoc', [(
"""  front end's own `#pragma diag_suppress` and its relatives, which could turn the
  errors cerastes relies on into warnings.
""",
"""  front end's own `#pragma diag_suppress` and its relatives, which could turn the
  errors cerastes relies on into warnings. Every `#pragma weak` and `#pragma redefine_extname` in your own files: they give a function another
  name, or another file's definition, when the program is linked (`+#pragma weak pub = f+` lets another file call a `static` function `f`).
""")])
