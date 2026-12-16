import sys
N='memory/negative/'
S15=' (`const` objects: S15)'
edits=[
 (N+'array_literal_reject_const.c', '(0044 item 7, audit B2: M4.6)', '(0044 item 7, audit B2; `const` objects: S15)'),
 (N+'array_rows_reject_const.c', '2026-11-26; M4.6)', '2026-11-26; `const` objects: S15)'),
 (N+'heap_array_char16.cpp', 'a character element type, M4.6 (or M8)', 'a character element type (a wide or UTF one: M8)'),
 (N+'heap_array_wchar.cpp', 'a character element type, M4.6 (or M8)', 'a character element type (a wide or UTF one: M8)'),
 ('memory/own_payload_char.c', 'a counted `char` block is a string payload, M4.6)', 'a counted `char` block is a string payload: M8)', 2),
 (N+'own_payload_char_leaks.c', 'a counted `char` block is a string payload, M4.6)', 'a counted `char` block is a string payload: M8)'),
 (N+'own_payload_reject_string.c', '"Not built" (home M4.6)', '"Not built" (home M8: a string payload)'),
 (N+'pred_reject_body_range.c', "(home M8: ranges in a body; M4.6's planning may take one for strings)", '(home M8: ranges in a body, strings in a predicate included)'),
 (N+'reject_address_of_const_global.c', 'const objects as cells are modelled by M4.6, which re-expects it)', 'const objects as cells: S15, which re-expects it)'),
 (N+'reject_case_const_address_taken.cpp', 'const objects as cells are modelled by M4.6, which re-expects it)', 'const objects as cells: S15, which re-expects it)'),
 (N+'reject_free_const.c', 'has no const object (M4.6)', 'has no const object (`const` objects: S15)'),
 (N+'reject_marker_const_pointee.c', '(M4.6 lifts const objects as cells, not this)', '(S15 lifts const objects as cells, not this)'),
 (N+'static_local_const.c', 'rejected, naming M4.6', 'rejected, naming S15 (`const` objects)'),
 (N+'struct_array_reject_members.c', 'a const array (M4.6)', 'a const array (`const` objects: S15)'),
 (N+'reject_struct_const_member.c', 'a const member is rejected (M4.6)', 'a const member is rejected (`const` objects: S15)'),
 (N+'reject_struct_const_object.c', '(const objects come with M4.6)', '(`const` objects: S15)'),
 (N+'reject_struct_const_pointee_contract.c', 'is rejected (M4.6)', 'is rejected (`const` objects: S15)'),
 (N+'reject_struct_global_const.c', 'item 8 (M4.6)', 'item 8 (`const` objects: S15)'),
 (N+'reject_struct_literal_const_address.c', '(audit B2, M4.6)', '(audit B2; `const` objects: S15)'),
 (N+'reject_struct_static_const_local.c', 'item 9 (M4.6)', 'item 9 (`const` objects: S15)'),
 (N+'reject_struct_value_const_param.c', 'item 3 (M4.6)', 'item 3 (`const` objects: S15)'),
]
for e in edits:
    f='tests/'+e[0]; old,new=e[1],e[2]; cnt=e[3] if len(e)>3 else 1
    t=open(f,encoding='utf-8').read()
    assert t.count(old)==cnt,(f,t.count(old))
    n=t.replace(old,new)
    assert n.count('\n')==t.count('\n')
    open(f,'w',encoding='utf-8').write(n)
print('ok',len(edits))
