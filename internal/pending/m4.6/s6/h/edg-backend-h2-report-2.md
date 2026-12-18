# edg-backend-h2 report 2: Audit H issue 2 (calloc operands read through size_params)

Outcome: done, encode.cpp only. Build 0 warnings (cerastes, cerastes-fe). `format.sh --check` clean for encode.cpp (it lists only src/vir/check.cpp, il-analyst-h2's, as differing at this moment). Hook probes against frozen/h's cerastes, same flags, with --keep-vpr: calloc(n, 1) (r_n1.c), calloc(16, 1) (p_calloc_lit.c), calloc(n, sizeof *p) (r_sizeofp.c): Viper byte-identical (cmp), and the refusals calloc(n,2), calloc(1,n), calloc(4,4) give identical output text. Not frozen. No processes of mine left.

The change: the character branch of counted_size's calloc case takes count_at = size_params[0]+1 and esize_at = size_params[1]+1 (operand indices), after an internal_error unless size_params is exactly (0, 1) (the two-size-parameter condition is the branch's own guard). Every ops[1U]/ops[2U]/constant_integer(1U|2U) there now uses them; the old ops.size() < 3U test is ops.size() <= esize_at. The diff (only these lines of the current file; the rest of the branch is unchanged, so git diff of the whole file against HEAD also shows the Part H code, below is the incremental edit):
```
@@ -31020,7 +31622,103 @@ private:
                    ops[at]->variant.constant.ptr->kind == ck_integer;
         };
+        // the count is read twice (by the size argument's own rows and as the view's argument): both reads must give one value.  first_effect follows only operations; a compound literal in the count,
+        // `(int){n++}` or `(int){bump(&c)}`, is an enk_temp_init node whose initializer writes or calls: literal_write_under finds it (with_calls: a call in a literal element counts here, unlike in
+        // the lists' rule).  False after a rejection.
+        const auto count_is_repeatable = [&](an_expr_node_ptr c)
+        {
+            if (first_effect(c) != nullptr || literal_write_under(c, 0, true) != nullptr)
+            {
+                refuse(
+                    "a count with a side effect or a call (it is read twice, once by the size and once by the block's length): assign it to a local first (decision 0065 item 1)");
+                return false;
+            }
+            if (reads_volatile(c))
+            {
+                refuse(
+                    "a `volatile` count (it is read twice, once by the size and once by the block's length, and a `volatile` read may give two values): read it into a local first (decision 0065 item 1)");
+                return false;
+            }
+            return true;
+        };
+        const bool chr {edg_character_type(pt)};
+        if (sh.zeroed && sh.size_params.size() == 2U)
+        {
+            if (!chr)
+            {
+                // `calloc(n, sizeof(T))` of a wider type: the zero line is M8's.  Constant arguments keep the one-object path (`calloc(1, sizeof(T))`).
+                for (int k : sh.size_params)
+                {
+                    if (!constant_integer(static_cast<size_t>(k) + 1U))
+                    {
+                        return refuse(
+                            "`" + name +
+                            "` of a count (the zero line of a counted block of a type other than a character type: M8, decision 0065 item 1; `calloc(n, 1)` of a character type is built, record 0075 item 16); "
+                            "the counted spelling is `(T *)malloc(n * sizeof(T))`, whose block holds indeterminate values");
+                    }
+                }
+                return CountedSize::NotCounted;
+            }
+            // a character target: `calloc(n, 1)` and `calloc(n, sizeof(T))` (the front end folds both to the constant `1UL`), the zero line of a block of `n` characters (record 0075 item 16)
+            // the count is the routine's first size parameter and the element size its second, read through `size_params` (0-based; operand k + 1 of the call): only `calloc`'s (0, 1) is built, any
+            // other position pair is a shape this code has not been written for
+            if (sh.size_params[0U] != 0 || sh.size_params[1U] != 1)
+            {
+                internal_error(
+                    "counted_size: a zero-filling allocation whose size parameters are not (0, 1): the count and the element size are read at those positions (record 0075 item 16)");
+            }
+            const size_t count_at {static_cast<size_t>(sh.size_params[0U]) + 1U};
+            const size_t esize_at {static_cast<size_t>(sh.size_params[1U]) + 1U};
+            if (ops.size() <= esize_at)
+            {
+                // a call that does not match the declaration: allocation_view reports it
+                return CountedSize::NotCounted;
+            }
+            if (!constant_integer(esize_at))
+            {
+                return refuse(
+                    "`" + name +
+                    "` whose second argument is not the constant `1` or `sizeof(T)` of the pointer's character type (`calloc(n, m)`, `calloc(sizeof(char), n)`, `calloc(1, n)`: M8, record 0075 item 16)");
+            }
+            unsigned long long esize {0U};
+            const bool esize_ok {small_constant_value(decimal_value(ops[esize_at]->variant.constant.ptr), &esize)};
+            if (constant_integer(count_at))
+            {
+                // both constants: `calloc(1, 1)` is the one object; `calloc(K, 1)` with `K >= 2` is a literal count (answer 648); any other (`calloc(0, 1)`, `calloc(4, 4)`, `calloc(1, 16)`) is the
+                // one-object path's refusal, today's text
+                unsigned long long k {0U};
+                if (esize_ok && esize == 1U && sh.allocator == vir::Allocator::Platform &&
+                    small_constant_value(decimal_value(ops[count_at]->variant.constant.ptr), &k) && k >= 2U)
+                {
+                    sp->count = ops[count_at];
+                    sp->extra = ops[esize_at];
+                    sp->literal = std::to_string(k);
+                    return CountedSize::Counted;
+                }
+                return CountedSize::NotCounted;
+            }
+            if (!esize_ok || esize != 1U)
+            {
+                return refuse("`" + name + "` of a count with the element size " +
+                              (esize_ok ? std::to_string(esize) : std::string {"?"}) + " for a pointer to `" +
+                              render_type(pt) +
+                              "` (1 byte): write `calloc(n, 1)` or `calloc(n, sizeof(T))` (record 0075 item 16)");
+            }
+            if (sh.allocator == vir::Allocator::Vlibc)
+            {
+                return refuse(
+                    "`" + name +
+                    "` of a count: a counted allocation through vlibc's allocator is M8 (decision 0065 item 1); the counted spelling is `(T *)malloc(n * sizeof(T))`");
+            }
+            if (!count_is_repeatable(ops[count_at]))
+            {
+                return CountedSize::Refused;
+            }
+            sp->count = ops[count_at];
+            sp->extra = ops[esize_at];
+            return CountedSize::Counted;
+        }
         if (sh.zeroed || sh.size_params.size() != 1U)
         {
-            // `calloc(n, sizeof(T))`: the zero line of a counted block is M8's.  Constant arguments keep the one-object path (`calloc(1, sizeof(T))`).
+            // another shape of allocation (the one-object path reports a call that does not match its declaration).  Constant arguments keep it.
             for (int k : sh.size_params)
             {
```
