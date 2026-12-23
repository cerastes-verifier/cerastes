import os,re,json,collections
E=os.getcwd()
skip_dirs={'c++','bits','sys','linux','asm','asm-generic','gnu','drm','mtd','rdma','scsi','sound','video','xen','misc','net','netinet','netax25','netrom','netrose','netash','neteconet','netipx','nfs','protocols','rpc','arpa'}
ident=re.compile(r'[A-Za-z_]\w*')
dre=re.compile(r'^\s*#\s*(if|ifdef|ifndef|elif|elifdef|elifndef)\b(.*)$')
cnt=collections.Counter(); files=collections.defaultdict(set)
nfiles=0
for root,dirs,fs in os.walk('/usr/include'):
    rel=os.path.relpath(root,'/usr/include')
    top=rel.split('/')[0]
    dirs[:]=[d for d in dirs if not (root=='/usr/include' and d in skip_dirs) and d!='c++' and not d.startswith('x86_64-linux-gnu')]
    if root=='/usr/include':
        fs=[]  # top-level glibc headers excluded
    for f in fs:
        if not f.endswith(('.h','.hpp','.hh','.hxx','.inc','.tcc')): continue
        p=os.path.join(root,f)
        try: txt=open(p,errors='replace').read()
        except: continue
        nfiles+=1
        # join continuation lines
        txt=txt.replace('\\\n',' ')
        for line in txt.split('\n'):
            m=dre.match(line)
            if m:
                line2=re.sub(r'/\*.*?\*/|//.*','',m.group(2))
                for x in set(ident.findall(line2)):
                    cnt[x]+=1; files[x].add(top)
json.dump({k:[v,len(files[k])] for k,v in cnt.items()},open('wild.json','w'))
print(nfiles,len(cnt))
