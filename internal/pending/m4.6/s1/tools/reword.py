import sys
p='src/backend/encode.cpp'
L=open(p).read().split('\n')
E={
603:("waits for M4.6)","waits for S15)"),
630:("const objects come with M4.6,","const objects: S15,"),
658:("(M4.6); a row of","(S15); a row of"),
737:("(M4.6).  A rejected","(S15).  A rejected"),
757:("const objects come with M4.6,","const objects: S15,"),
14019:("a string\n","") ,
}
del E[14019]
E.update({
14019:("a string\x00","")})
del E[14019]
E[14019]=("literal and a compound literal stay as they were (M4.6)","literal (S15) and a compound literal (M8) stay as they were")
E.update({
15138:("of a string literal or of a constant (M4.6)","of a string literal (M4.6) or of a constant (S15)"),
15166:("as cells come with M4.6,","as cells: S15,"),
16947:("(const objects as cells come with M4.6, decision","(a `const` array: M4.6; other `const` objects: S15, decision"),
23918:("const objects come with M4.6,","const objects: S15,"),
23963:("(M4.6, decision 0063 item 12)","(M8, decision 0063 item 12)"),
24044:("M8 and M4.6,","M8,"),
24111:("const objects come with M4.6,","const objects: S15,"),
24516:("a `const` array, M4.6;","a `const` array, S15;"),
24746:("as cells come with M4.6,","as cells: S15,"),
28253:("`const` objects are M4.6)","`const` objects: S15)"),
28464:("`const` objects are M4.6)","`const` objects: S15)"),
31224:("waits for M4.6;","waits for S15;"),
31229:("const objects come with M4.6,","const objects: S15,"),
39191:("const objects come with M4.6,","const objects: S15,"),
39317:("names M4.6)","names S15)"),
39323:("const objects come with M4.6,","const objects: S15,"),
})
for n,(a,b) in sorted(E.items()):
    l=L[n-1]
    assert l.count(a)==1,(n,l)
    L[n-1]=l.replace(a,b)
open(p,'w').write('\n'.join(L))
