import pickle,re,collections,sys
from common import *
table=pickle.load(open(WORK/'agg.pickle','rb'))
pair=tuple(sys.argv[1].split(':'))
for st in sys.argv[2].split(','):
    names=sorted(n for n,d in table.items() if st in d.get(pair,{}))
    cat=collections.defaultdict(list)
    for n in names:
        if re.match(r'_{1,2}(mm|MM|m_|m\d|tile|MM256|mm256|mm512)',n) or re.match(r'_(k|cvt|cvtu|cvtsh|load|store|bzhi|blsi|blsr|tz|lz|bextr|bsf|bsr|popc|ror|rol|wr|rd|lrot|bswap|bit_|x)',n) and st in ('fe','cc','text'): k='intrinsic'
        elif re.match(r'__(AVX|SSE|MMX|FMA|BMI|XSAVE|F16C|SHA|AES|RDRND|PRFCHW|AMX|APX|EVEX)\w*_H$|__\w*INTRIN\w*_H\w*$|_\w*INTRIN_H\w*$|__\w*INTRIN\w*$',n): k='intrinsic-guard'
        elif re.match(r'(_{1,2}[A-Z0-9_]+_H_*$)|(_[A-Z0-9_]+_H\b)',n): k='include-guard'
        elif not n.startswith('_'): k='public'
        else: k='reserved'
        cat[k].append(n)
    print('==',st,len(names),{k:len(v) for k,v in cat.items()})
    for k,v in cat.items():
        print('  ',k,len(v),' '.join(v[:int(__import__("os").environ.get("N","150"))]))
