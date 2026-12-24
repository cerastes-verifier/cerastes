import sys, re
lines = open(sys.argv[1]).read().split('\n')
for m in re.finditer(r'(\S+?)\.vpr@(\d+)\.', open(sys.argv[2]).read()):
    n = int(m.group(2))
    meth = next((lines[i] for i in range(n - 1, -1, -1) if lines[i].startswith('method ')), '?')
    probe = ''
    if 'assert false' in lines[n - 1]:
        probe = lines[n - 2].strip().split('// ')[-1]
    print(n, re.match(r'method (\w+)', meth).group(1), '|', lines[n - 1].strip()[:110], probe)
