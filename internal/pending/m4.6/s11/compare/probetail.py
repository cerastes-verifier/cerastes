import oracle,model,tempfile,os
d=os.path.abspath(tempfile.mkdtemp(dir='.'))
heads={'else-taken':('#if 1\n','#endif\n'),'else-untaken':('#if 0\n','#endif\n'),'endif-live':('#if 1\n',''),'endif-skip':('#if 0\n',''),'ifdef-live':('','#endif\n'),
 'ifndef-live':('','#endif\n'),'if0-nested':('#if 0\n','#endif\n#endif\n'),'elif-after-taken':('#if 1\n','#endif\n'),'elifdef-taken':('#if 1\n','#endif\n'),'undef-live':('',''),
 'undef-skip':('#if 0\n','#endif\n'),'else-skip':('#if 0\n','#endif\n'),'line-live':('',''),'include-live':('',''),'pragma-once-h':('',''),'ident':('',''),'unknown-skip':('#if 0\n','#endif\n'),
 'elif-untaken-after':('#if 0\n','#endif\n'),'if-skip':('#if 0\n','#endif\n#endif\n'),'define-skip':('#if 0\n','#endif\n'),'error-skip':('#if 0\n','#endif\n'),'warning-skip':('#if 0\n','#endif\n'),'null':('',''),'if-live':('','#endif\n')}
dirs={'else-taken':'#else','else-untaken':'#else','endif-live':'#endif','endif-skip':'#endif','ifdef-live':'#ifdef Z','ifndef-live':'#ifndef Z','if0-nested':'#if 0','elif-after-taken':'#elif','elifdef-taken':'#elifdef Z',
 'undef-live':'#undef Z','undef-skip':'#undef Z','else-skip':'#else','line-live':'#line 3','include-live':'#include <stddef.h>','pragma-once-h':'#pragma foo','ident':'#ident "a"','unknown-skip':'#foo',
 'elif-untaken-after':'#elif 1','if-skip':'#if','define-skip':'#define Z','error-skip':'#error','warning-skip':'#warning','null':'#','if-live':'#if 1'}
for name,(pre,post) in heads.items():
    for tail in [' R"(', "''R\"(", ' x R"(', " '", ' "']:
        a=pre+dirs[name]+tail+'\n'+post+'int M_1 = 1;\n//)"\nint M_2 = 2;\n'
        p=d+'/t.cpp'; open(p,'w').write(a)
        t=oracle.three(p,d); m=model.check(a.encode(),True)
        s=['rej' if v is None else ','.join(v) or '-' for v in t]
        if t[0] is None and t[1] is None and t[2] is None: continue
        flag='DIVERGENT' if oracle.divergent(t) else ''
        print('%-20s %-10r edg=%-8s gcc=%-8s clang=%-8s model=%s %s'%(name,tail,*s,'acc' if m is None else 'ref',flag + (' HOLE' if flag and m is None else '')))
