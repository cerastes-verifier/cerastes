exec(open('lost.py').read().split("jobs = []")[0])
BODIES = [
 ('bound local', 'char b[{E}]; (void)b;'),
 ('bound static local', 'static char b[{E}]; (void)b;'),
 ('bound typedef local', 'typedef char T_[{E}]; T_* t = 0; (void)t;'),
 ('enumerator, local', 'enum L {{ A = {E} }}; L e = A; (void)e;'),
 ('case label', 'switch (x) {{ case {E}: break; default: break; }}'),
 ('initializer, static local', 'static unsigned long s = {E}; (void)s;'),
 ('initializer, auto variable', 'unsigned long z = {E}; (void)z;'),
 ('static_assert, block', 'static_assert({E} > 0, "");'),
 ('bound member of local struct', 'struct L {{ char m[{E}]; }}; L l; (void)l;'),
 ('constexpr local', 'constexpr unsigned long z = {E}; (void)z;'),
 ('malloc argument', 'void* m = malloc({E}); (void)m;'),
 ('typeof declaration', '__typeof__({O}) v = 0; (void)v;'),
 ('decltype declaration', 'decltype({O}) v = 0; (void)v;'),
 ('check annotation', 'CERASTES_CHECK({E} > 0);'),
]
res=[]
os.makedirs(WORK+'/probes', exist_ok=True)
n=0
for name, body in BODIES:
    for dep in ('dependent', 'non-dependent'):
        for tkind in ('function template', 'class template member'):
            x = 'x' if dep=='dependent' else 'g_x'
            O = '_Generic(%s, int: 12345, default: 0L)' % x
            E = 'sizeof(%s)' % O
            b = body.format(E=E, O=O)
            pre = '#include <cerastes.h>\n' if 'CERASTES_' in b else ''
            pre += 'int g_x;\nextern "C" void* malloc(unsigned long);\n'
            if tkind=='function template':
                src = pre + 'template<class U> void f(U x) {\n    %s\n}\ntemplate void f<int>(int);\n' % b
            else:
                src = pre + 'template<class U> struct C {\n    void f(U x) {\n    %s\n    }\n};\ntemplate struct C<int>;\n' % b
            path = '%s/probes/M%03d.cpp' % (WORK, n); n+=1
            open(path,'w').write(src)
            rc,out = run_il(path,'cpp')
            open('%s/il/M%03d.il'%(WORK,n-1),'w').write(out)
            errs = [l for l in out.split('\n') if re.search(r'line \d+[^:]*: error|Segmentation',l)]
            marks,sizeofs,chains = analyse(out,'generic') if rc==0 else ([],[],[])
            res.append(('M%03d'%(n-1), name, dep, tkind, rc, len(marks), repr(sizeofs), ' || '.join(chains)))
with open(WORK+'/raw-template.tsv','w') as f:
    f.write('probe\tcontext\tdependence\ttemplate\trc\tmarks\tsizeof_nodes\tchains\n')
    for r in res:
        f.write('\t'.join(map(str,r))+'\n')
for r in res:
    print(r[0], r[1],'|',r[2],'|',r[3],'| rc',r[4],'marks',r[5],r[6],'|',r[7])
