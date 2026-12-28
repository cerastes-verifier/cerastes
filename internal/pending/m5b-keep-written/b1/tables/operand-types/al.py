import sys
lang=sys.argv[2]
exec(open(__file__.rsplit('/', 1)[0] + '/analyze.py').read())
for i,s,e,d in rows:
    if s=='alignment':
        print('%-24s'%e, ' || '.join(re.sub(r'\{(.*)\} ','',x)[:40] for x in d))
