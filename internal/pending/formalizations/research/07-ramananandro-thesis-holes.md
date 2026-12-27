# What Ramananandro's thesis covers, and the holes it states

Read 2026-12-27 by the main session, at the owner's remark that virtual functions are "a stated hole in the thesis
that formalized the general case of classes". The survey of `research/03` had read only the thesis's web pages.

**Source:** T. Ramananandro, "Mechanized Formal Semantics and Verified Compilation for C++ Objects" (2012),
http://gallium.inria.fr/~tramanan/cpp/thesis/thesis.pdf, 351 pages, extracted with `pdftotext` and searched; read:
the chapter summaries of the introduction, §8.4 and §12.4 (future work of Parts I and II), §13.2, and the virtual
call rule of chapter 9. **Not read:** the rest. Quotations are the thesis's own words; section numbers are its own.
The thesis is a text to cite; its Coq archive grants no licence, so it is **[ideas]** in the README's classes.

## What it has

- Part I (chapters 4 to 8): the semantics of multiple inheritance, shared and repeated, in a language s++; a family
  of object layout algorithms and their correctness for field access and "polymorphic operations".
- Part II (chapters 9 to 12): construction and destruction in a language κ++; the lifetime of subobjects; a compiler
  to a language with virtual tables.
- **Virtual function calls are modelled.** The call rule (κ++-virtual-funcall, chapter 9) determines the
  *generalized dynamic type* of the object, which is what makes a call during construction or destruction dispatch
  to the class under construction, dispatches assuming the most-derived object has that type, adjusts `this`, and
  calls. "Dynamic type" occurs about 300 times in the text, "virtual function" about 190.
- **It is a semantics and a verified compiler. It has no program logic:** no rule for verifying a call, no
  contracts, no specification refinement between an overrider and what it overrides.

## The holes it states

| Hole | The thesis's words | Where | cerastes needs it |
|---|---|---|---|
| Pure virtual functions | "We currently do not handle pure virtual functions, or unimplemented virtual functions." | chapter 9, at the virtual call rule | when virtual dispatch is built (rejected through M7) |
| Argument conversion at dispatch | "we chose not to support such implicit casts in the semantics of s++, thus requiring the programmer to provide the function signature with the exactly right argument types"; dispatch is "first the non-virtual function selection, then the choice of the final overrider", and the first step is left to a compiler | §8.4.1.2 | the same; it is overload resolution (the README's G5) |
| Covariant return types | future work, with two designs sketched; Wasserrab's CoreC++ has them | §8.4.1.2 | the same |
| **The free store** | "Our κ++ language only features objects with a lifetime controlled by statement blocks." No `new`, no `delete` | §12.4.1.1 | **M7** |
| **Temporary objects** | "Our languages specified and formalized in this thesis are 3-address languages", so no unnamed objects from nested expressions | §12.4.1.2 | **M7** (references bind to them) |
| Arrays of scalars | "only considers structure arrays"; scalars are simulated by one-field structures | §8.4.1.1 | built in M4, from the C side |
| Bit-fields; unions; accessibility (`private`); PODs | future work | §8.4.1.3 to §8.4.2.1 | M8 |
| Exceptions | future work | §13.2.1 | M8 |
| **Templates** | "templates are out of the scope of our work"; it points to Siek and Taha | §8.4.1.2 footnote, §13.2.2 | **M5, M6** |
| Concurrency | future work | §13.2.3 | M8 |

## What it changes in `research/03`

- The coverage matrix's "Y" for Ramananandro under inheritance and virtual functions stands for dispatch and the
  dynamic type during construction, and should carry the three dispatch holes above.
- Its "?" for `new`/`delete` and for references and temporaries is **N**: both are stated future work.
- For a verifier the larger hole is the one the thesis does not list because it was never its subject: a proof rule
  for a virtual call and its soundness. BRiCk has such rules (`logic/dispatch.v`; `semantics/dispatch.v` is
  AGPL-3.0, so [ideas]); CoreC++ (AFP, BSD, [port]) has the dispatch semantics with covariant returns.
