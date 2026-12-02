#!/usr/bin/env python3
"""hand_witness.py: ONE-SHOT.  Gives the 24 fixtures that have no witnessed counterpart (no byte-equal file in the base or the W regeneration) their type witness by hand.
The type of each root is read from the C source the fixture's map names (kept under the lanes' build/ directories; copies in build/m4.5e1e2f/lint-owner/data/csrc), never from the rows:
  structure ids are in order of declaration (U=0, V=1, ...).  Roots: GLOBALS = globals whose cell is a structure (not scalar matrices); FORMALS = Ref formals/results of C functions that are pointers to a structure.
A head of a method named f_* that declares the root, and program_start for the globals, gets ` // cerastes:struct-types r=t ...` after the head text.  Never run again once the files are in the tree."""
import re
from pathlib import Path
T = Path("scripts/testdata")
GLOBALS = {  # fixture -> [(root, type)] in the order of the `unique function GB_` declarations
    "lint_step/real_five_global_shapes_g2": [("GB_gu__1", "struct_0_U"), ("GB_gp__2", "struct_1_P"), ("GB_gq__3", "struct_2_Q"), ("GB_gpa__4", "struct_1_P")],  # G2.cpp
    "lint_step/real_gelem_copy_global_source": [("GB_gq__0", "struct_0_Q")],  # p7.c
    "lint_step/real_gelem_copy_member_from_global": [("GB_gq__0", "struct_0_Q"), ("GB_gh__1", "struct_1_H")],  # p8.c
    "lint_step/real_gmatrix_beside_a4": [("GB_gs__1", "struct_0_S")],  # a4_gmatrix_beside.c (gm is a matrix of int)
    "lint_step/real_onetable_f2": [("GB_gq__0", "struct_0_Q")],  # f2_one_table_control.c
    "lint_step/real_twotable_f1": [("GB_gq__0", "struct_0_Q")],  # f1_sarr_then_others.c
    "part_e/real_ct_g05": [("GB_gv__0", "struct_1_V")],  # g05.c: static struct V gv
    "part_e/real_ct_gt_none": [("GB_gt__0", "struct_1_T")],  # gt_none.c
    "part_e/real_gu_contract_global": [("GB_gu__0", "struct_0_U"), ("GB_su__1", "struct_0_U")],  # b6_gu.c: gu and the file-scope static su
}
FORMALS = {  # fixture -> {root: type}
    "lint_step/real_plain_atom_l2": {"p_q__0": "struct_0_B"},  # L2.c fb, rb: struct B *q
    "part_d/emitted_owner_reassigned": {"p_ptr__0": "struct_0_S", "res": "struct_0_S"},  # v1c_reassign_fill.c: the typed views free(struct S *), calloc -> struct S *
    "part_d/emitted_written_guarded": {"p_p__0": "struct_0_S"},  # g1_cond.c
    "part_d/emitted_written_guarded_kept": {"p_p__0": "struct_0_S"},  # g2_kept.c
    "part_d/emitted_written_kept": {"p_p__0": "struct_0_S"},  # b3_entry_missing.c
    "part_d/emitted_written_twice": {"p_p__0": "struct_0_S"},  # b10_twice.c
    "part_e/real_ct_ct_member_copy": {"p_p__0": "struct_1_T"},  # ct_member_copy.c: cp(struct T *p, ...)
    "part_e/real_ct_t_none_owns": {"p_p__0": "struct_1_T"},  # t_none_owns.c
    "part_e/real_ct_t_none_reads": {"p_p__0": "struct_1_T"},  # t_none_reads.c
    "part_e/real_mmp_cell_atom_result": {"res": "struct_0_U"},  # qq03_348.c: struct U *mk(void)
    "part_e/real_mmp_cell_atom_struct_array": {"p_p__0": "struct_1_T"},  # cnt1.c: f(struct T *p)
    "part_e/real_mmp_nested_owns_star": {"p_p__0": "struct_1_V"},  # q60_348.c: f(struct V *p)
    "part_e/real_mmp_nested_owns_u": {"p_p__0": "struct_1_V"},  # q61_348.c
    "part_e/real_mmp_nested_reads": {"p_p__0": "struct_1_V"},  # q62_348.c
    "part_e/real_srange_two_receivers": {"p_p__0": "struct_0_P", "p_q__2": "struct_1_Q"},  # p1.c: two(struct P *p, ..., struct Q *q, ...)
}
HEAD = re.compile(r"^method (\S+?)\((.*)$")
for fx in sorted(set(GLOBALS) | set(FORMALS)):
    p = T / (fx + ".vpr")
    lines = p.read_text().split("\n")
    out = []
    for l in lines:
        m = HEAD.match(l)
        if m and "cerastes:struct-types" not in l:
            name = m.group(1)
            ents = []
            if name == "program_start" and fx in GLOBALS:
                ents = [f"{r}={t}" for r, t in GLOBALS[fx]]
            elif name.startswith("f_") and fx in FORMALS:
                declared = re.findall(r"([\w$']+): Ref", l)
                ents = [f"{r}={FORMALS[fx][r]}" for r in declared if r in FORMALS[fx]]
            if ents:
                l = l + (" " if "//" in l else " // ") + "cerastes:struct-types " + " ".join(ents)
        out.append(l)
    p.write_text("\n".join(out))
    print(fx, sum("struct-types" in l for l in out))
