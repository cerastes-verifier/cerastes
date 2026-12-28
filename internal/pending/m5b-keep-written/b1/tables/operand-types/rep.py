import sys
exec(open(__file__.rsplit('/', 1)[0] + '/analyze.py').read())
print(len(rows), 'operands with three answers')
for k, v in sorted(buckets.items(), key=lambda kv: -len(kv[1])):
    v.sort()
    print(len(v), k)
    seen = set()
    n = 0
    for ln, e, s, d in v:
        print('     ', e, ' || '.join(x[:70] for x in d))
        n += 1
        if n >= 3:
            break
