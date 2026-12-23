import sys
p = sys.argv[1]
s = open(p).read()
def rep(a, b):
    global s
    assert s.count(a) == 1, (s.count(a), a[:90]); s = s.replace(a, b)
rep("(a compiler-generated cast between two pointer types, which C adds with a warning only, is never read through)", "(another pointee type is the front end's error in cerastes's configuration, and a compiler-generated cast between two pointer types is never read through)")
rep("(`*n`; `*&*n` is that node), never from its lowered form: `n[0]`,", "(`*n`; in C `*&*n` is folded to that node, in C++ it is kept and refused), never from its lowered form: `n[0]`,")
i = s.index("    *One clause list at a time:*"); j = s.index("*Which cell:*", i)
s = s[:i] + """    *One clause list at a time:* a list with the place instance holds `owns(*n)` before it. **The other list may hold the same `owns(*n)` alone**: unguarded, once, with no instance of any predicate beside it (amends 0069 item 4, whose reason, two liveness lines on one cell, is about one state; two lists are two states). So a function can make a list at `*n` (`requires(owns(*n))`, `ensures(owns(*n) && nodes(*n))`) and give one
    up (`requires(owns(*n) && nodes(*n))`, `ensures(owns(*n) && *n == NULL)`). In such a list a bare `g(*n)` is refused. No other atom stands in either list. """ + s[j:]
open(p, 'w').write(s)
