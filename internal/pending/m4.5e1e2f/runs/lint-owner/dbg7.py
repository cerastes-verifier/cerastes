import sys
sys.path.insert(0, "scripts")
import lint_viper as L
text = open("scripts/testdata/part_w/e1e2f_nested_member_counts.vpr").read()
src = L.split_source(text); decls = L.declarations(src)
gbs = {m.group("name") for l in src.code if (m := L.GB_DECL_RE.match(l))}
arrays = L.array_global_counts(src, decls)
counts = L.struct_array_counts(src, decls)
print(counts)
for d in decls:
    if d.name == "f_through_pointer__1":
        print(L.bound_locals(src, d, decls, gbs, arrays, counts))
