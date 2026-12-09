from lib import *
import gen_t, gen_r, gen_c
def build(name, pre_markers, rows):
    gen_c.FAIL.clear(); gen_c.CTRL.clear()
    f = Fixture(name, ["experiment"], [("X","assert:assertion.false")])
    f.add(trusted())
    f.add(gen_t.site_use().render(decl=True)+[""])
    f.add(gen_t.leaf_site().render(decl=True)+[""])
    m = M("f_exp__40", [], [], structs="")
    m.var("v_r")
    tt = m.tmp()
    m.add(f"{tt} := {gen_t.LEAF_SITE}(3)", f"assert ({tt} != null) ==> (perm({LV(tt)}) > none)", f"v_r := {tt}")
    if pre_markers: gen_c.link_cases(m, "v_r", "sc")
    if rows:
        m.add(f"assert {wfs('v_r')}")
        m.add(site_hand_over("v_r", "call"))
    m.add(f"{gen_t.SITE_USE}(v_r)")
    m.add("assert false //@X")
    m.add("goto l_end","assert false","label l_end")
    f.add(m.render()+[""])
    f.write()
build("exp_e.vpr", 1, 0)
build("exp_f.vpr", 0, 1)
build("exp_g.vpr", 1, 1)
