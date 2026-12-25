PRED = "P_nodes__1"
CUR = "v_n__2"
GETS = {"count": "pg_nodes_count__0"}
WHEN = "G_count({a}) <= {g0}"
THEN = "G_count({b}) == ({g1} + OLD(G_count({a})))"
GHOSTS = [("Int", "2147483647 - v_i__3"), ("Int", "v_i__3 + 1")]
EAGER = True
DEMANDS = []
