"""pages_audit_d.py: Audit D's page items 1 to 13 (auditor-report-11.md)."""
D='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/doc/modules/ROOT/pages/'
def edit(name, pairs):
    p=D+name; s=open(p).read()
    for a,b in pairs:
        assert s.count(a)==1,(name,s.count(a),a[:90]); s=s.replace(a,b)
    open(p,'w').write(s)
edit('verifying.adoc',[
("function that is never verified is trusted for good.\n\nThe same holds for the file's global variables","""function that is never verified is trusted for good.

[#trusted-function-pointers]
A function pointer that this file did not make (a parameter of a function other files call, a pointer that a function
defined elsewhere returns or stores, a variable that other files can write) is trusted in the same way: it is null, or it points
to a function that meets the contract of its type. The file that turned the function into a pointer proves that,
when it is verified. Where this file does so itself, cerastes compares the function's _contract_ with
the type's; whether the function keeps its contract is proved where its body is verified
(xref:memory.adoc#function-pointers[Function pointers]).

The same holds for the file's global variables"""),
("One case is refused where this file shows it:","[#callbacks-that-come-back]\nOne case is refused where this file shows it:"),
("so a callback in\nan object that the contract leaves out is not counted, and neither is one that it was handed in an earlier call.","so a callback in\nan object that the contract leaves out is not counted, and neither is one that it was handed in an earlier call: with `set_hook(again); fire();`, where\n`fire` calls the stored callback and `again` calls `fire`, the file verifies and the program may never end."),
("  a function type with a function pointer\n  among its parameters or as its result, or a variadic one;","  a function type with a function pointer\n  among its parameters or as its result, with a parameter written as an array (`int a[]`: write `int *a`) or with `owning` on a parameter, or a variadic one;"),
("null are accepted); a function's name anywhere but where a function pointer is\n  expected;","null are accepted); a call through a pointer dereferenced twice (`+(**f)(x)+`); a function's name anywhere but where a function pointer is\n  expected; as a callback, `main`, a function of the C library, and one declared `pure` or not to return;"),
])
edit('memory.adoc',[
("A call through it needs an index in range, and nothing else:","A call through it needs an index in range and what the type's `requires` asks. No null test is needed where every element is given a function:"),
("* A call that could come back to its caller through a function pointer is refused\n  (`cerastes-function_pointer_recursion`). What a function","* A call that could come back to its caller through a function pointer is refused where this file shows it\n  (`cerastes-function_pointer_recursion`); that no other call comes back is trusted (xref:verifying.adoc#callbacks-that-come-back[What a result means]). What a function"),
("`push(&head, i)` in a loop: write the loop over a local whose address is not taken.","`push(&head, i)` in a loop: write the loop over a local whose address is not taken, in a function of its own. Give the local a value before\nthe first such call, `NULL` where the function only stores into it (`struct node *head = NULL; make(&head);`)."),
])
edit('annotations.adoc',[
("(in an `ensures`, its value on entry) or the result's name. An instance","(in an `ensures`, its value on entry), the result's name, or what a parameter of type pointer to pointer points to (`nodes(*n)`, beside `cerastes_owns(*n)`:\nxref:memory.adoc#list-by-reference[a list taken by reference]). An instance"),
("every ownership annotation is an instance, a pointer","every ownership annotation is an instance (but for that `cerastes_owns(*n)`), a pointer"),
("side of an assignment to one (a local whose address is not taken), or the operand","side of an assignment to one (a local whose address is taken at most as such an argument, `&head`), or the operand"),
("arguments are constants or variables. Anything else","arguments are constants (`-1` is none yet) or variables, or for a parameter that holds a list by reference the address of a link or of such a local. Anything else"),
("The argument is a pointer\nvariable whose address is not taken and that carries no marker, or,","The argument is a pointer\nvariable whose address is taken at most as an argument by reference and that carries no marker, or,"),
])
edit('tutorial/function-pointers.adoc',[
("A function becomes a pointer where its name is used as one: as an argument, in an assignment, in an\ninitializer. There cerastes proves that the function meets the type: it needs","A function becomes a pointer where its name is used as one: as an argument, in an assignment, in an\ninitializer, in a comparison (`f == add_one`). There cerastes proves that the function's contract meets the type: it needs"),
("A function without a contract promises nothing, so it satisfies only a type that promises nothing, such as a plain\n`int (*)(int)`.","A function without a contract promises nothing about its result, so it does not satisfy a type that does, such as `step_fn`. It satisfies a plain\n`int (*)(int)`."),
("An action whose own contract says nothing about the balance does not satisfy the\ntype, whatever its body does, since a caller goes by contracts (line 38 of the whole file):","An action that owns the account too, and whose contract says nothing about the balance,\ndoes not satisfy the type, whatever its body does, since a caller goes by contracts (line 38 of the whole file):"),
("needs an index inside the table and nothing more:","needs an index inside the table and what the type's `requires` asks. It needs no null test, since every element is given a function:"),
("== What is trusted\n\ncerastes proves every function that this file turns into a pointer. A pointer that comes from another\nfile may hold a function that was converted there, and cerastes trusts that it was proved there, as it\ntrusts the contract of a function that is only declared\n(xref:verifying.adoc[Verifying a program]).\n\nA function that could call itself again through a pointer is refused where cerastes can see it, since a function type has no\nmeasure yet (`cerastes-function_pointer_recursion`).",
"""One limit shows up in a larger file. While a contract holds a list, no function that may be called back may keep a value in a
`static` local. So `filter` is refused (`cerastes-unsupported_expression`, at `filter`) where the callback has a `static` local, and
also where the file merely contains another function with one that other files can call. Declare that other function `static`.

== What is trusted

For every function that this file turns into a pointer, cerastes proves that the function's contract meets the type. That the function
keeps its contract is proved where its body is: in this file, or when the file that defines it is verified. A pointer that comes from
another file is trusted to hold null or a function that meets the type
(xref:verifying.adoc#trusted-function-pointers[The single-unit assumption]).

A function type has no measure yet, so a function that could call itself again through a pointer is refused where this file shows it
(`cerastes-function_pointer_recursion`). Where it does not, as with a callback that was stored by an earlier call, cerastes trusts that the
calls end (xref:verifying.adoc#callbacks-that-come-back[What a result means])."""),
("Contracts that take a function pointer in a function type (a callback that takes a callback),","A function type that takes a function pointer (a callback that takes a callback),"),
("The ports of VeriFast's `byref.c` and `functions.c` are among the\ntests (`tests/memory/verifast/`), with VeriFast's own comments beside each change.","The ports of VeriFast's `byref.c` and `functions.c` are among the\ntests (`tests/memory/verifast/`); the head of each file lists what differs from the original (`functions.c` is ported without its\nfamilies of predicates)."),
])
print("ok")
