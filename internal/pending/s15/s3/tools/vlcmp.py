import os,filecmp,sys
S='build/s15/s3/'; a=S+'base/vpr'; b=S+sys.argv[1]; n=d=m=0
for x,_,fs in os.walk(b):
    for f in fs:
        if not f.endswith(('.vpr','.map')): continue
        r=os.path.relpath(os.path.join(x,f),b); n+=1
        if not os.path.exists(f'{a}/{r}'): m+=1; print('not in base',r); continue
        if not filecmp.cmp(f'{a}/{r}',f'{b}/{r}',False): d+=1; print('differ',r)
print('vlibc fixture files compared',n,'differ',d,'not in base',m)
sys.exit(n==0 or d>0 or m>0)
