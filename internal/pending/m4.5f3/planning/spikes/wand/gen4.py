from gen import *
from gen3 import edits, Wp
# (e) two lists held while one is walked
a, r = edits()
a[40] = ["  ensures " + A("p_n__0"), "  ensures " + A("p_b")]
a[39] = ["  requires " + A("p_b")]
a[72] = a[72] + ["    invariant " + A("p_b")]
a[117] = ["    assert forperm a: Ref, b: Ref [" + Wp("a", "b") + "] :: (a == v_n__0) && (b == w_h0)"]
r[37] = ["method f_nodes_last__1(p_n__0: Ref, p_b: Ref) returns (res: Int)"]
r[117] = ["    assert forperm x: Ref [PL_node__0(x)] :: ((x == null) || (x == v_n__0)) || (x == p_b)"]
r[125] = ["  assert forperm x: Ref [PL_node__0(x)] :: ((x == null) || (x == p_n__0)) || (x == p_b)",
          "  assert forperm a: Ref, b: Ref [" + Wp("a", "b") + "] :: false", "  assert forperm x: Ref [PW_node__0(x)] :: false"]
variant("e_two.vpr", a, r)
