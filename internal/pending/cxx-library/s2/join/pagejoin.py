# pagejoin.py <conflicted verifying.adoc>: M5b's entries, with this row's for the library's size, noexcept, noreturn; the gaps that either side closed are out
import sys,re
p=sys.argv[1]; s=open(p).read()
m=re.search(r'<<<<<<< [^\n]*\n(.*?)=======\n(.*?)>>>>>>> [^\n]*\n',s,re.S); assert m and s.count('<<<<<<< ')==1
ours,theirs=m.group(1),m.group(2)
def entry(t,start):
    i=t.index(start); j=t.find("\n* *",i+3); return t[i:] if j<0 else t[i:j+1]
size=entry(ours,"* *The size of a class of the pass:[C++] library*")
noex=entry(ours,"* *A computed `noexcept(...)` in a declaration*")
nore=entry(ours,"* *A function with `+__attribute__((noreturn))+`")
t=theirs.replace(entry(theirs,"* *The size of a class of the pass:[C++] library*"),size)
a=t.index("And in pass:[C++] a header of the library can bring in functions of the C library that the other library's does not"); e="can be another one in clang's build.\n"; b=t.index(e,a)+len(e)
gap=" The same holds for the way an ordinary macro is written, if your code pastes it with `+##+`: `INT_MAX` is `0x7fffffff` for GCC and `2147483647` for Clang.\n+\nIn pass:[C++] a header of the library can bring in functions of the C library that another library's does not (`toupper` behind `<stdexcept>` with pass:[libstdc++]), so a call of a function of yours with such a name depends on the library: cerastes judges it by the one that it reads (<<cxx-library>>).\n"
t=t[:a].rstrip(' ')+gap+t[b:]
if not t.endswith("\n"): t+="\n"
s=s[:m.start()]+t+noex+nore+s[m.end():]
open(p,'w').write(s)
