# M4.5f5 session 3: tests retired and replaced, and expectation corrections

(Moved from the status entry to keep it within its budget.)

**Retired and replaced** (F4, F5 and the owner's rule for the row): `negative/reject_owning_field_mutual.c`,
`negative/own_list_reject_payload.c`, `negative/own_list_loop_ordinary_nested_loads_head.c`; the self-test cases
`owning_field_cycle_pair` (made positive), `owning_field_cycle_self`, `listpl_predicate_not_over_a_list_node`,
`nodepl_payload_on_a_node_predicate`, `partc_payload_of_a_node_refused`, `partl13_nested_inner_loop_gets_no_place`; the
lint case `TreeNodeTests.test_a_unit_of_another_node_predicate_is_refused_here`; each by a positive and a twin.

**Expectation corrections (new tests only; each header says why; question 160):** Part C: `shelf_store_unset` (+ a
leak row), `holder_dispose_twice` (permission -> lifetime), `reject_by_value_node` (+ a second rejection); three
reshaped (a second cause, an extra comparison, an unused local); `outer_place_inner_frees_copy` from evidence before any
run. Item 3: `nested_frees_head`, `nested_stores_head` (+ a lifetime row at the outer load); two set from evidence
before any run. Part P: `reject_array`, `reject_pointer_to_pointer` (at the link), `reject_marked` (at the link),
`reject_site_ensures_param` (+ a second rejection); ten twins reshaped (a C++ warning on an unused local).

