import sys,os
a,b=sys.argv[1],sys.argv[2]
names=sorted(os.listdir(a)); assert names==sorted(os.listdir(b))
n=0
for f in names:
    A=open(os.path.join(a,f)).read().split('\n'); B=open(os.path.join(b,f)).read().split('\n')
    A=A[1:]; B=B[1:]   # line 1 is the command (binary path differs)
    assert A[0].startswith('# exit') and B[0].startswith('# exit')
    if A!=B:
        n+=1
        print("FILE",f)
        assert len(A)==len(B),"line count differs"
        for x,y in zip(A,B):
            if x!=y:
                print("  OLD:",x); print("  NEW:",y)
print("files",len(names),"differing",n)
