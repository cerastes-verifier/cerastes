import oracle,model,tempfile,os
d=os.path.abspath(tempfile.mkdtemp(dir='.'))
delims=['"','a"','R"','\\','a b',' ',')','@','$','`','é','\t','\x0c','\x0b','\x01','abcdefghijklmnop','abcdefghijklmnopq','a'*40,'*/','//','/*',"'",'<','??/','%:']
for dl in delims:
  for c,(pre,post,clo) in {'skip':('#if 0\nR"','#endif\n','#if 0\n)%s"\n#endif\n'),'live':('const char*s=R"','',')%s";\n'),'warn':('#warning R"','','//)%s"\n'),'pragma':('#pragma foo R"','','//)%s"\n')}.items():
    a=pre+dl+'(\n'+post+'int M_1 = 1;\n'+clo%dl+'int M_2 = 2;\n'
    p=d+'/t.cpp'; open(p,'w').write(a)
    tr=oracle.three(p,d); m=model.check(a.encode(),True)
    s=['rej' if v is None else ','.join(v) or '-' for v in tr]
    if oracle.divergent(tr) or (tr[0] is not None and (tr[1] is None or tr[2] is None)):
        print('%-7s %-22r edg=%-8s gcc=%-8s clang=%-8s model=%s'%(c,dl,*s,'acc' if m is None else 'ref'))
