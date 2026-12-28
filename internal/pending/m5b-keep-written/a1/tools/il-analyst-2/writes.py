#!/usr/bin/env python3
# Part 2b: verdicts for tc-expr-writes.md
import re, collections
S = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/a1'
rows = []
sec = None
for l in open(f'{S}/tables/tc-expr-writes.md'):
    if l.startswith('## '):
        sec = l[3:].strip(); continue
    if not l.startswith('| ') or l.startswith('| site'):
        continue
    c = [x.strip() for x in l.strip().split('|')[1:-1]]
    if len(c) < 3 or not re.match(r'[\w.]+:\d+', c[0]):
        continue
    rows.append((sec, c))

RESTORE = {'attribute.c:7465', 'expr.c:53292', 'il_to_str.c:699', 'il_to_str.c:700'}
SAVE_PAIR = {'attribute.c:7459', 'expr.c:53287'}
PRINT = {'il_to_str.c:587', 'il_to_str.c:607', 'il_to_str.c:636', 'il_to_str.c:588', 'il_to_str.c:608', 'il_to_str.c:637'}

def v(sec, c):
    site = re.match(r'([\w.]+:\d+)', c[0]).group(1)
    f = site.split(':')[0]
    a = c[2].strip('`')
    nested = sec.startswith('nested')
    if f == 'walk_entry.h':
        return 'none: the walker rewrites the pointer, same node'
    if site == 'il_alloc.c:932' or site == 'il_alloc.c:983' or site in ('il_alloc.c:725', 'il_alloc.c:734', 'il_alloc.c:765'):
        return 'none: initialization (field 0, M3)'
    if site in PRINT or site in RESTORE:
        return 'none: temporary detach and restore for printing / copying (leave the field)'
    if site in SAVE_PAIR:
        return 'none: detached, copied and restored two statements later (leave the field)'
    if nested:
        return 'none for value 1: the template_param variant (ck_template_param is never vouched for; cerastes refuses templates)'
    if site == 'il.c:6300':
        return 'LOSE scope reference: the E1 guard at the top of copy_constant covers it'
    if site == 'il.c:15061':
        return 'gains a scope reference; no loss'
    if '[stock only]' in c[0]:
        if 'NULL' in a:
            return 'NR (stock only); if edited, LOSE: clear'
        return 'NR (stock only)'
    if 'address' in a:
        return 'gains/re-homes an expression (address taken): no loss'
    if a == 'NULL' or a == 'FALSE':
        return 'LOSE: clear the field if the constant had an expression (E15)'
    return 'gains or replaces an expression: no loss (readers take it); a form that attaches one is judged in part 1'

groups = collections.OrderedDict()
for sec, c in rows:
    site = re.match(r'([\w.]+:\d+)', c[0]).group(1)
    f, ln = site.split(':')
    groups.setdefault((v(sec, c), f, c[1]), []).append(ln)
by = collections.OrderedDict()
for (ver, f, fn), ls in groups.items():
    by.setdefault(ver, []).append(f'{f}:{",".join(ls)} ({fn})')
print(f'<!-- {len(rows)} write lines -->')
for ver, places in by.items():
    print(f'- **{ver}** -- ' + '; '.join(places))
