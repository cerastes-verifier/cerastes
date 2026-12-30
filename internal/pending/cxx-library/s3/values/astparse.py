#!/usr/bin/env python3
"""clang text AST dump -> declarations by qualified name: classes, class templates, aliases, enums, variables, and the
member types, member enums, static data members and bases of every class."""
import re, sys, pickle

def body(rest):
    """the words of a node after its address, parent/prev and source range"""
    i = rest.find('<')
    if i < 0:
        return rest
    d = 0
    for j in range(i, len(rest)):
        if rest[j] == '<':
            d += 1
        elif rest[j] == '>':
            d -= 1
            if d == 0:
                return rest[j + 2:]
    return rest

LOC = re.compile(r'^(?:(?:line|col):\d+(?::\d+)?|<invalid sloc>|/\S+:\d+:\d+)\s*')
FLAGS = re.compile(r'^(?:(?:implicit|referenced|used|constexpr|inline)\s+)*')

def parse(path):
    decls = {}          # qname -> list of (kind, info)
    stack = []          # (depth, kind, qname or None, info or None)
    with open(path, errors='replace') as f:
        for line in f:
            m = re.match(r'^([ |`-]*)(\S+)\s?(.*)$', line.rstrip('\n'))
            if not m:
                continue
            depth = len(m.group(1)) // 2
            kind, rest = m.group(2), m.group(3)
            while stack and stack[-1][0] >= depth:
                stack.pop()
            top = stack[-1] if stack else (0, 'TU', '', None)
            if top[2] is None:
                stack.append((depth, kind, None, None))
                continue
            scope = top[2]
            if kind in ('public', 'private', 'protected', 'virtual') and top[3] is not None:
                b = re.match(r"(?:(?:public|private|protected)\s+)?'([^']*)'(?::'([^']*)')?", rest)
                if b and kind in ('public', 'virtual'):
                    top[3].setdefault('bases', []).append(b.group(1))
                stack.append((depth, kind, None, None))
                continue
            b = body(rest)
            b = LOC.sub('', b)
            b = FLAGS.sub('', b)
            entry = (depth, kind, None, None)
            join = lambda n: (scope + '::' + n) if scope else n
            if kind == 'TranslationUnitDecl':
                entry = (depth, kind, '', None)
            elif kind == 'NamespaceDecl':
                w = b.split()
                name = w[0] if w else ''
                inl = 'inline' in w
                if not name or name.startswith('0x'):
                    entry = (depth, kind, None, None)
                else:
                    entry = (depth, kind, scope if inl else join(name), None)
            elif kind == 'LinkageSpecDecl':
                entry = (depth, kind, scope, top[3])
            elif kind in ('ClassTemplateDecl', 'TypeAliasTemplateDecl', 'VarTemplateDecl', 'FunctionTemplateDecl', 'ConceptDecl'):
                name = b.split()[0] if b.split() else ''
                q = join(name)
                info = {'params': 0}
                if kind != 'FunctionTemplateDecl':
                    decls.setdefault(q, []).append((kind, info))
                # the templated record's members belong to the template
                entry = (depth, kind, scope, {'template': name, 'info': info})
            elif kind in ('CXXRecordDecl', 'ClassTemplatePartialSpecializationDecl', 'ClassTemplateSpecializationDecl'):
                mm = re.match(r'(class|struct|union)\s*(\S*)', b)
                if not mm:
                    stack.append((depth, kind, None, None))
                    continue
                name = mm.group(2)
                if name in ('definition', ''):
                    stack.append((depth, kind, None, None))
                    continue
                if kind == 'ClassTemplateSpecializationDecl':
                    stack.append((depth, kind, None, None))
                    continue
                isdef = b.rstrip().endswith(' definition') or ' definition ' in b + ' '
                q = join(name)
                if top[1] == 'ClassTemplateDecl':
                    info = top[3]['info']
                    if isdef:
                        info['def'] = True
                else:
                    info = None
                    for k, i in decls.get(q, []):
                        if k in ('CXXRecordDecl', 'ClassTemplateDecl'):
                            info = i
                    if info is None:
                        info = {}
                        if kind == 'CXXRecordDecl':
                            decls.setdefault(q, []).append((kind, info))
                    if isdef:
                        info['def'] = True
                if not isdef:
                    entry = (depth, kind, None, None)
                else:
                    entry = (depth, kind, q, info)
            elif kind in ('TypedefDecl', 'TypeAliasDecl'):
                mm = re.match(r"(\S+) '(.*?)'(?::'(.*?)')?\s*$", b)
                if mm:
                    name, t, canon = mm.group(1), mm.group(2), mm.group(3)
                    decls.setdefault(join(name), []).append((kind, {'type': canon or t}))
                    if top[3] is not None and 'members' in top[3] or top[3] is not None:
                        if top[1] in ('CXXRecordDecl', 'ClassTemplatePartialSpecializationDecl'):
                            top[3].setdefault('members', {})[name] = 'alias'
                entry = (depth, kind, None, None)
            elif kind == 'EnumDecl':
                w = b.split()
                if w and w[0] in ('class', 'struct'):
                    w = w[1:]
                name = w[0] if w and not w[0].startswith("'") else ''
                q = join(name) if name else join('(anon)')
                info = {'enumerators': []}
                if name:
                    decls.setdefault(q, []).append((kind, info))
                    if top[3] is not None and top[1] in ('CXXRecordDecl', 'ClassTemplatePartialSpecializationDecl'):
                        top[3].setdefault('members', {})[name] = 'enum'
                entry = (depth, kind, q if name else scope + '::(anon)', info)
            elif kind == 'EnumConstantDecl':
                name = b.split()[0]
                if top[3] is not None and 'enumerators' in top[3]:
                    top[3]['enumerators'].append(name)
                    if scope.endswith('::(anon)'):
                        outer = stack[-2] if len(stack) > 1 else None
                        if outer and outer[3] is not None:
                            outer[3].setdefault('members', {})[name] = 'var'
                        else:
                            decls.setdefault((scope[:-len('::(anon)')] + '::' + name).lstrip(':'), []).append(('VarDecl', {'constexpr': True}))
                entry = (depth, kind, None, None)
            elif kind == 'VarDecl':
                mm = re.match(r"(\S+) '(.*?)'", b)
                if mm and top[1] != 'VarTemplateDecl':
                    name = mm.group(1)
                    words = rest.split()
                    cx = 'constexpr' in words or "'const " in b
                    if top[1] in ('CXXRecordDecl', 'ClassTemplatePartialSpecializationDecl') and top[3] is not None:
                        if 'static' in b and cx:
                            top[3].setdefault('members', {})[name] = 'var'
                    else:
                        decls.setdefault(join(name), []).append((kind, {'constexpr': cx, 'type': mm.group(2)}))
                entry = (depth, kind, None, None)
            elif kind == 'UsingShadowDecl':
                mm = re.search(r"(Typedef|TypeAlias|CXXRecord|Enum|Var|ClassTemplate|TypeAliasTemplate|VarTemplate|EnumConstant)\s+0x\w+\s+'([^']*)'", rest)
                if mm:
                    name = mm.group(2)
                    decls.setdefault(join(name), []).append(('Using', {'kind': mm.group(1)}))
                entry = (depth, kind, None, None)
            elif kind == 'UsingDecl':
                w = b.split()
                if w:
                    target = w[-1]
                    name = target.split('::')[-1]
                    decls.setdefault(join(name), []).append(('UsingDecl', {'target': target}))
                    if top[3] is not None and top[1] in ('CXXRecordDecl', 'ClassTemplatePartialSpecializationDecl'):
                        top[3].setdefault('members', {}).setdefault(name, 'using')
                entry = (depth, kind, None, None)
            stack.append(entry)
    return decls

if __name__ == '__main__':
    d = parse(sys.argv[1])
    pickle.dump(d, open(sys.argv[2], 'wb'))
    print(len(d))
    for n in ('std::vector', 'std::basic_string', 'std::size_t', 'std::errc', 'std::chrono::duration', 'std::ios_base', 'std::dynamic_extent', 'std::locale'):
        print(n, str(d.get(n))[:600])
