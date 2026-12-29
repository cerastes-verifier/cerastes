import re, glob, sys, os
H = os.path.dirname(os.path.abspath(__file__)) + '/'
names = sys.argv[1:] or sorted(glob.glob(H + '*.vpr'))
for f in names:
    out = open(f + '.out').read()
    src = open(f).read().split('\n')
    sec = re.findall(r'seconds ([\d.]+)', out)
    errs = re.findall(r'^\s*\[(\d+)\] (.*?) \(\w+\.vpr@(\d+)\.', out, re.M) or re.findall(r'^\s*\[(\d+)\] (.*?)\(.*?@(\d+)\.', out, re.M)
    print(f'== {os.path.basename(f)[:-4]}: {len(errs)} errors, {float(sec[-1]):.1f}s')
    for _, msg, line in errs:
        n = int(line)
        k = n - 1
        while not src[k].startswith(('method ', 'function ')):
            k -= 1
        print(f'   {src[k].split("(")[0][7:]} L{n}: {src[n-1].strip()[:200]}  :: {msg[:150]}')
