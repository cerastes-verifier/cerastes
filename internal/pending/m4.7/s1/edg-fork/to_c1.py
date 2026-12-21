# Remove the parts of commit 2 (the result name) from a copy of the commit 2 files.
import sys, re, os
os.chdir(sys.argv[1])
def sub(f, old, new, count=1):
    t = open(f).read()
    assert t.count(old) == count, (f, old, t.count(old))
    open(f, 'w').write(t.replace(old, new))
sub('src/attribute.h', '''  a_boolean		typedef_function_type;
			/* TRUE if the declarator is the function declarator of
			   a typedef declaration to whose type only an attribute
			   with the flag RAF_TYPEDEF_FUNCTION_TYPE can
			   appertain (so only such an attribute can name the
			   result). */
''', '')
sub('src/attribute.h', '''	   attached to any function that is declared with the typedef.  Its
	   arguments are scanned with the parameters in scope, as for a
	   function, and an attribute with a signature that starts with "R" can
	   name the result.  Anywhere else (a pointer to a function, an
	   alias-declaration, a block or member typedef, a template) the
	   attribute is an error, as it is without the flag.''', '''	   attached to any function that is declared with the typedef.  Its
	   arguments are scanned with the parameters in scope, as for a
	   function.  Anywhere else (a pointer to a function, an
	   alias-declaration, a block or member typedef, a template) the
	   attribute is an error, as it is without the flag.''')
sub('src/attribute.c', '''  an_attribute_arg_ptr  aap = NULL;
  an_error_code         ctx_error = ec_attr_result_name_not_allowed;

  if (ctx != NULL &&
      !(ctx->typedef_function_type &&
        !attribute_describes_typedef_function_type(ap))) {
    ctx_error = ctx->error;
  }  /* if */
  if''', '''  an_attribute_arg_ptr  aap = NULL;

  if''')
sub('src/attribute.c', '''    if (ctx_error != ec_no_error) {
      err = ctx_error;
    } else if''', '''    if (ctx == NULL) {
      err = ec_attr_result_name_not_allowed;
    } else if (ctx->error != ec_no_error) {
      err = ctx->error;
    } else if''')
sub('src/attribute.c', '''  } else if (ctx != NULL && ctx_error != ec_attr_result_name_not_allowed) {''', '''  } else if (ctx != NULL && ctx->error != ec_attr_result_name_not_allowed) {''')
sub('src/attribute.c', '''  { "r_tpost", "(R,Xb)", "r",
    RAF_ENTITY_ATTACHED | RAF_MUST_MATCH | RAF_TYPEDEF_FUNCTION_TYPE },
''', '')
sub('src/declarator.c', '''                                    a_boolean                 of_typedef_type,
                                    a_boolean                 has_no_result_type)''', '''                                    a_boolean                 has_no_result_type)''')
sub('src/declarator.c', '''  ctx->typedef_function_type =
          post_func_attributes_can_describe_typedef_type(routine_type,
                                                       of_typedef_type);
  if (!ctx->typedef_function_type &&
      !post_func_attributes_are_attached_to_function(dps, routine_type,
''', '''  if (!post_func_attributes_are_attached_to_function(dps, routine_type,
''')
sub('src/declarator.c', '''                                of_typedef_type,
                                /*has_no_result_type=*/FALSE);''', '''                                /*has_no_result_type=*/FALSE);''')
sub('src/declarator.c', '''                                top_level && !is_typedef_decl,
                                of_typedef_type,
''', '''                                top_level && !is_typedef_decl,
''')
# The C++ trailer no longer needs the flag in commit 1.
sub('src/declarator.c', '''                         a_boolean                     of_typedef_type,
''', '')
sub('src/declarator.c', '''                                          is_typedef_decl,
                                          of_typedef_type,
                                          decl_pos_block);''', '''                                          is_typedef_decl, decl_pos_block);''')
sub('doc/source/ext_intf.rst', '''.. code:: c++

   typedef bool predicate(int x) [[mine::pre(x > 0)]]
                                 [[mine::post(r, r || x < 9)]];''', '''.. code:: c++

   typedef bool predicate(int x) [[mine::pre(x > 0)]];''')
sub('doc/source/ext_intf.rst', '''scope in its arguments, denoted by their position, and a signature that starts
with ``R`` can name the result.  It is not attached to a function declared with''', '''scope in its arguments, denoted by their position.  It is not attached to a
function declared with''')
sub('doc/source/ext_intf.rst', '''function declared with
the typedef (``predicate f;``), and a property switch''', '''function declared with
the typedef (``predicate f;``), and a property switch''') if False else None
os.remove('src/pending_changes/gh-typedef-fn-2-result.txt')
for n in ['result-c.sft.c', 'result-err.sft.cpp', 'result.sft.cpp']:
    os.remove('tests/tests/changes/GH-typedef-fn-' + n)
