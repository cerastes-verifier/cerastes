PRED = "P_nodes__1"
CUR = "v_n__2"
GETS = {"count": "pg_nodes_count__0"}
WHEN = ""
THEN = "G_count({b}) == ({g0} + OLD(G_count({a})))"
GHOSTS = [("Int", "v_i__3")]
EAGER = True
DEMANDS = []
