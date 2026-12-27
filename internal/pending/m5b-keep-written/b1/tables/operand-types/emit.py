# emit.py <outdir> <lang>: (re)write raw-<lang>.tsv and diff-<lang>.tsv from the cached answers, with the true enum types of fix.py
import sys
lang=sys.argv[2]
exec(open(__file__.rsplit('/', 1)[0] + '/analyze.py').read())
assert len(rows)==len(ops), (len(rows),len(ops))
import json, os
ref={int(k):v for k,v in json.load(open('%s/driver-%s.json'%(OUTDIR,lang))).items()}
hdr='id\tsection\toperand\tfront end\tgcc 16\tclang 21\tdriver (cerastes verify front end)\n'
counts=collections.Counter()
with open('%s/raw-%s.tsv'%(OUTDIR,lang),'w') as raw, open('%s/diff-%s.tsv'%(OUTDIR,lang),'w') as dif:
    raw.write(hdr); dif.write(hdr)
    for i,s,e,d in rows:
        row='%d\t%s\t%s\t%s\t%s\n'%(i,s,e,'\t'.join(d),('refuses: '+ref[i][:100]) if i in ref else '')
        raw.write(row)
        if any(x.startswith('HANG') for x in d): counts['hang']+=1; dif.write(row)
        elif all(x.startswith('REJECT') for x in d): counts['all reject']+=1
        elif d[0]==d[1]==d[2]: counts['agree']+=1
        else: counts['differ']+=1; dif.write(row)
print(lang, len(rows), dict(counts))
