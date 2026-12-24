"""Question 833: every #pragma pack (record 0011 item 4, the Verifying page)."""
from pg import edit, P
edit('internal/decisions/0011-verify-driver.md', [(
"which runs in every position, inside bodies too;\n",
"""which runs in every position, inside bodies too;
     (e3) every `#pragma pack` (question 833, M4.7 session 7), by the same recorder. The three readings differ: gcc does not expand a macro in it and the front end and clang do (`#define Z 0`, `#pragma pack(Z)`), and clang keeps the packing at a `#pragma pack(pop, name)` whose name it does not know, where gcc and the front end pop; a wrong `check` of a `sizeof` verified. A structure that the front end itself packs was refused already. The literal forms that all
     three read alike could be accepted by a scan of the source text (M8);
"""),])
edit(P + 'verifying.adoc', [(
"""when the program is linked (`+#pragma weak pub = f+` lets another file call a `static` function `f`).
""",
"""when the program is linked (`+#pragma weak pub = f+` lets another file call a `static` function `f`). And every `#pragma pack` there: compilers
  read some of its forms differently, so a structure could have another layout than the one verified.
""")])
