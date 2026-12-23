import re,sys,os,glob,json
E=os.path.dirname(os.path.abspath(__file__))
lst=[l.split() for l in open(E+'/list_raw.txt')]
AE={n:g for g,n in lst if g in 'ABCDE'}
def table(path):
    d={}
    for l in open(path):
        l=l.rstrip('\n')
        m=re.match(r'#define (\w+)(\([^)]*\))?\s?(.*)$',l)
        if m: d[m.group(1)]=(m.group(2) or '',m.group(3).strip())
    return d
KW={'unsigned','signed','long','short','int','char','double','float','void','_Bool','bool','wchar_t','char8_t','char16_t','char32_t','_Float16','__bf16','__int128','_BitInt'}
def canon_type(b):
    t=b.replace('(','').replace(')','').split()
    if t and all(x in KW for x in t):
        if 'char' not in t: t=[x for x in t if x!='signed']
        if len(t)>1 or t==['int']:
            t2=[x for x in t if x!='int']
            t=t2 or ['int']
        return 'T:'+' '.join(sorted(t))
    return None
def numeval(b):
    s=b.strip()
    while s.startswith('(') and s.endswith(')') and balanced(s[1:-1]): s=s[1:-1].strip()
    s2=re.sub(r'\b(0[xX][0-9a-fA-F]+|\d+)([uUlL]+)\b',r'\1',s)
    s2=re.sub(r'\b(\d+\.?\d*(?:[eE][+-]?\d+)?|\.\d+(?:[eE][+-]?\d+)?)[fFlL]\b',r'\1',s2)
    s2=re.sub(r'\b(0[xX][0-9a-fA-F.]+[pP][+-]?\d+)[fFlL]\b',r'\1',s2)
    if re.fullmatch(r'0[xX][0-9a-fA-F.]+[pP][+-]?\d+',s2.strip()):
        try: return 'N:%r'%float.fromhex(s2.strip())
        except: pass
    if re.fullmatch(r'[\d\sxXa-fA-F+\-*/()<>~&|^%]+',s2) and re.search(r'\d',s2):
        try:
            v=eval(s2.replace('/','//'),{}) if not re.search(r'[.]',s2) else None
            if v is not None: return 'N:%d'%v
        except Exception: pass
    if re.fullmatch(r'-?\d+\.\d*(?:[eE][+-]?\d+)?|-?\.\d+(?:[eE][+-]?\d+)?|-?\d+[eE][+-]?\d+',s2):
        return 'N:%r'%float(s2)
    return None
def balanced(s):
    d=0
    for c in s:
        if c=='(': d+=1
        elif c==')':
            d-=1
            if d<0: return False
    return d==0
def norm(params,body):
    b=re.sub(r'\s+',' ',body).strip()
    if params:
        ps=[p.strip() for p in params[1:-1].split(',')]
        for i,p in enumerate(ps):
            if p: b=re.sub(r'\b'+re.escape(p)+r'\b','$%d'%i,b)
    r=canon_type(b)
    if r: return r
    r=numeval(b)
    if r: return r
    b=re.sub(r'\s*([-+*/<>=!&|^,(){}\[\]?:;~%])\s*',r'\1',b)
    while b.startswith('(') and b.endswith(')') and balanced(b[1:-1]): b=b[1:-1]
    return 'S:'+b
USER={'_GNU_SOURCE','_DEFAULT_SOURCE','_POSIX_C_SOURCE','_XOPEN_SOURCE','NDEBUG','_LIBCPP_HARDENING_MODE','_GLIBCXX_ASSERTIONS','__USE_GNU','__USE_MISC','__USE_ISOC11','__USE_ISOC95','__USE_ISOC99','__USE_ISOC23','__USE_POSIX','__USE_POSIX2','__USE_POSIX199309','__USE_POSIX199506','__USE_XOPEN2K','__USE_XOPEN2K8','__USE_XOPEN2K8XSI','__USE_XOPEN2KXSI','__USE_XOPEN','__USE_XOPEN_EXTENDED','__USE_UNIX98','__USE_LARGEFILE','__USE_LARGEFILE64','__USE_FILE_OFFSET64','__USE_ATFILE','__USE_DYNAMIC_STACK_SIZE','__USE_TIME_BITS64','__USE_ISOCXX11','__USE_FORTIFY_LEVEL','_ATFILE_SOURCE','_POSIX_SOURCE','_LARGEFILE64_SOURCE','_FILE_OFFSET_BITS','_FILE_OFFSET_BITS','__GNU_LIBRARY__','__USE_XOPEN2K24','__USE_XOPEN2K8'}
def cls(n,mode):
    if n in AE: return 'a:'+AE[n]
    if n.startswith('__cpp_lib_') or n.startswith('__STDCPP_') or n.startswith('__cpp_'): return 'b:F'
    if re.fullmatch(r'__(MMX|SSE\w*|AVX\w*|FMA\w*|BMI\w*|POPCNT|LZCNT|F16C|AES|PCLMUL|MOVBE|RDRND|RDSEED|FSGSBASE|XSAVE\w*|SHA|VAES|VPCLMULQDQ|ADX|CLFLUSHOPT|CLWB|CX16|ABM|TBM|LWP|XOP|FXSR|PRFCHW|SAHF|WAITPKG|GFNI|CRC32|MWAITX|TSXLDTRK|\w*512\w*|AMX\w*|UINTR|HRESET|KL|WIDEKL|SERIALIZE|ENQCMD|PKU|RDPID|PTWRITE|SGX|RTM|HLE|AVXVNNI\w*|CLZERO|RDPRU|MOVDIR\w*|PCONFIG|PREFETCHWT1|SM3|SM4|APX\w*|EVEX\w*|MMX_WITH_SSE|SSE2_MATH|SSE_MATH|MFENTRY|SSE\d*_?\w*)__',n) or re.match(r'__ARM_',n): return 'b:G'
    if n in USER or n.startswith('_LIBCPP_HARDENING') : return 'd:user'
    return None
