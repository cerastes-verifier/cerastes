"""Question 838: the page's sentence (after pages_836)."""
from pg import edit, P
edit(P + 'verifying.adoc', [(
"""it can be the function behind an operator (`+__divti3+`) or a `static` pass:[C++] function's own. A `register` variable""",
"""it can be the function behind an operator (`+__divti3+`) or a `static` pass:[C++] function's own. Nor may you define a function or a variable named as a function of the C library that a
  compiler calls by itself, such as `memmove` or `strlen`: it may write a call of `memmove` for a loop that shifts an array, and would call yours. A `register` variable""")])
