# split.py <file.c> <k>: every marked function in a file of its own (or k per file), with the helpers it names: p/<base>__<i>.c
import sys,re,os
A=os.path.dirname(os.path.abspath(__file__))
src=open(sys.argv[1]).read(); k=int(sys.argv[2])
head,*fs=re.split(r'(?=^// (?:W|OK)(?:\??)(?: |$))',src,flags=re.M)
base=os.path.basename(sys.argv[1])[:-2]
h,*helpers=re.split(r'(?=^(?:void|int|struct \w+ \*)\s*\w+\()',head,flags=re.M)
hs={re.search(r'(\w+)\(',x).group(1):x for x in helpers}
for i in range(0,len(fs),k):
    body=''.join(fs[i:i+k])
    if any('e1k_take(' in x for x in fs[i:i+k]) and 'e1k_take(struct' not in body: body=[x for x in fs if 'e1k_take(struct' in x][0]+body
    use=''.join(v for n,v in hs.items() if n+'(' in body)
    out=os.path.join(A,'p',f'{base}__{i//k}.c'); open(out,'w').write(h+use+body); print(os.path.basename(out),re.findall(r'^\S.*?(\w+)\(',body,flags=re.M)[:4])
