import re,collections
src=open('src/backend/encode.cpp').read().split('\n')
funcs={}
for l in open('build/m4.5e1e2f/e2_funcs.txt'):
    n,f=l.rstrip('\n').split('\t',1); funcs[int(n)]=f
funcs.update({178:'describe_operation',180:'describe_operation',182:'describe_operation'})
for n in (29269,29302,29351,29526): funcs[n]='Encoder::struct_info'
for n in (10341,): funcs[n]='vir_struct_has_array'
S='swap to M8'; E4='swap to M4.5e4'; ST='stays M4.5e2'; TH='two homes: left, listed'; UN='no row names it: left, listed'
# line -> (forms, theme, home, action, confidence)
T={
178:('pointer arithmetic `p + i`','(a)','M4.5e2',ST,'clear'),
180:('pointer arithmetic `p - i`','(a)','M4.5e2',ST,'clear'),
182:('pointer difference `p - q`','(a)','M4.5e2',ST,'clear'),
1547:('a second index or a row under a binder as the pointer argument','(d) Part F family','M8',S,'clear'),
1569:('an element `x[i]` in a contract of a loaded pointer or the result','none named ((c)-rest by analogy: bases other than a parameter)','M8 (proposed)',UN,'unclear'),
1687:('`cerastes_old` of a matrix-member cell (question 346)','(e) 383/377/381 with 346','M8',S,'clear'),
1728:('an index that reads memory in a contract','none named ((d)-rest "applications in ... indexes" or (c)-rest "reads memory")','M8 (proposed)',UN,'unclear'),
1740:('an index form other than `i`, `i + c`, `i - c` under a binder','(d) rest: index forms other than i +- c','M8',S,'clear'),
1812:('element structure whose array member is not direct (question 382)','(e) 382','M8',S,'clear'),
1835:('range element whose array member is not direct (question 382)','(e) 382','M8',S,'clear'),
2030:('a second index or a row under a binder (code position)','(d) Part F family','M8',S,'clear'),
2155:('an index form other than `i`, `i + c`, `i - c`','(d) rest: index forms','M8',S,'clear'),
2211:('a range on part of a global array in a contract (`owns_range(g, n)`)','(c) rest: range base is a global','M8',S,'clear'),
2266:('a range on part of an array member in a contract (`owns_range(p->a, n)`)','(c) rest: range base is a member','M8',S,'clear'),
2303:('a row of an array of arrays as the base of a range','(c) rest (range base; a row is not named literally)','M8',S,'inferred'),
2311:('a row as the pointer argument of a quantifier (`m[r]`)','(d) Part F family: a row as the argument','M8',S,'clear'),
2433:('an index that reads memory in a contract','none named (see 1728)','M8 (proposed)',UN,'unclear'),
4977:('marker on a pointer to a structure with an array member of structures/arrays (348)','(e) 348','M8',S,'clear'),
4987:('marker (`uninit`...) on a pointer to a row of arrays: "a marker over rows is not built"','none named ((e) array shapes by analogy to 383)','M8 (proposed)',UN,'unclear'),
5567:('marker over `owns_range`/`reads_range` of structures with an array member (383)','(e) 383','M8',S,'clear'),
5758:('`owning(n)` with an argument on a function: an owned range beyond a parameter','(b) owning(n) beyond parameters','M4.5e2',ST,'clear'),
5781:('marker on a function returning a pointer to a structure with aggregate array member (348)','(e) 348','M8',S,'clear'),
7274:('a call in the guard of a permission atom','(d) rest: applications in guards','M8',S,'clear'),
8065:('an application under `old`','(d) rest: `old` of an application','M8',S,'clear'),
8074:('an application where no memory may be read (count, element index, trailing forall argument)','(d) rest: applications in guards, counts and indexes','M8',S,'clear'),
8107:('a call in a check/invariant whose function reads pointer elements (`T **`)','(d) rest (inventory (d); no row exact)','M8',S,'inferred'),
8136:('a pointer argument that is not a bare parameter/variable/named array (`&a[1]`, `&x`)','(d) pointer-shaped: base forms `&a[1]` (`&x` not named by the table)','M4.5e2',ST,'inferred'),
8217:('an argument that reads memory for a parameter the quantifier takes','(d) rest: memory-reading arguments','M8',S,'clear'),
8232:('pointer argument: `&a[1]`, `p + 1` (stay) and a loaded pointer, the result (memory-reading: M8)','(d) pointer-shaped + (d) rest','M4.5e2 and M8',TH,'clear'),
8234:('pointer argument: `&a[1]`, `p + 1` and a loaded pointer','(d) pointer-shaped + (d) rest','M4.5e2 and M8',TH,'clear'),
10009:('an address into a global array that is not its decay (`&g[k]`, `g + k`) as an initializer','(a) address with an offset as a global initializer','M4.5e2',ST,'clear'),
10032:('the address of an array member or of one of its elements as an initializer','(a) (inventory (a))','M4.5e2',ST,'inferred'),
10043:('an address that is not exactly `&g` (pointer arithmetic or a subobject)','(a)','M4.5e2',ST,'clear'),
10427:('element structure with a non-direct array member (382)','(e) 382','M8',S,'clear'),
12610:('an ordering comparison of pointers','(a)','M4.5e2',ST,'clear'),
12868:('contract place through a heap read, structure with aggregate array member (348)','(e) 348','M8',S,'clear'),
12869:('contract place through a pointer member of a by-value structure (348, seventh route)','(e) 348','M8',S,'clear'),
12899:('a place through a pointer read from an element of a pointer parameter','(c) rest: a place through a pointer read from an element','M8',S,'clear'),
12920:('a place through a load of a quantifier\'s pointer argument (`**pp`)','(d) rest: memory-reading arguments (inventory (d))','M8',S,'inferred'),
12936:('a contract place that is an element place (`&p[i]`, `p + i`)','(c) pointer-shaped: an element\'s address in a contract','M4.5e2',ST,'clear'),
13535:('an atom on one element: a member of an element of a pointer parameter (`p[i].x`)','(c) pointer-shaped: an atom on one element','M4.5e2',ST,'clear'),
13605:('an atom on one element `owns(p[i])`; `*local`','(c) pointer-shaped: an atom on one element','M4.5e2',ST,'clear'),
13738:('a range atom written in a loop invariant','(c) pointer-shaped: a range atom written in an invariant','M4.5e2',ST,'clear'),
13792:('a range of the result, a global, a member, a loaded pointer or a place (token twice, same line)','(c) rest: range bases','M8',S+' (both tokens)','clear'),
13807:('same text as 13792 (second spec_range_atom site; token twice)','(c) rest: range bases','M8',S+' (both tokens)','clear'),
13864:('a range count that reads memory','(c) rest: a count that reads memory','M8',S,'clear'),
13950:('an atom on one element in a loop invariant','(c) pointer-shaped: an atom on one element','M4.5e2',ST,'clear'),
13970:('written atom on an array member of structures/arrays (348)','(e) 348','M8',S,'clear'),
13982:('written `reads` of an array part in a loop invariant','(c) rest: written reads atoms (355)','M8',S,'inferred'),
13996:('written atom reached through memory/global pointer/address-taken local','(c) rest: written atoms (inventory (c) rest)','M8',S,'inferred'),
14004:('written atom on an array member of a structure that also has an aggregate array member (348)','(e) 348','M8',S,'clear'),
14023:('invariant atom of "a local or an element"','a local: none named; an element: (c) pointer-shaped (stays)','M4.5e2 (element) / none (local)',UN,'unclear'),
14115:('written atom under a condition that reads memory','(c) rest: memory-reading guards on written atoms (355)','M8',S,'clear'),
14551:('quantifier pointer argument element: `&a[1]`, `p + 1` (stay) and a loaded pointer, the result (M8)','(d) pointer-shaped + (d) rest','M4.5e2 and M8',TH,'clear'),
14552:('same, in a check/invariant; also "a structure\'s member: M4.5e1e2" (second token on the line is not M4.5e2)','(d) pointer-shaped + (d) rest','M4.5e2 and M8',TH,'clear'),
14567:('`*p` of a quantifier\'s array argument','(d) none exact (inventory (d))','M8 (proposed)',UN,'unclear'),
14845:('a quantifier\'s function that has a contract (question 265); text reads "M4.5e2 lifts it"','(d) rest: a forall naming a function with a contract','M8',S+' (text becomes "M8 lifts it")','clear'),
15017:('quantifier body shapes refused in invariant/check (question 259)','(d) rest: question 259\'s narrowings','M8',S,'clear'),
15292:('a quantifier pointer argument not a bare parameter (`&a[1]`)','(d) pointer-shaped: base form `&a[1]`','M4.5e2',ST,'clear'),
15359:('a quantifier argument that reads memory or names `cerastes_old` (question 248)','(d) rest: memory-reading arguments','M8',S,'inferred'),
15425:('quantifier function reads no element at index i, i+-c','(d) rest: index forms (inventory (d))','M8',S,'inferred'),
15436:('quantifier function with several read classes (decision 0061 item 7)','(d) rest: multi-class forms','M8',S,'clear'),
15448:('arithmetic on a read of a class other than the first (question 261)','(d) rest: multi-class forms (261)','M8',S,'clear'),
15690:('guarded range atom over structures with matrix member or matrix rows (question 397)','(e) question 397','M4.5e4',E4,'clear'),
15691:('guarded atom on a structure with a matrix member / aggregate array member (question 384)','(e) 384','M8',S,'clear'),
15809:('an `ensures` range with another count than the `requires` atom','(c) rest: re-counted `ensures` range','M8',S,'clear'),
15814:('an `ensures` range with no atom of that parameter in the `requires`','(c) rest: partnerless `ensures` range','M8',S,'clear'),
15848:('a permission given on an aggregate array member (348)','(e) 348','M8',S,'clear'),
15906:('a range atom\'s guard reads memory','(c) rest: a guard that reads memory','M8',S,'clear'),
16963:('marker/owning on a pointer to a structure with aggregate array member (348)','(e) 348','M8',S,'clear'),
17005:('`owning(n)` on a variable: an owned range beyond a parameter','(b) owning(n) beyond parameters','M4.5e2',ST,'clear'),
18782:('the address of an element `&p[e]` in a contract','(c) pointer-shaped: an element\'s address in a contract','M4.5e2',ST,'clear'),
20821:('allocation size not a constant (`n * sizeof(T)`): "until M4.5e2"','(b) heap arrays','M4.5e2',ST,'clear'),
20848:('allocation of other than `sizeof(T)` bytes: "until M4.5e2"','(b) heap arrays','M4.5e2',ST,'clear'),
20857:('`malloc`-family of a structure with aggregate array member (348)','(e) 348','M8',S,'clear'),
20871:('`calloc` block over the clause cap (quantified zero line)','(b) heap arrays: calloc quantified zero line (354)','M4.5e2',ST,'clear'),
21009:('heap call of a structure with aggregate array member (348)','(e) 348','M8',S,'clear'),
21092:('block atom of a pointer to a structure with aggregate array member (348)','(e) 348','M8',S,'clear'),
21116:('`owns_block` of something that is not a parameter/global/result (a local or an element)','(b) owns_block of an element','M4.5e2',ST,'clear'),
21186:('block atom in a loop invariant, aggregate array member (348)','(e) 348','M8',S,'clear'),
21204:('`owns_block` in a loop invariant (a local or an element)','(b) owns_block of an element','M4.5e2',ST,'clear'),
29269:('`owning(n)`, an owned range (three tokens: the range, an array member, a member that points to structures)','(b) owning(n) beyond parameters','M4.5e2',ST+' (all three)','clear'),
29302:('`owning` on a member pointing to a structure with aggregate array member (348)','(e) 348','M8',S,'clear'),
29351:('`ref_to_uninit` on a member, same (348)','(e) 348','M8',S,'clear'),
29526:('a structure with aggregate array member and an owning/ref_to_uninit member (348, 293)','(e) 348','M8',S,'clear'),
}
hits=[i+1 for i,l in enumerate(src) if 'M4.5e2' in l]
out=['# repoint-table.md (edg-backend, Task 2 Step A; read only, no edit made)','','Base 8ae0d0f2; `git grep -n M4.5e2 -- src/backend/encode.cpp` = %d lines.'%len(hits),'',
'Columns: line; enclosing function; literal / comment; text; forms that reach it; theme of plan.md\'s table; home; action; confidence ("inferred" = the table names the family but not this exact form).','',
'## encode.cpp','','| line | function | kind | text | forms | theme | home | action | conf |','|---|---|---|---|---|---|---|---|---|']
cnt=collections.Counter(); toks=0
comments=[]
for h in hits:
    l=src[h-1].strip()
    kind='comment' if l.startswith('//') else 'literal'
    if kind=='comment':
        comments.append(h)
        t=l[:80]
        out.append(f'| {h} | {funcs.get(h,"?")[:40]} | comment | `{t}...` | | | | comment: not touched | |'.replace('|',"|",1))
        cnt['comment: not touched']+=1
        continue
    forms,theme,home,act,conf=T[h]
    m=re.search(r'"([^"]*M4\.5e2[^"]*)',l) 
    t=(m.group(1) if m else l)[:60]
    t=t.replace('|','/')
    out.append(f'| {h} | {funcs.get(h,"?")[:40].replace("|","/")} | literal | `...{t[-60:]}` | {forms} | {theme} | {home} | {act} | {conf} |')
    cnt[act.split(' (')[0]]+=1
missing=[h for h in hits if src[h-1].strip().startswith('//')==False and h not in T]
out+=['','## Counts (lines; two lines carry the token twice or three times)','']
for k,v in sorted(cnt.items()): out.append(f'- {k}: {v}')
out.append(f'- total lines: {sum(cnt.values())}')
open('build/m4.5e1e2f/repoint-table.md','w').write('\n'.join(out)+'\n')
print(cnt, 'missing',missing)
