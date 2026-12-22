import oracle,model,tempfile,os,sys
d=os.path.abspath(tempfile.mkdtemp(dir='.'))
ctx={'endif':('#if 1\n#endif ',''),'pragma':('#pragma foo ',''),'skipline':('#if 0\n','#endif\n'),'define':('#define X ',''),'if0':('#if 0\n#else ','#endif\n'),'warning':('#warning ',''),'line':('#line 3 ',''),'cmt':('// ','')}
tails=['"a"R"(','\'a\'R"(','""R"(','\'\'R"(','"a"_R"(','"a"u8R"(','"a"LR"(','R"(x)"R"(','"a" R"(','"a"sR"(','1R"(','1.R"(','$R"(','\'a\'u8\'','"a"L\'','L\'a\'R"(','u8"a"R"(',']R"(',')R"(','.R"(','<a>R"(','a\'\'R"(',"x'y'R\"(",'"a\\""R"(','/**/R"(','"a"/**/R"(','#R"(','##R"(','%:R"(','::R"(','+R"(','"a"R"x(','\\u00e9R"(','éR"(',"1'R\"(", "0x'R\"(", "'R\"('", '"R"(', 'R"R"(', 'RR"(', 'uR"(', 'u8uR"(', 'ULR"(']
res=[]
for c,(pre,post) in ctx.items():
    for t in tails:
        a=pre+t+'\n'+post+'int M_1 = 1;\n//)"\n//)x"\nint M_2 = 2;\n'
        p=d+'/t.cpp'; open(p,'w').write(a)
        tr=oracle.three(p,d); m=model.check(a.encode(),True)
        s=['rej' if v is None else ','.join(v) or '-' for v in tr]
        if oracle.divergent(tr):
            print('%-9s %-12r edg=%-8s gcc=%-8s clang=%-8s model=%s'%(c,t,*s,'acc HOLE' if m is None else 'ref'))
