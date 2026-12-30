#!/usr/bin/env python3
"""Every record (class, struct, union) of an AST dump whose definition has an alignment, packing or mode attribute,
[[no_unique_address]] or a bit-field: qualified name (inline namespaces dropped), template or not, what was found."""
import re, sys, collections
import astparse

def scan(path):
    stack = []   # (depth, kind, scopename or None, is_record, is_template)
    found = collections.OrderedDict()
    recs = []
    with open(path, errors='replace') as f:
        for line in f:
            m = re.match(r'^([ |`-]*)(\S+)\s?(.*)$', line.rstrip('\n'))
            if not m:
                continue
            depth = len(m.group(1)) // 2
            kind, rest = m.group(2), m.group(3)
            while stack and stack[-1][0] >= depth:
                stack.pop()
            top = stack[-1] if stack else (0, 'TU', '', False, False)
            b = astparse.FLAGS.sub('', astparse.LOC.sub('', astparse.body(rest)))
            scope, isrec, istmpl = top[2], False, top[4]
            if kind == 'NamespaceDecl':
                w = b.split()
                if w and not w[0].startswith('0x') and 'inline' not in w:
                    scope = (scope + '::' if scope else '') + w[0]
            elif kind in ('CXXRecordDecl', 'ClassTemplatePartialSpecializationDecl', 'ClassTemplateSpecializationDecl', 'RecordDecl'):
                mm = re.match(r'(class|struct|union)\s*(\S*)', b)
                name = mm.group(2) if mm else ''
                if name in ('definition', ''):
                    name = '(anon)'
                if name != '(anon)':
                    scope = (scope + '::' if scope else '') + name
                isrec = True
                istmpl = istmpl or top[1] == 'ClassTemplateDecl' or kind == 'ClassTemplatePartialSpecializationDecl'
                if kind == 'ClassTemplateSpecializationDecl':
                    scope = None
            attr = None
            if kind in ('AlignedAttr', 'PackedAttr', 'ModeAttr', 'NoUniqueAddressAttr', 'MaxFieldAlignmentAttr', 'MSStructAttr'):
                attr = kind
            if kind == 'ConstantExpr' and top[1] == 'FieldDecl':
                attr = 'bit-field'
            if attr:
                # the nearest enclosing record
                for e in reversed(stack):
                    if e[3]:
                        if e[2]:
                            found.setdefault((e[2], e[4]), set()).add(attr)
                        break
                    if e[1] in ('TypedefDecl', 'TypeAliasDecl', 'VarDecl', 'FunctionDecl', 'CXXMethodDecl'):
                        break
            stack.append((depth, kind, scope if scope is not None else None, isrec, istmpl) if scope is not None else (depth, kind, None, isrec, istmpl))
    return found

if __name__ == '__main__':
    for lib in ('s16', 's15', 'libcxx'):
        f = scan(f'ast-{lib}.txt')
        with open(f'attr-{lib}.tsv', 'w') as o:
            for (q, t), a in f.items():
                o.write(f'{q}\t{int(t)}\t{",".join(sorted(a))}\n')
        print(lib, len(f), collections.Counter(x for a in f.values() for x in a), 'templates', sum(1 for (q, t) in f if t))
