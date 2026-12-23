import oracle,model,tempfile,os,sys
d=os.path.abspath(tempfile.mkdtemp(dir='.'))
ctx={'endif':('#if 1\n#endif ',''),'pragma':('#pragma foo ',''),'skipline':('#if 0\n','#endif\n'),'define':('#define X ',''),'if0':('#if 0\n#else ','#endif\n'),'warning':('#warning ',''),'line':('#line 3 ',''),'cmt':('// ','')}
tails=['\'\'R"(', 'L\'\'R"(', 'u8\'\'R"(', 'u\'\'R"(', 'U\'\'R"(', '\'ab\'R"(', '\'é\'R"(', 'u8\'é\'R"(', '\'\\q\'R"(', '\'\\x\'R"(', '\'\\U00110000\'R"(', '\'\\u12\'R"(', '\'\\400\'R"(', 'u\'ab\'R"(', 'u\'\\U0001F600\'R"(', '"\\q"R"(', '"\\x"R"(', '"\\u12"R"(', '\'\\0ab\'R"(', '\'abcdefg\'R"(', '""R"(', 'L""R"(', '\'\\ud800\'R"(', '"\\ud800"R"(', 'u8"\\xff"R"(', '\'\\N{x}\'R"(', '"a"R"(', '\'a\'R"(', '\'\'_R"(', 'L\'\'_R"(', 'u8\'\'_R"(', 'u\'\'_R"(', 'U\'\'_R"(']
res=[]
for c,(pre,post) in ctx.items():
    for t in tails:
        a=pre+t+'\n'+post+'int M_1 = 1;\n//)"\n//)x"\nint M_2 = 2;\n'
        p=d+'/t.cpp'; open(p,'w').write(a)
        tr=oracle.three(p,d); m=model.check(a.encode(),True)
        s=['rej' if v is None else ','.join(v) or '-' for v in tr]
        if oracle.divergent(tr):
            print('%-9s %-12r edg=%-8s gcc=%-8s clang=%-8s model=%s'%(c,t,*s,'acc HOLE' if m is None else 'ref'))
