from pg import edit, P
edit(P + 'annotations.adoc', [(
"""* Each typedef with a contract is a type of its own.""",
"""* A parameter may be a table of callbacks (`+step_fn **table+`, `+step_fn *const *table+`), with a range (`cerastes_reads_range(table, n)`) and a
  quantifier over its elements in the contract, as a function's parameter may be (xref:memory.adoc#callback-tables[Tables of callbacks]). A parameter or a
  result that is itself a function pointer is not supported yet.
* Each typedef with a contract is a type of its own.""")])
