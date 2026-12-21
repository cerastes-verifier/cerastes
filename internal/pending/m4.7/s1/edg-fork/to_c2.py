# Remove the parts of commit 3 (redeclaration check, feature macro) from a copy of the final files.
import sys, re, os
os.chdir(sys.argv[1])
def sub(f, old, new, count=1):
    t = open(f).read()
    assert t.count(old) == count, (f, old, t.count(old))
    open(f, 'w').write(t.replace(old, new))
def cut(f, start, end):
    # remove from start (inclusive) to end (exclusive)
    t = open(f).read()
    i = t.index(start); j = t.index(end, i)
    open(f, 'w').write(t[:i] + t[j:])
cut('src/attribute.c', 'static an_attribute_ptr next_typedef_function_type_attribute(', 'a_boolean attributes_include_registered(')
sub('src/attribute.h', '''/*
A registered attribute with the flag RAF_TYPEDEF_FUNCTION_TYPE can describe the
function type of a typedef.  The macro EDG_TYPEDEF_FUNCTION_TYPE_ATTRIBUTES
lets a program test for this interface.
*/
#define EDG_TYPEDEF_FUNCTION_TYPE_ATTRIBUTES 1

''', '')
sub('src/attribute.h', '''	   no function to check it against).  A later declaration of the typedef
	   must have equivalent attributes of this kind (in the same order, with
	   equivalent arguments, a parameter being its position), or it is an
	   error, as is one without them after one with them: the typedef keeps
	   the type of its first declaration, so they would be lost. */''', '''	   no function to check it against). */''')
sub('src/attribute.h', '''extern void check_typedef_function_type_attributes(
                                            a_type_ptr         old_type,
                                            a_type_ptr         new_type,
                                            a_source_position  *new_pos,
                                            a_source_position  *old_pos);

''', '')
sub('src/decls.c', '''  The
           typedef keeps the first type, so the registered attributes of a
           function type must be the same. */
        check_typedef_function_type_attributes(tp, type_ptr,
                                               &locator->source_position,
                                               &sym->decl_position);
''', ''' */
''') if False else None
sub('src/decls.c', '''           to an integral type that is "similar" to the original.  The
           typedef keeps the first type, so the registered attributes of a
           function type must be the same. */
        check_typedef_function_type_attributes(tp, type_ptr,
                                               &locator->source_position,
                                               &sym->decl_position);
''', '''           to an integral type that is "similar" to the original. */
''')
sub('doc/source/ext_intf.rst', '''declares, so that an embedding program can give a function type a contract
(``attribute.h`` defines ``EDG_TYPEDEF_FUNCTION_TYPE_ATTRIBUTES``):''', '''declares, so that an embedding program can give a function type a contract:''')
sub('doc/source/ext_intf.rst', '''target is not allowed.  A later declaration of the typedef must have equivalent
attributes with the flag, in the same order, or it is an error, as is a later
declaration without them: the typedef keeps the type of its first declaration.
''', '''target is not allowed.
''')
os.remove('src/pending_changes/gh-typedef-fn-3-redeclaration.txt')
for n in ['redecl-c.sft.c', 'redecl-err-c.sft.c', 'redecl-err.sft.cpp', 'redecl.sft.cpp']:
    os.remove('tests/tests/changes/GH-typedef-fn-' + n)
