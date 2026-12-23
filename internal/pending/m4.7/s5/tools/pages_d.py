"""Part D: the chapter's place in the navigation and the index. Run once."""
import sys
W = sys.argv[1] + '/doc/modules/ROOT/'
s = open(W + 'nav.adoc').read(); a = "* xref:tutorial/strings.adoc[Strings]\n"; assert s.count(a) == 1
open(W + 'nav.adoc', 'w').write(s.replace(a, a + "* xref:tutorial/function-pointers.adoc[Function pointers]\n"))
p = W + 'pages/tutorial/strings.adoc'; s = open(p).read(); a = "with VeriFast's own comments beside each change.\n"; assert s.count(a) == 1
open(p, 'w').write(s.replace(a, a + "\nThe next chapter, xref:tutorial/function-pointers.adoc[Function pointers], passes functions to functions.\n"))
p = W + 'pages/tutorial/index.adoc'; s = open(p).read(); a = "  constant tables, a string changed in place, `<string.h>`, a copy on the heap and\n  the program's arguments.\n"; assert s.count(a) == 1
open(p, 'w').write(s.replace(a, a + """. xref:tutorial/function-pointers.adoc[Function pointers]: a contract on a function type, functions
  that satisfy it, a callback in a structure, a table of functions, and a list filtered by a
  callback through a pointer to its first link.
"""))
