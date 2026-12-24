import os, subprocess, re
S='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s3'
K='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-c'
env=dict(os.environ, EDG_BASE=K+'/bases/docker/dev-env/gcc')
# (label, langs, prelude, ghost decl, real uses at file scope, real uses in the block form, scopes)
P = [
 ('two declarators', 'c cpp', '', 'int a, *b', '(void)a; (void)b;', None),
 ('two declarators, init', 'cpp', '', 'auto a = 1, b = 2', '(void)a; (void)b;', None),
 ('function declarator beside', 'c cpp', '', 'int a, f(void)', '(void)a; (void)f;', None),
 ('anonymous union (static)', 'c cpp', '', 'static union { int u; float w; }', '(void)u; (void)w;', None),
 ('anonymous union', 'c cpp', '', 'union { int u; float w; }', '(void)u; (void)w;', None),
 ('unnamed struct with bit-field', 'c cpp', '', 'struct { int bf : 3; } v', '(void)v;', None),
 ('tag beside variable', 'c cpp', '', 'struct S1 { int m; } v', '(void)v; struct S1 q; (void)q;', None),
 ('forward tag by pointer', 'c cpp', '', 'struct S2 *p', '(void)p; struct S2 *q; (void)q;', None),
 ('tag in function pointer return', 'c cpp', '', 'struct S3 *(*fp)(void)', '(void)fp; struct S3 *q; (void)q;', None),
 ('tag in function pointer param', 'c cpp', '', 'void (*fp)(struct S4 *)', '(void)fp; struct S4 *q; (void)q;', None),
 ('tag in pointer to array', 'c cpp', '', 'struct S5 (*pa)[2]', '(void)pa;', None),
 ('tag in function param (definition)', 'c cpp', '', 'void f(struct S6 *p) { }', 'struct S6 *q; (void)q;', None),
 ('tag in return type (definition)', 'c cpp', '', 'struct S7 *f(void) { return 0; }', 'struct S7 *q; (void)q;', None),
 ('trailing return tag', 'cpp', '', 'auto f() -> struct W1 * { return nullptr; }', 'struct W1 *q; (void)q;', None),
 ('enum beside variable', 'c cpp', '', 'enum E1 { K1 } e', '(void)e; (void)K1;', None),
 ('unnamed enum beside variable', 'c cpp', '', 'enum { K2 } e', '(void)e; (void)K2;', None),
 ('enum in sizeof', 'c', '', 'int s = sizeof(enum { K3 })', '(void)s; (void)K3;', None),
 ('struct in sizeof', 'c', '', 'int s = sizeof(struct S8 { int a; })', '(void)s; struct S8 q; (void)q;', None),
 ('enum in array bound', 'c', '', 'int arr[sizeof(enum { K4 })]', '(void)arr; (void)K4;', None),
 ('compound literal tag', 'c', '', 'int *s = &(struct S9 { int a; }){1}.a', '(void)s; struct S9 q; (void)q;', None),
 ('extern variable', 'c cpp', '', 'extern int w', '(void)w;', None),
 ('static variable', 'c cpp', '', 'static int w2 = 0', '(void)w2;', None),
 ('function pointer parameter name', 'c cpp', '', 'void (*fp)(int zz)', '(void)fp; (void)zz;', None),
 ('deduced auto pointer', 'c cpp', 'int g9;', 'auto *p = &g9', '(void)p;', None),
 ('variable template', 'cpp', '', 'template<class T> T vt = 0', '(void)vt<int>;', None),
 ('lambda with template', 'cpp', '', 'auto l = []<class T>(T) { }', '(void)l;', None),
 ('lambda local types', 'cpp', '', 'int y = [] { struct L1 { int a; }; return 0; }()', '(void)y; L1 q; (void)q;', None),
 ('new-type in initializer', 'cpp', '', 'auto *p = new struct N9', '(void)p; struct N9 *q; (void)q;', None),
 ('placeholder _', 'cpp26', '', 'int _ = 0', '(void)_;', None),
 ('two placeholders', 'cpp26', 'int _ = 5;', 'int _ = 0', '(void)_;', None),
 ('structured binding', 'cpp', 'int arr[2];', 'auto [c, d] = arr', '(void)c; (void)d;', None),
 ('structured binding const ref', 'cpp', 'int arr[2];', 'const auto& [c, d] = arr', '(void)c; (void)d;', None),
 ('structured binding, static', 'cpp', 'int arr[2];', 'static auto [c, d] = arr', '(void)c; (void)d;', None),
 ('decltype(auto)', 'cpp', 'int g9;', 'decltype(auto) r = (g9)', '(void)r;', None),
 ('implicit function in ghost code', 'c', '', 'int y = sizeof(nf(1))', '(void)y; (void)nf;', None),
 ('block extern in ghost body', 'c cpp', '', 'void f(void) { extern int be(void); }', '(void)be;', None),
]
def run(src, lang, std):
    d=S+'/c/nm'
    f=d+'/t.'+('c' if lang=='c' else 'cpp')
    open(f,'w').write(src)
    o=['--clang_version=210108', std, '--no_code_gen','--no_wrap_diagnostics','-DINCLUDE_EDG_TEST_ATTRIBUTES']
    p=subprocess.run([S+'/c/'+os.environ.get('BIN','stock/bin')+'/cpfe']+o+[f],capture_output=True,text=True,env=env,cwd=d)
    errs=[re.sub(r'^"[^"]*", line (\d+): error(?: #[\w-]+)?: ',r'L\1 ',l) for l in (p.stdout+p.stderr).split('\n') if re.search(r': error',l)]
    return p.returncode, errs
def short(errs):
    out=[]
    for e in errs:
        e=e.replace('spec-only code must be a declaration of variables, an expression or a function definition','BADFORM')
        e=e.replace("is spec-only: its name can only be used in spec-only code","NAME")
        e=e.replace("spec-only code would declare","WOULD-DECLARE").replace("in a scope that code can see: spec-only code can only declare a tag in a function that it defines","(tag)").replace("in a scope that code can see: spec-only code can only declare an enumerator in a function that it defines","(enum)")
        out.append(e[:110])
    return ' | '.join(out)
for label,langs,pre,decl,use,_ in P:
    for lang in langs.split():
        std={'c':'--c23','cpp':'--c++20','cpp26':'--c++26'}[lang]
        L='c' if lang=='c' else 'cpp'
        # namespace/file scope: the ghost declaration alone, then with real uses
        g='[[edg::r_ghost(%s)]];' % decl
        wrap=(lambda s: s) if L=='c' else (lambda s: 'namespace N {\n%s\n}' % s)
        rc,errs=run(pre+'\n'+wrap(g+'\nvoid use(void) { %s }' % use)+'\n', L, std)
        print('%-34s %-5s file : %s' % (label, lang, ('rc=%d ' % rc)+short(errs)))
        rc,errs=run(pre+'\nvoid use(void) {\n%s\n%s\n}\n' % (g, use), L, std)
        print('%-34s %-5s block: %s' % (label, lang, ('rc=%d ' % rc)+short(errs)))
