import sys, re
L = open(sys.argv[1]).read().split('\n')
want = sys.argv[2:]
for i, l in enumerate(L):
    m = re.match(r'method (f_\w+?)__\d+\(', l)
    if m and m.group(1)[2:] in want:
        j = i
        while j < len(L) and L[j] != '}':
            j += 1
        # drop the long pointer-shape conjunctions for reading
        for x in L[i:j + 1]:
            x = re.sub(r'\(\((\S+?) == null\) \|\| \(\(\(.*?<= len\(block_of\(.*?\)\)\)\)\)\) && .*?== 1\)\)\)', r'SHAPE(\1)', x)
            x = re.sub(r'\(?\((\S+) == null\) \|\| \(\(\((\S+) == loc.*len\(member\(\2, 1\)\) == 1\)\)\)\)?', r'SHAPE(\2)', x)
            print(x)
        print()
