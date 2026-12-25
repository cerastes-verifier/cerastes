PRED = "P_nodes__1"
CUR = "v_n__3"
GETS = {"count": "pg_nodes_count__0"}
WHEN = "G_count({a}) <= {g0}"
THEN = "G_count({b}) == ({g1} + OLD(G_count({a})))"
GHOSTS = [("Int", "2147483647 - v_k__4"), ("Int", "v_k__4")]
EAGER = False
AFTER = [r"^(\s*)fold acc\(P_nodes__1\(v_n__3\), write\)$"]
NO_EXIT_TEST = True
