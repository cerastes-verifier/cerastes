import csv,collections,ast
rows=list(csv.DictReader(open('raw.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE))
def status(r):
    if r['rc']!='0' or r['error']: return 'REJECTED'
    if int(r['marks'])>0: return 'kept'
    sz=ast.literal_eval(r['sizeof_nodes'])
    if not sz: return 'GONE(no expr at all)'
    if all(t=='TRUE' for k,t in sz): return 'GONE(type only)'
    return 'GONE?(%s)'%sz
tab=collections.OrderedDict()
for r in rows:
    key=(r['group'],r['context'])
    tab.setdefault(key,{})[(r['lang'],r['operand'],r['form'])]=(status(r),r['chains'],r['probe'])
for k,v in tab.items():
    agg=collections.defaultdict(list)
    for (l,o,f),(s,c,p) in v.items():
        agg[s].append('%s/%s/%s'%(l,o,f))
    print('##',k[0],k[1])
    for s,x in agg.items():
        print('    ',s,':',' '.join(x))
