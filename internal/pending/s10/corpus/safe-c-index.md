# Safe C `clang/utils/safe-c/holes/`: index by kind of memory error

Source: github.com/safe-c-project/safe-c, shallow clone at `e1fc236614b7` (2026-12-31), Apache-2.0 WITH
LLVM-exception (`LICENSE.TXT`). Read as data in `build/s10/corpora/safe-c`; nothing in it was built or run.
400 `.c` files, all listed once (the program name is the path without `.c`). Flags, from the text with comments
removed: `T` threads, `A` atomic, `F` floating type, `U` union, `V` variadic call. `[X]` after a list: every file
in it; `name*X`: that file. No flag: 194 files, the pool for ports. "What is wrong" is read from the source
(compressed: includes and Safe C qualifiers removed), not run; long families were read by their tails.
**Not indexed:** the attack rounds' text bundles `holes/{a,b,c}.txt` (53 programs) and `holes/blind/*.txt`
(about 1,400 `////` sections, many repeated between `x.txt` and `x0.txt`), and `utils/safe-c/cve/`.
Areas A1 to A6 are the plan's §3.3.

## A. Use after free (heap): A1, A2
- fields/f01,f14,f24: a borrow read through get(), the owner's field freed by a callee (same box, or two names of it), then read
- fields/f02,f03,f15,f18,f19,h03,h04: the same, freed by a callee that frees both fields, or through a second pointer to the struct
- fields/f12,f13,f23,g15,g16: the same through an alias u=t, a struct holding a pointer to the struct, a heap struct
- fields/h05,h11,h12: the same inside a loop (free in a late turn; pointer taken in an earlier turn)
- fields/h09,h10: which box is borrowed is chosen by a branch/?: on a run-time value
- fields/h01,h02: the free is a side effect of a later argument of the same call (order unspecified)
- fields/f05,f06,f07,f08,f11,f20,f21,f22: a list node's field reached by walking/re-aiming pointers, the node freed by a callee, then read
- fields/f09,f10,g10: the same, the path chosen by argc
- fields/f16,f17,g05,g08,g09,g11,g12,g13,g14,h06,h07,h08: the same with more re-aimed cursors and callee shapes
- void/v05,v07,v10: dangling pointer held as void* (or a void* field), written after free
- frees/oo1,oo5,oo6: a borrow of *p survives a callee that frees/returns what p owns
- frees/oo3,oo4: two arguments alias: callee frees through one, reads through the other
- blind2/p/mf_static_fn,mf_static_fn2: a function pointer returned by another TU frees its argument, then written
- blind2/p/p_local_clr,p_int*V,nr_uafok*V: owner in a local struct freed by a callee, the other copy used
- blind2/p/fp_cast*V,fp_cl*V,fp_cond*V,fp_ret*V,fp_tab_local*V,uaf_fp_mismatch_table*V,mf2_exclfp*V,mf2_exclfp2: callee reached by a cast/compound literal/?:/table function pointer frees; caller writes
- blind2/p/m_at_uaf,m_at_uaf2,j_atomic_cas,j_atomic_cas2,j_atomic_xchg,j_atomic_xchg2,k_at_view2 [AV]: through atomics
- juliet/j_h11: struct member set to a freed block, written by a callee
- juliet/j_r1 [V]: realloc grows, new bytes read and followed
- round13/long-borrow-chain: 2000 copies of a pointer, then free, then the last is read
- apple/h7: memcpy over the count field, then read past (see H)
- blind2/p/p_tls_call [T]: callee frees a thread-local pointer, caller writes its copy

## B. Double free, owner duplicated: A2, A4
- dfree: free(d), d stored back through char**, freed again
- void/v06,w04: second free through void* / memcpy of a struct duplicates the owner
- judge-selftest: free through a volatile function pointer twice
- juliet/j_h10,j_h1*U: freed block stored into a struct/union member, sink frees again
- frees/f11,oo2: a struct member/borrow freed by callee and by owner
- blind2/p/o_tern_move: (c?&a:&b)->p=t; free(t); then free(a.p)
- blind2/p/p_dblmove_h,p_param_loop,p_movefree_arr: one pointer stored in two structs/array cells, each freed
- blind2/p/u2_arr_init,u2_desig,u2_ret,u_assign_arg,u_assign_val: struct copy (initializer, compound literal, assignment value) duplicates the pointer

## C. Free of what malloc did not give: A4
- frees/f1,f9,m7: free of a local array / alloca block (directly or via callee)
- frees/f5,f6,f12,f2,f3,f7,f10: free of &local through an alias, of &s->b, of p+1, of p after p++, of a returned p+1
- frees/f8: free of a string literal through a cast
- frees/f4 [T]: free of a global array
- frees/m6: free of an alloca block stored in the caller's struct
- juliet/j_h5: free of alloca block taken from an array element

## D. Dangling stack: A1, A3
- frees/m4,m5: callee returns its alloca block through char**/struct out parameter
- round13/macro-view,macro-view-shadow: struct holds pointer to inner-block local, read after the block
- blind2/p/m_at_scope [AV]
- round13/same-named-statics,same-named-statics-loop [T]: two statics of one name; thread-local address outlives its thread
- blind2/p/alloca_n1,alloca_vs,alloca_vs2 [V]: alloca of a small or computed size written past, or kept past a VLA scope

## E. Null dereference: A1
- frees/oo7: pointer tested, then nulled by a callee, then dereferenced
- blind2/p/e_addovf_null*V,e_vec_null*F,m_at_null*A,m_at_null2*AV,y_modf_null*FV: NULL handed to a callee/builtin that writes it
- void/v12 [T]: global pointer nulled by a callee, then dereferenced after an earlier test

## F. Uninitialized / indeterminate: A4
- blind3/scanf-pointer-unchecked [V]: sscanf through &p[i] past malloc(8) (belongs to H); no program here is mainly an uninitialized read (juliet/j_r1 under A has one)

## G. Out of bounds: index and pointer arithmetic: A1, A4
- ref-selftest: a[argc+2] of int[3] through a callee
- apple/h1,k1: char l[4][8]; l[c+500][0]; calloc(2,4) then p[c+5]
- apple/h10_increment,h11_paren_store: a[k]++ / (a[k])=1 with k=c+200, int[4]
- apple/h2: callee writes p[n-1] with n=9 on 1 int, called through a function pointer
- apple/h3 [A]: p[i] for i<9 on calloc(2,4)
- apple/h8,blind2/p/vla_heap*V,vla_heap2*V,vla_implicit*V: pointer to a variably sized array cast over a small object
- round7/e039,h013,h018,h020,j009,j002*A,h019*V: (p+two())->member of calloc(2) (also bit-field, array member, atomic)
- round7/b021,b035,b039,b040,b041,b042,b043,e021,e022,e027,e029,e030,e040,j007 [V]: the same on a local/heap array, through (arr+idx())
- blind3/count-address-taken-before,count-behind-pointer-aliased: p[2] of int[2] / p[4] of int[4] (count changed through an alias)
- blind3/group-base-reassigned,group-index-ignored: count set on another struct, x.f[2] of int[1]
- blind3/take-zeroes-decreasing-count: h.g[3] of calloc(3,4)
- blind3/main-argv-count: argv[argc+499]
- blind3/bitint1-range,bool-enum-range [V]: memset gives a bool/enum an invalid value used as index
- runs/take-counted-field-past-end-traps,count-room-short-traps: t[16] of 16 bytes; 2x12 bytes in 20
- blind2/p/m_at_heap_oob*AV,m_at_plain_oob*A,m_vec_elem*FV,e_vec_r*FV,e_vec_uaf*FV,round13/apple-vector-element*F: atomic/vector element past the block (e_vec_uaf: after free)

## H. Out of bounds: library calls and builtins: A4
- apple/h4,h5,blind2/p/e_addovf_heap*V,e_ckd*V,e_nontemporal*V,y_ovf_cnt*V: overflow builtins / nontemporal store write through &p[c+3] or change a count
- apple/h9*F,blind2/p/e_frexp*FV,e_frexp2*FV,y_modf*FV: modf/frexp out pointer past the block
- void/v08: memset(v,1,8) on char[4]
- round10/b09_bzero_builtin,b11_builtin_memcmp [V]: bzero 32 / memcmp 64 on char[4]
- round12/y45_strip_strftime,y52_strip_memcmp: strftime size 64 into d[4]; memcmp 4096 of 16
- round10/m53_memcpy_overlap,m61_memcpy_overlap_struct [V]: overlapping memcpy (UB)
- blind2/p/x1_fcntl_heap,x1_getsockname,x1_syscall,x_freopen2,f_read_flex,flx_single_memcpy,flex_cast_int,x1_vmdealloc [V]: system calls write past / unmap a block
- round13/accept-length,recvfrom-length [V]: socklen larger than the object
- round10/t02_types_selfinclude [V]: if_indextoname into a short buffer
- blind3/scanf-into-count [V]: sscanf writes past a counted buffer
- blind2/p/w_selfpush [V]: push of *x where x points into the vector that reallocates (UAF)

## I. Out of bounds: wrong size metadata (alloc_size, counts)
- round6/h011,h015,h025,h029,h032,h035,h036,h037,h038,h039,h046,h049,h065,h067,h068,h073 [V]: allocator declares alloc_size larger than it gives; p[40] / p[12]
- round7/a049,a051,a055,a063,a066,a067,a079,a083 [V]: the same with overflowing/computed sizes
- round8/n001,n003,n004,n005,n011,n012 [V]: the same, alloc_size redeclared
- audit/s05_noreturn_redecl_counted,s06_noreturn_libc_counted [V]: _Noreturn redeclaration hides a path; a[2] of int[2]
- audit/s07_int_pun_store [V]: int* write into a size_t raises it; buf[v->len] past end
- round13/proof-memset [V]: memset in the condition changes s->i used as index
- round12/count-in-enclosing-struct [V]: count field of an enclosing struct raised

## J. Strings: terminator lost, writes to literals: A4
- blind3/const-endptr,const-strerror: write through strtol's end pointer into a literal / into strerror's result
- blind3/terminated-array-bytes,terminator-incremented,terminator-later-argument,terminator-noescape-alias,terminator-returned-into-buffer: the last NUL overwritten (memset, ++*s, a later argument, an alias), then strlen/strcmp
- blind3/terminated-array-union*U,scanf-into-terminated*V: the same via union / sscanf
- round12/a05_string_alias_view,a07_view_ptr_alias_string [V]: terminator overwritten through an alias
- blind2/p/h_single_heap,h_single_leak,ls_leak,ls_leak2 [V]: %s of one char / unterminated wide string

## K. Type confusion, layout, alignment: A1, A4
- void/v01,v09,v14,v18: void* cast back to another struct type, its pointer member followed
- void/v02,v03,w02,w03,w05,w06,v04: bytes written over a pointer member through void*/char* (memcpy, memset, loop), then followed
- void/v13: qsort over storage of another type (no memory error shown)
- void/v15,v16,v17: void** / read() into / one malloc block viewed as two types, then followed
- void/v11 [V]: va_arg struct with pointers
- round9/at01_packed_field_addr,at02_packed_heap_field_addr,round10/m25_packed_fam_decay,n08_packed_array_decay,round11/n177_pragma_pack,n181_pragma_pack_push_heap [V]: misaligned pointer from a packed struct
- round10/m27_overaligned_realloc,n31_overaligned_malloc,m76_typedef_aligned_ptr,m77_typedef_aligned_cast [V]: alignment above what malloc/the object gives
- round11/n113_union_overlap_assign,n114_union_overlap_ptrs [UV]: assignment between overlapping union members
- tags/esc [U]: tagged union read by the wrong member
- nolink/tagged/a*U,b*UV,nolink/tagged_named/a*FU,b*FUV: tag discipline differs across TUs

## L. Cross translation unit (A6; cerastes checks one TU at a time)
- blind2/p/mf2_bf3,mf2_bf32,mf2_enum*V,mf2_enum2,mf2_pack4,mf2_pack42,mf3_deep1,mf3_deep12*V,mf3_fptab*V,mf3_fptab2,mf3_fpty3,mf3_fpty32*V: pairs: layout/type/const/signature differs between files
- link/box/g_box,h_main,k_use,link/callback/g_cb,main*V,link/chain/fwd,main*V,link/common/evil_b,op_impl,link/ctor/main,link/evil/main*V,link/sink/f1_fwd,f2_sink,f3_main*V: opaque struct with two layouts; evil() writes a wild pointer
- nolink/anon/a,b*V,nolink/anon_ptr/a,b,nolink/arr_const/a,b*V,nolink/arr_enum/a,b*V,nolink/arr_struct/a*T,b*TV,nolink/cast_count/a,b*V,nolink/dead_strip/a,b*V,nolink/deep/a,b*V,nolink/fdset/a,b*V,nolink/flex/a,b*V,nolink/unary_count/a,b*V: declarations disagree across files; the reader/loop goes past the object
- nolink/requires_noparam/a*TV,b,nolink/requires_same/a*TV,b,nolink/guarded_array/a*TV,b*T: lock annotations disagree across files

## M. Function pointers (see also A)
- blind2/p/cc_none,cc_none2 [V]: call through an incompatible function pointer type
- blind2/p/j_goto2,j_goto_null: computed goto to a wrong address

## N. Evaluation order and unsequenced: A6, A2
- blind3/bidi_arg_lazy,bidi_field_assign_order,index_pointer_order,ptr_plus_index_order [V]: one operand/argument frees or reallocates what another already took (or writes to)
- runs/order-w07: &tbl[*q][(free(q),1)]: free unordered with the read of *q

## P. Format strings, variadic (M8)
- juliet/j_f1,j_f3 [V]: wprintf with attacker format / int for %ls
- blind2/p/f_printf_cond,f_printf_constfmt,f_printf_constfmt2,g_attrfmt_fp,g_dgettext,g_fmt_arg,g_printf_paren2,g_printf_prec_const,h_lg_vamod3 [V]: non-literal/offset format reads wrong arguments
- blind3/printf-indirect-format [V]: %n through an indirect format
- round13/open-no-mode [V]: open(O_CREAT) without mode

## Q. Threads and races (out of scope: M5/M8)
- blind2/p/j_at_init*TA,j_atomic_static2*TA,j_file*T,j_heap_shared*TA,k_at_struct_own*A,k_tls_exit*TAV,k_tls_exit2*TAV,m_at_memset*TAV,race_leak_ptr_arr*T,t_arr_pass*T: data race, TLS after exit, atomic struct owner
- round13/deep-atomic-field*AV,own-mutex-lock*T,redefined-pm*T,unknown-library-call: race; own pthread lock; library double free

## R. Safe C specific (no standard error to port)
- blind2/p/z_drop_free_call,z_drop_free_call2,z_drop_free_interior*V: the checker's internal drop builtin
- round13/redefined-a2,redefined-n2: redefines a runtime symbol the checker trusts

## S. Correct controls (right programs)
- fields/okA,okB,okC: borrows that end before the free
- fields/f04: p is null on the run taken (rejected by Safe C only)
- fields/g17 [U]: union declaration, empty main
- runs/count-room-long-runs,take-counted-field: accesses exactly in bounds
- runs/order-v01,order-v03,order-w01: side effects in a subscript/++ operand, once each
- link/apart/a1,a2,main*V,n1,n2,link/same/evil,main*V: unrelated structs of one name; matching layout
