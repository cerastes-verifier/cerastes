# T-A, the IL column: every attribute position (il-analyst, M5b session 2; pin 76cfd06573, cerastes's configuration)

Tools: `scripts/cerastes-fe.sh --c23|--c++20 --il_display`; `build/cerastes verify --cerastes_verify_selftest=silicon_timeout` (no prover). Generator `build/m5b/s2/ila/gen.py`, per-probe files `probes/<position>/<form>.{c,cpp}{,.il,.err,.verify,.vpr}`, raw `results.all.json`, full matrix `matrix.txt`.

Forms: omp `[[omp::directive(parallel)]]`, ctor `[[gnu::constructor]]`, unk `[[nosuch::attr(1)]]`, mu `[[maybe_unused]]`, nd `[[nodiscard]]`, gctor `__attribute__((constructor))`, gunk `__attribute__((nosuch_attr(1)))`, gunu `__attribute__((unused))`, al `alignas(16)`. `__declspec(noinline)` and `__declspec(nosuch_ds)` are front-end errors at every position in this mode (#77-D/#20; no column).

Cells: **D** accepted, no attribute entry referenced anywhere in the IL, **Viper written**; d the same but cerastes refuses the program for another reason (the baseline is refused too: latent); H held in the IL and refused with `cerastes-unrecognized_attribute`/`unsupported_attribute`; h held, refused for another reason; **G** held in the IL, Viper written (cerastes does not check that entry; expected for mu/nd/gunu); - front-end error; . not run. base: the program without the attribute (V Viper written, X cerastes refuses it, E front-end error).

The `@` of a position is the attribute. `int main(void) { return 0; }` is appended where there is no main. An attribute entry counts as held when any IL entry refers to it (`attributes:`), also from a function's memory region (il_display then prints no block for the attribute itself).

| position | source (`@` = attribute) | lang | base | omp | ctor | unk | mu | nd | gctor | gunk | gunu | al |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| AD.file | `@;` | C | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| AD.file | `@;` | C++ | V | **D** | - | **D** | - | - | - | **D** | - | - |
| AD.namespace | `namespace N { @; }` | C++ | V | **D** | - | **D** | - | - | - | **D** | - | - |
| AD.unnamed-ns | `namespace { @; }` | C++ | V | **D** | - | **D** | - | - | - | **D** | - | - |
| AD.linkage-block | `extern "C" { @; }` | C++ | V | **D** | - | **D** | - | - | - | **D** | - | - |
| AD.linkage-nobrace | `extern "C" @;` | C++ | V | **D** | - | **D** | - | - | - | **D** | - | - |
| AD.class | `struct S { @; int m; };` | C, C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| AD.union | `union U { @; int m; };` | C, C++ | X | d | d | d | d | d | d | d | d | d |
| AD.block | `void f(void) { @; }` | C | V | H | H | H | **G** | **G** | H | H | **G** | **D** |
| AD.block | `void f(void) { @; }` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| AD.block-end | `void f(void) { int x = 0; x = 1; @; }` | C | V | H | H | H | **G** | **G** | H | H | **G** | **D** |
| AD.block-end | `void f(void) { int x = 0; x = 1; @; }` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| AD.switch-before-case | `void f(int x) { switch (x) { @; case 1: break; } }` | C | V | h | h | h | h | h | h | h | h | d |
| AD.switch-before-case | `void f(int x) { switch (x) { @; case 1: break; } }` | C++ | V | h | h | h | h | h | h | h | h | - |
| AD.after-label | `void f(void) { L: @; }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| AD.after-case | `void f(int x) { switch (x) { case 1: @; break; } }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| AD.__extension__ | `__extension__ @;` | C | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| AD.__extension__ | `__extension__ @;` | C++ | V | **D** | - | **D** | - | - | - | **D** | - | - |
| AD.template-uninst | `template <class T> void f(T) { @; }` | C++ | X | h | h | h | h | h | h | h | h | - |
| AD.template-inst | `template <class T> void f(T) { @; } // void g() { f(1); }` | C++ | X | h | h | h | h | h | h | h | h | - |
| AD.class-template | `template <class T> struct S { @; };` | C++ | X | d | d | d | d | d | d | d | d | d |
| AD.lambda-body | `void g() { auto l = [] { @; }; l(); }` | C++ | X | h | h | h | h | h | h | h | h | - |
| AD.requires-body | `template <class T> concept C = requires { @; typename T; };` | C++ | E | - | - | - | - | - | - | - | - | - |
| D.before | `@ int x;` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| D.after-type | `int @ x;` | C | V | H | H | H | - | - | H | H | **G** | H |
| D.after-type | `int @ x;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| D.after-declarator-id | `int x @;` | C | V | H | H | H | **G** | **G** | H | H | **G** | - |
| D.after-declarator-id | `int x @;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| D.after-declarator-id-init | `int x @ = 1;` | C | V | H | H | H | **G** | **G** | H | H | **G** | - |
| D.after-declarator-id-init | `int x @ = 1;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| D.second-declarator | `int x, @ y;` | C, C++ | V | - | - | - | - | - | H | H | **G** | - |
| D.second-after-id | `int x, y @;` | C | V | H | H | H | **G** | **G** | H | H | **G** | - |
| D.second-after-id | `int x, y @;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| D.between-specifiers | `static @ int x;` | C | V | - | - | - | - | - | H | H | **G** | H |
| D.between-specifiers | `static @ int x;` | C++ | V | - | - | - | - | - | H | H | **G** | - |
| D.after-cv | `const int @ x = 1;` | C | V | H | H | H | - | - | H | H | **G** | H |
| D.after-cv | `const int @ x = 1;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| D.after-long | `long @ long x;` | C | V | - | - | - | - | - | H | H | **G** | H |
| D.after-long | `long @ long x;` | C++ | V | - | - | - | - | - | H | H | **G** | - |
| D.ptr | `int * @ p;` | C | V | H | H | H | - | **G** | H | H | **G** | - |
| D.ptr | `int * @ p;` | C++ | V | H | H | H | - | **G** | H | H | **G** | H |
| D.ptr-const | `int * const @ p = 0;` | C | X | H | H | H | - | h | H | H | h | - |
| D.ptr-const | `int * const @ p = 0;` | C++ | X | H | H | H | - | h | H | H | h | H |
| D.ptr-ptr | `int * * @ p;` | C | V | H | H | H | - | **G** | H | H | **G** | - |
| D.ptr-ptr | `int * * @ p;` | C++ | V | H | H | H | - | **G** | H | H | **G** | H |
| D.paren-declarator | `int (@ x);` | C, C++ | V | - | H | - | - | - | H | H | **G** | - |
| D.paren-ptr | `int (* @ fp)(void);` | C | X | H | H | H | - | h | H | H | h | - |
| D.paren-ptr | `int (* @ fp)(void);` | C++ | X | H | H | H | - | h | H | H | h | H |
| D.ref | `int g; int & @ r = g;` | C++ | X | H | H | H | - | h | H | H | h | H |
| D.rvref | `int && @ r = 1;` | C++ | X | H | H | H | - | h | H | H | h | H |
| D.memptr | `struct S { int a; }; int S::* @ pm = &S::a;` | C++ | X | H | H | H | - | h | H | H | h | H |
| D.array-suffix | `int a[2] @;` | C | V | H | H | H | - | **G** | H | H | **G** | - |
| D.array-suffix | `int a[2] @;` | C++ | V | H | H | H | - | **G** | H | H | **G** | H |
| D.array-suffix-mid | `int a[2] @ [3];` | C | V | H | H | H | - | **G** | H | H | **G** | - |
| D.array-suffix-mid | `int a[2] @ [3];` | C++ | V | H | H | H | - | **G** | H | H | **G** | H |
| D.asm-label | `int x __asm__("y") @;` | C, C++ | X | - | - | - | - | - | H | H | h | - |
| D.before-asm-label | `int x @ __asm__("y");` | C | X | H | H | H | h | h | H | H | h | - |
| D.before-asm-label | `int x @ __asm__("y");` | C++ | X | H | H | H | h | h | H | H | h | H |
| D.extern | `@ extern int x;` | C, C++ | X | H | H | H | h | h | H | H | h | H |
| D.thread-local | `static @ _Thread_local int x;` | C | X | - | - | - | - | - | H | H | h | H |
| D.thread-local | `static @ _Thread_local int x;` | C++ | X | - | - | - | - | - | H | H | h | - |
| D.auto-type | `auto @ x = 1;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| D.auto-type-c | `auto x @ = 1;` | C | V | H | H | H | **G** | **G** | H | H | **G** | - |
| D.decltype | `decltype(1) @ x = 1;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| D.typedef-name-type | `typedef int T; T @ x;` | C | V | H | H | H | - | - | H | H | **G** | H |
| D.typedef-name-type | `typedef int T; T @ x;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| D.typeof | `typeof(int) @ x;` | C | V | H | H | H | - | - | H | H | **G** | H |
| D.constexpr | `constexpr int @ x = 1;` | C | E | - | - | - | - | - | - | - | - | - |
| D.constexpr | `constexpr int @ x = 1;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| D.static_assert-before | `@ static_assert(1, "");` | C, C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| D.static_assert-after | `static_assert(1, "") @;` | C, C++ | V | - | - | - | - | - | - | - | - | - |
| D.static_assert-block | `void f(void) { @ static_assert(1, ""); }` | C, C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| D.static_assert-class | `struct S { @ static_assert(1, ""); int m; };` | C, C++ | V | - | - | - | - | - | - | - | - | - |
| T.typedef-before | `@ typedef int T;` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| T.typedef-after-type | `typedef int @ T;` | C | V | H | H | H | - | - | H | H | **G** | - |
| T.typedef-after-type | `typedef int @ T;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| T.typedef-after-id | `typedef int T @;` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| T.typedef-mid | `typedef @ int T;` | C, C++ | V | - | - | - | - | - | H | H | **G** | - |
| T.alias-before | `@ using T = int;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| T.alias-after-name | `using T @ = int;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| T.alias-type-id | `using T = int @;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| T.alias-type-id-ptr | `using T = int * @;` | C++ | V | H | H | H | - | **G** | H | H | **G** | **D** |
| U.using-decl-before | `namespace N { int y; } @ using N::y;` | C++ | V | **G** | **G** | **G** | **G** | **G** | **G** | **G** | **G** | - |
| U.using-decl-after | `namespace N { int y; } using N::y @;` | C++ | V | **G** | **G** | **G** | **G** | **G** | **G** | **G** | **G** | - |
| U.using-directive | `namespace N { int y; } @ using namespace N;` | C++ | V | **G** | **G** | **G** | **G** | **G** | **G** | **G** | **G** | - |
| U.using-enum | `enum class E { a }; @ using enum E;` | C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| U.using-decl-class | `struct B { int m; }; struct D : B { @ using B::m; };` | C++ | X | h | h | h | h | h | h | h | h | - |
| N.before | `@ namespace N { int y; }` | C++ | V | - | - | - | - | - | - | - | - | - |
| N.after-keyword | `namespace @ N { int y; }` | C++ | V | **G** | **G** | **G** | **G** | **G** | **G** | **G** | **G** | - |
| N.after-name | `namespace N @ { int y; }` | C++ | V | - | - | - | - | - | **G** | **G** | **G** | - |
| N.nested | `namespace A:: @ B { int y; }` | C++ | V | - | - | - | - | - | - | - | - | - |
| N.anonymous | `namespace @ { int y; }` | C++ | V | **G** | **G** | **G** | **G** | **G** | **G** | **G** | **G** | - |
| N.inline | `inline @ namespace N { int y; }` | C++ | V | - | - | - | - | - | - | - | - | - |
| N.alias-before | `namespace N {} @ namespace M = N;` | C++ | V | - | - | - | - | - | - | - | - | - |
| N.alias-after-name | `namespace N {} namespace M @ = N;` | C++ | V | - | - | - | - | - | - | - | - | - |
| N.alias-after-kw | `namespace N {} namespace @ M = N;` | C++ | V | - | - | - | - | - | - | - | - | - |
| L.before | `@ extern "C" int f(void);` | C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| L.after | `extern "C" @ int f(void);` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| L.block-before | `@ extern "C" { int y; }` | C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| L.block-brace | `extern "C" @ { int y; }` | C++ | V | - | - | - | - | - | - | - | - | - |
| ASM.before | `@ __asm__("");` | C, C++ | X | h | h | h | h | h | h | h | h | - |
| ASM.block | `void f(void) { @ __asm__(""); }` | C, C++ | X | h | h | h | h | h | h | h | h | - |
| C.before | `@ struct S { int m; };` | C, C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| C.head | `struct @ S { int m; };` | C | V | H | H | H | **G** | **G** | H | H | **G** | - |
| C.head | `struct @ S { int m; };` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| C.after-name | `struct S @ { int m; };` | C, C++ | V | - | - | - | - | - | - | - | - | - |
| C.after-close | `struct S { int m; } @;` | C | V | **D** | **D** | **D** | - | - | H | H | **G** | **D** |
| C.after-close | `struct S { int m; } @;` | C++ | V | **D** | **D** | **D** | **D** | **D** | H | H | **G** | **D** |
| C.after-close-var | `struct S { int m; } @ v;` | C | V | H | H | H | - | - | H | H | **G** | H |
| C.after-close-var | `struct S { int m; } @ v;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| C.union-head | `union @ U { int m; };` | C | X | H | H | H | h | h | H | H | h | - |
| C.union-head | `union @ U { int m; };` | C++ | X | H | H | H | h | h | H | H | h | H |
| C.unnamed | `struct @ { int m; } v;` | C | V | H | H | H | **G** | **G** | H | H | **G** | - |
| C.unnamed | `struct @ { int m; } v;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| C.forward | `struct @ S;` | C | V | H | H | H | **G** | **G** | H | H | **G** | - |
| C.forward | `struct @ S;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| C.forward-before | `@ struct S;` | C, C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| C.forward-after | `struct S @;` | C | V | **D** | **D** | **D** | - | - | **D** | **D** | **D** | **D** |
| C.forward-after | `struct S @;` | C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| C.elaborated-use | `struct S { int m; }; struct @ S v;` | C, C++ | V | - | - | - | - | - | H | H | **G** | - |
| C.elaborated-after | `struct S { int m; }; struct S @ v;` | C | V | H | H | H | - | - | H | H | **G** | H |
| C.elaborated-after | `struct S { int m; }; struct S @ v;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| C.final | `struct S final @ { int m; };` | C++ | V | - | - | - | - | - | - | - | - | - |
| C.class-kw | `class @ K { int m; };` | C++ | X | H | H | H | h | h | H | H | h | H |
| C.no-declarator-var | `@ struct { int m; };` | C, C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| M.before | `struct S { @ int m; };` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| M.after-type | `struct S { int @ m; };` | C | V | H | H | H | - | - | H | H | **G** | H |
| M.after-type | `struct S { int @ m; };` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| M.after-id | `struct S { int m @; };` | C | V | H | H | H | **G** | **G** | H | H | **G** | - |
| M.after-id | `struct S { int m @; };` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| M.second | `struct S { int m, @ n; };` | C, C++ | V | - | - | - | - | - | H | H | **G** | - |
| M.ptr | `struct S { int * @ p; };` | C | V | H | H | H | - | **G** | H | H | **G** | - |
| M.ptr | `struct S { int * @ p; };` | C++ | V | H | H | H | - | **G** | H | H | **G** | H |
| M.array | `struct S { int a[2] @; };` | C | V | H | H | H | - | **G** | H | H | **G** | - |
| M.array | `struct S { int a[2] @; };` | C++ | V | H | H | H | - | **G** | H | H | **G** | H |
| M.bitfield-before-colon | `struct S { int m @ : 3; };` | C, C++ | X | h | h | h | h | h | h | h | h | - |
| M.bitfield-after | `struct S { int m : 3 @; };` | C, C++ | X | - | - | - | - | - | h | h | h | - |
| M.bitfield-unnamed | `struct S { int @ : 3; int n; };` | C | X | H | h | H | - | - | h | H | h | - |
| M.bitfield-unnamed | `struct S { int @ : 3; int n; };` | C++ | X | H | h | H | h | h | h | H | h | h |
| M.default-init | `struct S { int m @ = 1; };` | C++ | X | H | H | H | h | h | H | H | h | H |
| M.after-init | `struct S { int m = 1 @; };` | C++ | X | - | - | - | - | - | - | - | - | - |
| M.static | `struct S { @ static int m; };` | C++ | X | H | H | H | h | h | H | H | h | H |
| M.fn-before | `struct S { @ void f(); };` | C++ | X | H | H | H | h | h | H | H | h | - |
| M.fn-after-id | `struct S { void f @ (); };` | C++ | X | H | H | H | h | h | H | H | h | - |
| M.fn-after-params | `struct S { void f() @; };` | C++ | X | H | H | H | - | h | H | H | h | - |
| M.fn-after-const | `struct S { void f() const @; };` | C++ | X | H | H | H | - | h | H | H | h | - |
| M.fn-after-ref | `struct S { void f() & @; };` | C++ | X | H | H | H | - | h | H | H | h | - |
| M.fn-after-noexcept | `struct S { void f() noexcept @; };` | C++ | X | H | H | H | - | h | H | H | h | - |
| M.fn-def-before-body | `struct S { void f() @ {} };` | C++ | X | H | H | H | - | h | H | H | h | - |
| M.fn-after-override | `struct B { virtual void f(); }; struct D : B { void f() override @; };` | C++ | X | - | - | - | - | - | H | H | h | - |
| M.fn-after-final | `struct B { virtual void f(); }; struct D : B { void f() final @; };` | C++ | X | - | - | - | - | - | H | H | h | - |
| M.fn-after-pure | `struct B { virtual void f() = 0 @; };` | C++ | X | - | - | - | - | - | - | - | - | - |
| M.ctor-before | `struct S { @ S(); };` | C++ | X | H | H | H | h | h | H | H | h | - |
| M.ctor-after | `struct S { S() @; };` | C++ | X | H | H | H | - | h | H | H | h | - |
| M.ctor-body | `struct S { int a; S() @ : a(0) {} };` | C++ | X | H | H | H | - | h | H | H | h | - |
| M.ctor-default-before | `struct S { @ S() = default; };` | C++ | X | H | H | H | h | h | H | H | h | - |
| M.ctor-default-after | `struct S { S() @ = default; };` | C++ | X | H | H | H | - | h | H | H | h | - |
| M.ctor-default-end | `struct S { S() = default @; };` | C++ | X | - | - | - | - | - | - | - | - | - |
| M.ctor-delete-after | `struct S { S() @ = delete; };` | C++ | X | H | - | H | - | h | - | H | h | - |
| M.ctor-outclass-default | `struct S { S(); }; @ S::S() = default;` | C++ | X | H | H | H | h | h | H | H | h | - |
| M.dtor | `struct S { ~S() @; };` | C++ | X | H | H | H | - | h | H | H | h | - |
| M.conversion | `struct S { operator int @ (); };` | C++ | X | H | d | H | d | d | d | H | d | d |
| M.conversion-after | `struct S { operator int() @; };` | C++ | X | H | H | H | - | h | H | H | h | - |
| M.operator | `struct S { int operator+(int) @; };` | C++ | X | H | H | H | - | h | H | H | h | - |
| M.friend-before | `struct S { @ friend void f(); };` | C++ | X | - | - | - | - | - | H | H | h | - |
| M.friend-mid | `struct S { friend @ void f(); };` | C++ | X | - | - | - | - | - | H | H | h | - |
| M.friend-after | `struct S { friend void f() @; };` | C++ | X | - | - | - | - | h | H | H | h | - |
| M.friend-class | `class C; struct S { @ friend class C; };` | C++ | X | d | d | d | d | d | d | d | d | d |
| M.friend-def | `struct S { @ friend void f() {} };` | C++ | X | H | H | H | h | h | H | H | h | - |
| M.access | `class S { @ public: int m; };` | C++ | V | - | - | - | - | - | - | - | - | - |
| M.access-after | `class S { public @: int m; };` | C++ | V | - | - | - | - | - | - | - | - | - |
| M.outclass-def | `struct S { void f(); }; @ void S::f() {}` | C++ | X | H | H | H | h | h | H | H | h | - |
| M.outclass-def-after | `struct S { void f(); }; void S::f() @ {}` | C++ | X | H | H | H | - | h | H | H | h | - |
| B.base-before | `struct B {}; struct D : @ B {};` | C++ | X | h | h | h | h | h | h | h | h | - |
| B.base-after-virtual | `struct B {}; struct D : virtual @ B {};` | C++ | X | - | - | - | - | - | - | - | - | - |
| B.base-after-access | `struct B {}; struct D : public @ B {};` | C++ | X | - | - | - | - | - | - | - | - | - |
| B.base-after-name | `struct B {}; struct D : B @ {};` | C++ | X | - | - | - | - | - | - | - | - | - |
| E.before | `@ enum E { a };` | C, C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| E.head | `enum @ E { a };` | C | V | H | H | H | **G** | **G** | H | H | **G** | - |
| E.head | `enum @ E { a };` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| E.after-name | `enum E @ { a };` | C, C++ | V | - | - | - | - | - | - | - | - | - |
| E.after-close | `enum E { a } @;` | C | V | **D** | **D** | **D** | - | - | **D** | **D** | **D** | **D** |
| E.after-close | `enum E { a } @;` | C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| E.after-close-var | `enum E { a } @ v;` | C | V | H | H | H | - | - | H | H | **G** | H |
| E.after-close-var | `enum E { a } @ v;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| E.class-head | `enum class @ E { a };` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| E.base | `enum E : int @ { a };` | C | V | H | H | H | - | - | H | H | **G** | **D** |
| E.base | `enum E : int @ { a };` | C++ | V | H | H | H | **D** | **D** | H | H | **G** | **D** |
| E.opaque | `enum @ E : int;` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| E.enumerator-after | `enum E { a @ };` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| E.enumerator-init | `enum E { a @ = 1 };` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| E.enumerator-before | `enum E { @ a };` | C, C++ | V | - | - | - | - | - | - | - | - | - |
| E.enumerator-after-comma | `enum E { a, b @, c };` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| F.decl-before | `@ int f(void);` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| F.decl-after-type | `int @ f(void);` | C | V | H | H | H | - | - | H | H | **G** | - |
| F.decl-after-type | `int @ f(void);` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| F.decl-after-id | `int f @ (void);` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| F.decl-after-params | `int f(void) @;` | C, C++ | V | H | H | H | - | **G** | H | H | **G** | - |
| F.def-before | `@ void f(void) {}` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| F.def-after-id | `void f @ (void) {}` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| F.def-before-body | `void f(void) @ {}` | C, C++ | V | H | H | H | - | **G** | H | H | **G** | - |
| F.ret-ptr | `int * @ f(void);` | C, C++ | V | H | H | H | - | **G** | H | H | **G** | - |
| F.trailing | `auto f() -> int @;` | C++ | V | H | H | H | **D** | **D** | H | H | **G** | **D** |
| F.trailing-ptr | `auto f() -> int * @;` | C++ | V | H | H | H | - | **G** | H | H | **G** | **D** |
| F.trailing-def | `auto f() -> int @ { return 0; }` | C++ | V | H | H | H | **D** | **D** | H | H | **G** | **D** |
| F.noexcept | `void f() noexcept @;` | C++ | V | H | H | H | - | **G** | H | H | **G** | - |
| F.try-block | `void f() @ try {} catch (...) {}` | C++ | X | H | H | H | - | h | H | H | h | - |
| F.old-style | `@ int f(a) int a; { return a; }` | C | E | - | - | - | - | - | - | - | - | - |
| F.old-style-param | `int f(a) @ int a; { return a; }` | C | E | - | - | - | - | - | - | - | - | - |
| F.old-style-after | `int f(a) int a @; { return a; }` | C | E | - | - | - | - | - | - | - | - | - |
| P.before | `void f(@ int x);` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| P.after-type | `void f(int @ x);` | C | V | H | H | H | - | - | H | H | **G** | - |
| P.after-type | `void f(int @ x);` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| P.after-id | `void f(int x @);` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| P.unnamed | `void f(int @);` | C | V | H | H | H | - | - | H | H | **G** | - |
| P.unnamed | `void f(int @);` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| P.def-before | `void f(@ int x) {}` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| P.def-after-id | `void f(int x @) {}` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| P.void | `void f(@ void);` | C, C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | - |
| P.void-after | `void f(void @);` | C | V | **D** | **D** | **D** | - | - | **D** | **D** | **D** | - |
| P.void-after | `void f(void @);` | C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| P.ptr | `void f(int * @ p);` | C, C++ | V | H | H | H | - | **G** | H | H | **G** | - |
| P.array | `void f(int a[2] @);` | C, C++ | V | H | H | H | - | **G** | H | H | **G** | - |
| P.array-static | `void f(int a[static @ 2]);` | C | X | - | - | - | - | - | - | - | - | - |
| P.ellipsis | `void f(int, @ ...);` | C, C++ | X | - | - | - | - | - | - | - | - | - |
| P.default | `void f(int x @ = 1);` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| P.fnptr-param | `void (*fp)(@ int);` | C, C++ | X | h | h | h | h | h | h | h | h | - |
| P.this-like | `struct S { void f(@ int); };` | C++ | X | H | H | H | h | h | H | H | h | - |
| TP.before-template | `@ template <class T> void f(T);` | C++ | X | - | - | - | - | - | - | - | - | - |
| TP.after-head | `template <class T> @ void f(T);` | C++ | X | H | H | H | h | h | H | H | h | - |
| TP.param-before | `template <@ class T> void f(T);` | C++ | X | - | - | - | - | - | - | - | - | - |
| TP.param-after-kw | `template <class @ T> void f(T);` | C++ | X | - | - | - | - | - | - | - | - | - |
| TP.param-nontype-before | `template <@ int N> struct S {};` | C++ | X | d | d | d | d | d | d | d | d | d |
| TP.param-nontype-after | `template <int N @> struct S {};` | C++ | X | d | - | d | - | - | - | d | - | - |
| TP.param-template | `template <template <class> class @ TT> struct S {};` | C++ | X | - | - | - | - | - | - | - | - | - |
| TP.class-head | `template <class T> struct @ S { T m; };` | C++ | X | H | H | H | h | h | H | H | h | H |
| TP.class-specialization | `template <class T> struct S {}; template <> struct @ S<int> {};` | C++ | X | H | H | H | h | h | H | H | h | H |
| TP.partial | `template <class T> struct S {}; template <class T> struct @ S<T *> {};` | C++ | X | H | H | H | h | h | H | H | h | H |
| TP.spec-before | `template <class T> void f(T) {} @ template <> void f<int>(int) {}` | C++ | X | - | - | - | - | - | - | - | - | - |
| TP.spec-after | `template <class T> void f(T) {} template <> @ void f<int>(int) {}` | C++ | X | H | H | H | h | h | H | H | h | - |
| TP.inst-before | `template <class T> void f(T) {} @ template void f<int>(int);` | C++ | X | - | - | - | - | - | - | - | - | - |
| TP.inst-after | `template <class T> void f(T) {} template @ void f<int>(int);` | C++ | X | d | d | d | d | d | H | H | h | d |
| TP.inst-end | `template <class T> void f(T) {} template void f<int>(int) @;` | C++ | X | H | - | H | - | h | H | H | h | - |
| TP.inst-class | `template <class T> struct S {}; template struct @ S<int>;` | C++ | X | - | - | - | - | - | H | H | h | - |
| TP.extern-inst | `template <class T> struct S {}; extern template struct @ S<int>;` | C++ | X | - | - | - | - | - | H | H | h | - |
| TP.deduction-before | `template <class T> struct S { S(T); }; template <class T> @ S(T) -> S<T>;` | C++ | X | d | d | d | d | d | d | d | d | d |
| TP.deduction-after | `template <class T> struct S { S(T); }; template <class T> S(T) -> S<T> @;` | C++ | X | - | - | - | d | d | - | - | - | d |
| TP.concept | `template <class T> concept @ C = true;` | C++ | X | - | - | - | - | - | - | - | - | - |
| TP.concept-before | `template <class T> @ concept C = true;` | C++ | X | - | - | - | - | - | - | - | - | - |
| TP.requires-clause | `template <class T> requires true @ void f(T);` | C++ | X | H | H | H | h | h | H | H | h | - |
| TP.requires-trailing | `template <class T> void f(T) requires true @;` | C++ | X | - | - | - | - | - | - | - | - | - |
| TP.requires-param | `template <class T> concept C = requires(@ T x) { x; };` | C++ | X | h | h | h | h | h | h | h | h | - |
| TP.template-arg | `template <class T> struct V {}; V<int @> v;` | C++ | X | H | H | H | d | d | H | H | h | d |
| TP.fn-template-uninst-stmt | `template <class T> void f(T) { @ ; }` | C++ | X | h | h | h | h | h | h | h | h | - |
| TP.fn-template-inst-stmt | `template <class T> void f(T) { @ ; } // void g() { f(1); }` | C++ | X | h | h | h | h | h | h | h | h | - |
| TP.variable-template | `template <class T> @ int v = 0;` | C++ | X | H | H | H | h | h | H | H | h | H |
| X.sizeof | `void f(void) { (void)sizeof(int @); }` | C | V | **D** | **D** | **D** | - | - | **D** | **D** | **D** | **D** |
| X.sizeof | `void f(void) { (void)sizeof(int @); }` | C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| X.sizeof-before | `void f(void) { (void)sizeof(@ int); }` | C | V | - | - | - | - | - | **D** | **D** | **D** | **D** |
| X.sizeof-before | `void f(void) { (void)sizeof(@ int); }` | C++ | V | - | - | - | - | - | **D** | **D** | **D** | - |
| X.sizeof-ptr | `void f(void) { (void)sizeof(int * @); }` | C, C++ | V | **D** | **D** | **D** | - | **D** | **D** | **D** | **D** | **D** |
| X.sizeof-array | `void f(void) { (void)sizeof(int[2] @); }` | C, C++ | V | **D** | **D** | **D** | - | **D** | **D** | **D** | **D** | **D** |
| X.alignof | `void f(void) { (void)alignof(int @); }` | C | V | **D** | **D** | **D** | - | - | **D** | **D** | **D** | **D** |
| X.alignof | `void f(void) { (void)alignof(int @); }` | C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| X.cast | `void f(void) { (void)(int @)1; }` | C | V | **D** | **D** | **D** | - | - | **D** | **D** | **D** | **D** |
| X.cast | `void f(void) { (void)(int @)1; }` | C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| X.cast-ptr | `void f(void) { (void)(int * @)0; }` | C, C++ | V | **D** | **D** | **D** | - | **D** | **D** | **D** | **D** | **D** |
| X.static_cast | `void f() { (void)static_cast<int @>(1); }` | C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| X.new | `void f() { delete new int @; }` | C++ | X | d | d | d | d | d | d | d | d | d |
| X.new-paren | `void f() { delete new (int @); }` | C++ | X | d | d | d | d | d | d | d | d | d |
| X.new-array | `void f() { delete[] new int[2] @; }` | C++ | X | d | d | d | - | d | d | d | d | d |
| X.new-ptr | `void f() { delete new int * @; }` | C++ | X | d | d | d | - | d | d | d | d | d |
| X.functional-cast-decltype | `void f() { (void)sizeof(decltype(1) @); }` | C++ | V | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** | **D** |
| X.compound-literal | `void f(void) { (void)(int @){0}; }` | C | V | **D** | **D** | **D** | - | - | **D** | **D** | **D** | **D** |
| X.compound-literal-before | `void f(void) { (void)(@ int){0}; }` | C | V | - | - | - | - | - | **D** | **D** | **D** | **D** |
| X.generic | `void f(void) { (void)_Generic(1, int @: 1, default: 0); }` | C | X | d | d | d | - | - | d | d | d | d |
| X.offsetof | `struct S { int m; }; void f(void) { (void)__builtin_offsetof(struct S @, m); }` | C | X | d | d | d | - | - | d | d | d | d |
| X.offsetof | `struct S { int m; }; void f(void) { (void)__builtin_offsetof(struct S @, m); }` | C++ | X | d | d | d | d | d | d | d | d | d |
| X.catch-before | `void f() { try {} catch (@ int x) {} }` | C++ | X | h | h | h | h | h | h | h | h | - |
| X.catch-after | `void f() { try {} catch (int x @) {} }` | C++ | X | h | h | h | h | h | h | h | h | - |
| X.catch-type | `void f() { try {} catch (int @) {} }` | C++ | X | d | d | d | d | d | d | d | d | d |
| LM.after-introducer | `void g() { auto l = [] @ () {}; l(); }` | C++ | X | H | H | H | h | h | H | H | h | - |
| LM.after-introducer-noparams | `void g() { auto l = [] @ {}; l(); }` | C++ | X | H | H | H | h | h | H | H | h | - |
| LM.after-params | `void g() { auto l = [] () @ {}; l(); }` | C++ | X | H | H | H | - | h | H | H | h | - |
| LM.after-mutable | `void g() { auto l = [] () mutable @ {}; l(); }` | C++ | X | H | H | H | - | h | H | H | h | - |
| LM.after-noexcept | `void g() { auto l = [] () noexcept @ {}; l(); }` | C++ | X | H | H | H | - | h | H | H | h | - |
| LM.after-trailing | `void g() { auto l = [] () -> int @ { return 0; }; l(); }` | C++ | X | H | H | H | d | d | H | H | h | d |
| LM.param-before | `void g() { auto l = [] (@ int x) {}; l(1); }` | C++ | X | H | H | H | h | h | H | H | h | - |
| LM.param-after | `void g() { auto l = [] (int x @) {}; l(1); }` | C++ | X | H | H | H | h | h | H | H | h | - |
| LM.template-head | `void g() { auto l = [] <class T> @ (T) {}; l(1); }` | C++ | X | H | H | H | h | h | H | H | h | - |
| LM.before | `void g() { auto l = @ [] {}; l(); }` | C++ | X | - | - | - | - | - | - | - | - | - |
| LM.capture | `void g() { int y = 0; auto l = [@ y] {}; l(); }` | C++ | X | - | - | - | - | - | - | - | - | - |
| S.null | `void f(void) { @ ; }` | C | V | H | H | H | **G** | **G** | H | H | **G** | **D** |
| S.null | `void f(void) { @ ; }` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.compound | `void f(void) { @ { } }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.expr | `void f(void) { int x; @ x = 1; }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.call | `void g(void) {} void f(void) { @ g(); }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.decl | `void f(void) { @ int x = 0; }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| S.decl-after-type | `void f(void) { int @ x = 0; }` | C | V | **D** | H | **D** | - | - | H | **D** | **G** | H |
| S.decl-after-type | `void f(void) { int @ x = 0; }` | C++ | V | **D** | H | **D** | **G** | **G** | H | **D** | **G** | H |
| S.decl-after-id | `void f(void) { int x @ = 0; }` | C | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.decl-after-id | `void f(void) { int x @ = 0; }` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| S.local-typedef | `void f(void) { @ typedef int T; }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.local-fn-decl | `void f(void) { @ void g(void); }` | C, C++ | X | H | H | H | h | h | H | H | h | - |
| S.local-struct | `void f(void) { @ struct S { int m; }; }` | C, C++ | X | d | d | d | d | d | d | d | d | d |
| S.local-struct-head | `void f(void) { struct @ S { int m; }; }` | C | X | H | H | H | h | h | H | H | h | - |
| S.local-struct-head | `void f(void) { struct @ S { int m; }; }` | C++ | X | H | H | H | h | h | H | H | h | H |
| S.local-using | `namespace N { int y; } void f() { @ using N::y; }` | C++ | V | **G** | **G** | **G** | **G** | **G** | **G** | **G** | **G** | - |
| S.local-using-dir | `namespace N { int y; } void f() { @ using namespace N; }` | C++ | V | **G** | **G** | **G** | **G** | **G** | **G** | **G** | **G** | - |
| S.local-alias | `void f() { using T @ = int; }` | C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.local-ns-alias | `namespace N {} void f() { @ namespace M = N; }` | C++ | V | - | - | - | - | - | - | - | - | - |
| S.if | `void f(int x) { @ if (x) {} }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.if-substatement | `void f(int x) { if (x) @ ; }` | C, C++ | X | H | H | H | h | h | H | H | h | - |
| S.if-substatement-block | `void f(int x) { if (x) @ { } }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.else | `void f(int x) { if (x) {} else @ ; }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.for | `void f(void) { @ for (;;) { break; } }` | C, C++ | X | H | H | H | h | h | H | H | h | - |
| S.for-substatement | `void f(void) { for (;0;) @ ; }` | C, C++ | X | H | H | H | h | h | H | H | h | - |
| S.while | `void f(void) { @ while (0) {} }` | C, C++ | X | H | H | H | h | h | H | H | h | - |
| S.while-substatement | `void f(void) { while (0) @ ; }` | C, C++ | X | H | H | H | h | h | H | H | h | - |
| S.do | `void f(void) { @ do {} while (0); }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.do-substatement | `void f(void) { do @ ; while (0); }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.switch | `void f(int x) { @ switch (x) { default: break; } }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.switch-body | `void f(int x) { switch (x) @ { default: break; } }` | C, C++ | V | h | h | h | h | h | h | h | h | - |
| S.return | `void f(void) { @ return; }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.break | `void f(void) { for (;;) { @ break; } }` | C, C++ | X | H | H | H | h | h | H | H | h | - |
| S.continue | `void f(void) { for (;0;) { @ continue; } }` | C, C++ | X | H | H | H | h | h | H | H | h | - |
| S.goto | `void f(void) { @ goto L; L: ; }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.label-before | `void f(void) { @ L: ; }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.label-after-colon | `void f(void) { int x; L: @ x = 1; }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.label-after-colon-null | `void f(void) { L: @ ; }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.label-before-colon | `void f(void) { L @ : ; }` | C, C++ | V | - | - | - | - | - | - | - | - | - |
| S.label-after-colon-decl | `void f(void) { L: @ int x = 0; }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | H |
| S.case-before | `void f(int x) { switch (x) { @ case 1: break; } }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.case-before-colon | `void f(int x) { switch (x) { case 1 @ : break; } }` | C, C++ | V | - | - | - | - | - | - | - | - | - |
| S.case-after | `void f(int x) { switch (x) { case 1: @ x = 1; } }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.default-before | `void f(int x) { switch (x) { @ default: break; } }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.default-after | `void f(int x) { switch (x) { default: @ break; } }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.end-of-block | `void f(void) { int x = 0; @ }` | C, C++ | V | - | - | - | - | - | - | - | - | - |
| S.lone-in-block | `void f(void) { @ }` | C, C++ | V | - | - | - | - | - | - | - | - | - |
| S.label-at-end | `void f(void) { L: @ }` | C, C++ | V | H | H | H | **G** | **G** | H | H | **G** | - |
| S.try-before | `void f() { @ try {} catch (...) {} }` | C++ | X | H | H | H | h | h | H | H | h | - |
| S.try-block | `void f() { try @ {} catch (...) {} }` | C++ | X | - | - | - | - | - | - | - | - | - |
| S.catch-before | `void f() { try {} @ catch (...) {} }` | C++ | X | - | - | - | - | - | - | - | - | - |
| S.catch-block | `void f() { try {} catch (...) @ {} }` | C++ | X | - | - | - | - | - | - | - | - | - |
| S.fnbody-try | `void f() try {} @ catch (...) {}` | C++ | X | - | - | - | - | - | - | - | - | - |
| S.stmt-expr | `void f(void) { int y = ({ @ ; 1; }); (void)y; }` | C | X | h | h | h | h | h | h | h | h | d |
| S.stmt-expr | `void f(void) { int y = ({ @ ; 1; }); (void)y; }` | C++ | X | h | h | h | h | h | h | h | h | - |
| I.for-init | `void f(void) { for (@ int i = 0; i < 1; ++i) {} }` | C, C++ | X | H | H | H | h | h | H | H | h | H |
| I.for-init-after-type | `void f(void) { for (int @ i = 0; i < 1; ++i) {} }` | C | X | d | H | d | - | - | H | d | h | H |
| I.for-init-after-type | `void f(void) { for (int @ i = 0; i < 1; ++i) {} }` | C++ | X | d | H | d | h | h | H | d | h | H |
| I.for-init-after-id | `void f(void) { for (int i @ = 0; i < 1; ++i) {} }` | C | X | H | H | H | h | h | H | H | h | - |
| I.for-init-after-id | `void f(void) { for (int i @ = 0; i < 1; ++i) {} }` | C++ | X | H | H | H | h | h | H | H | h | H |
| I.for-null-init | `void f(void) { for (@ ; 0;) {} }` | C | X | - | - | - | - | - | - | - | - | - |
| I.for-null-init | `void f(void) { for (@ ; 0;) {} }` | C++ | X | d | - | d | - | - | - | d | - | - |
| I.if-cond | `void f() { if (@ int x = 1) {} }` | C++ | X | h | h | h | h | h | h | h | h | h |
| I.if-cond-after | `void f() { if (int x @ = 1) {} }` | C++ | X | h | h | h | h | h | h | h | h | h |
| I.if-init | `void f() { if (@ int x = 1; x) {} }` | C++ | X | h | h | h | h | h | h | h | h | h |
| I.switch-cond | `void f() { switch (@ int x = 1) { default: break; } }` | C++ | X | h | h | h | h | h | h | h | h | h |
| I.switch-init | `void f() { switch (@ int x = 1; x) { default: break; } }` | C++ | X | h | h | h | h | h | h | h | h | h |
| I.while-cond | `void f() { while (@ int x = 0) {} }` | C++ | X | h | h | h | h | h | h | h | h | h |
| I.for-cond | `void f() { for (; @ bool b = false;) {} }` | C++ | X | h | h | h | h | h | h | h | h | h |
| I.range-for | `void f() { int a[2]{}; for (@ int x : a) {} }` | C++ | X | h | h | h | h | h | h | h | h | h |
| I.range-for-after | `void f() { int a[2]{}; for (int x @ : a) {} }` | C++ | X | h | h | h | h | h | h | h | h | h |
| I.range-init | `void f() { int a[2]{}; for (@ int i = 0; int x : a) {} }` | C++ | X | h | h | h | h | h | h | h | h | h |
| SB.before | `void f() { int a[2]{}; @ auto [x, y] = a; }` | C++ | X | H | H | H | h | h | H | H | h | H |
| SB.after-auto | `void f() { int a[2]{}; auto @ [x, y] = a; }` | C++ | X | d | H | d | h | h | H | H | h | H |
| SB.after-ref | `void f() { int a[2]{}; auto & @ [x, y] = a; }` | C++ | X | d | H | d | - | d | H | H | h | H |
| SB.after-list | `void f() { int a[2]{}; auto [x, y] @ = a; }` | C++ | X | - | - | - | - | - | - | - | - | - |
| SB.binding | `void f() { int a[2]{}; auto [x @, y] = a; }` | C++ | X | - | - | - | - | - | - | - | - | - |
| SB.file-scope | `int a[2]{}; @ auto [x, y] = a;` | C++ | X | H | H | H | h | h | H | H | h | H |

## Fixed-text rows (OpenMP forms with meaning; `[[using ...]]`)

| position | source | C | C++ | front-end diagnostics (C++) |
|---|---|---|---|---|
| OMP.file-threadprivate | `int g; [[omp::directive(threadprivate(g))]];` | D | D | 2803 |
| OMP.file-declare-target | `int g; [[omp::directive(declare target)]];` | D | D | 2803 |
| OMP.block-barrier | `void f(void) { [[omp::directive(barrier)]]; }` | H | H | 2803 |
| OMP.block-parallel-next | `int g; void f(void) { [[omp::directive(parallel)]] g++; }` | H | H | 2803 |
| OMP.for | `int g; void f(void) { [[omp::sequence(omp::directive(parallel), omp::directive(for))]] for (int i = 0; i < 2; ++i) g++; }` | H | H | 2803 |
| OMP.using-prefix | `int g; [[using omp: directive(threadprivate(g))]];` | - | D | 2803 |
| GNU.using-prefix-decl | `[[using gnu: constructor]] void f(void) {}` | - | H |  |

## Dropped positions: accepted, not in the IL, Viper written (the rows that matter)

Diagnostics are today's front-end numbers for the hostile forms (2803 unrecognized namespace, 1835/1866/2470 does not apply, 169 expected a declaration; all warnings; `none` = nothing but unrelated warnings). cerastes verify suppresses #2803, so no dropped attribute reaches the user.

| position | lang | dropped forms | diagnostics today, per form |
|---|---|---|---|
| AD.file | C | omp ctor unk gctor gunk al | omp: 169,2803; ctor: 169; unk: 169,2803; gctor: 169; gunk: 169; al: 169 |
| AD.file | C++ | omp unk gunk | omp: 2803; unk: 2803; gunk: none |
| AD.namespace | C++ | omp unk gunk | omp: 2803; unk: 2803; gunk: none |
| AD.unnamed-ns | C++ | omp unk gunk | omp: 2803; unk: 2803; gunk: none |
| AD.linkage-block | C++ | omp unk gunk | omp: 2803; unk: 2803; gunk: none |
| AD.linkage-nobrace | C++ | omp unk gunk | omp: 2803; unk: 2803; gunk: none |
| AD.class | C, C++ | omp ctor unk gctor gunk al | omp: 2274,2803; ctor: 2274; unk: 2274,2803; gctor: 2274; gunk: 2274; al: 2274 |
| AD.block | C | al | al: 169 |
| AD.block-end | C | al | al: 169 |
| AD.__extension__ | C | omp ctor unk gctor gunk al | omp: 169,2803; ctor: 169; unk: 169,2803; gctor: 169; gunk: 169; al: 169 |
| AD.__extension__ | C++ | omp unk gunk | omp: 2803; unk: 2803; gunk: none |
| D.static_assert-before | C, C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: none; unk: 2803; gctor: none; gunk: none; al: none |
| D.static_assert-block | C, C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: none; unk: 2803; gctor: none; gunk: none; al: none |
| T.alias-type-id-ptr | C++ | al | al: 1866 |
| U.using-enum | C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: none; unk: 2803; gctor: none; gunk: none; al: none |
| L.before | C++ | omp ctor unk gctor gunk al | omp: 1865,2803; ctor: 1865; unk: 1865,2803; gctor: 1865; gunk: 1865; al: 1865 |
| L.block-before | C++ | omp ctor unk gctor gunk al | omp: 1865,2803; ctor: 1865; unk: 1865,2803; gctor: 1865; gunk: 1865; al: 1865 |
| C.before | C, C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1866; unk: 2803; gctor: 1866; gunk: none; al: 1866 |
| C.after-close | C | omp ctor unk al | omp: 2803; ctor: 1866; unk: 2803; al: 1866 |
| C.after-close | C++ | omp ctor unk al | omp: 2803; ctor: 1866; unk: 2803; al: 2470 |
| C.forward-before | C, C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1866; unk: 2803; gctor: 1866; gunk: none; al: 1866 |
| C.forward-after | C | omp ctor unk gctor gunk al | omp: 2803; ctor: 1866; unk: 2803; gctor: 1866; gunk: none; al: 1866 |
| C.forward-after | C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1866; unk: 2803; gctor: 1866; gunk: none; al: 2470 |
| C.no-declarator-var | C, C++ | omp ctor unk gctor gunk al | omp: 2803,64; ctor: 1866,64; unk: 2803,64; gctor: 1866,64; gunk: 64; al: 1866,64 |
| E.before | C, C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1866; unk: 2803; gctor: 1866; gunk: none; al: 1866 |
| E.after-close | C | omp ctor unk gctor gunk al | omp: 2803; ctor: 1866; unk: 2803; gctor: 1866; gunk: none; al: 1866 |
| E.after-close | C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1866; unk: 2803; gctor: 1866; gunk: none; al: 2470 |
| E.base | C | al | al: 1866 |
| E.base | C++ | al | al: 2470 |
| F.trailing | C++ | al | al: 2470 |
| F.trailing-ptr | C++ | al | al: 1866 |
| F.trailing-def | C++ | al | al: 2470 |
| P.void | C, C++ | omp ctor unk gctor gunk | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none |
| P.void-after | C | omp ctor unk gctor gunk | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none |
| P.void-after | C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 2470 |
| X.sizeof | C | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 1866 |
| X.sizeof | C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 2470 |
| X.sizeof-before | C | gctor gunk al | gctor: 1835; gunk: none; al: 1866 |
| X.sizeof-before | C++ | gctor gunk | gctor: 1835; gunk: none |
| X.sizeof-ptr | C, C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 1866 |
| X.sizeof-array | C, C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 1866 |
| X.alignof | C | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 1866 |
| X.alignof | C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 2470 |
| X.cast | C | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 1866 |
| X.cast | C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 2470 |
| X.cast-ptr | C, C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 1866 |
| X.static_cast | C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 2470 |
| X.functional-cast-decltype | C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 2470 |
| X.compound-literal | C | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: none |
| X.compound-literal-before | C | gctor gunk al | gctor: 1835; gunk: none; al: none |
| S.null | C | al | al: 169 |
| S.decl-after-type | C, C++ | omp unk gunk | omp: 2803; unk: 2803; gunk: none |
| OMP.file-threadprivate | C | fixed | fixed: 169,2803 |
| OMP.file-threadprivate | C++ | fixed | fixed: 2803 |
| OMP.file-declare-target | C | fixed | fixed: 169,2803 |
| OMP.file-declare-target | C++ | fixed | fixed: 2803 |
| OMP.using-prefix | C++ | fixed | fixed: 2803 |

## Latent: dropped, but cerastes refuses the construct today (d)

- AD.union (C, C++): omp ctor unk gctor gunk al
- AD.switch-before-case (C): al
- AD.class-template (C++): omp ctor unk gctor gunk al
- M.conversion (C++): ctor gctor al
- M.friend-class (C++): omp ctor unk gctor gunk al
- TP.param-nontype-before (C++): omp ctor unk gctor gunk al
- TP.param-nontype-after (C++): omp unk gunk
- TP.inst-after (C++): omp ctor unk al
- TP.deduction-before (C++): omp ctor unk gctor gunk al
- TP.deduction-after (C++): al
- TP.template-arg (C++): al
- X.new (C++): omp ctor unk gctor gunk al
- X.new-paren (C++): omp ctor unk gctor gunk al
- X.new-array (C++): omp ctor unk gctor gunk al
- X.new-ptr (C++): omp ctor unk gctor gunk al
- X.generic (C): omp ctor unk gctor gunk al
- X.offsetof (C, C++): omp ctor unk gctor gunk al
- X.catch-type (C++): omp ctor unk gctor gunk al
- LM.after-trailing (C++): al
- S.local-struct (C, C++): omp ctor unk gctor gunk al
- S.stmt-expr (C): al
- I.for-init-after-type (C, C++): omp unk gunk
- I.for-null-init (C++): omp unk gunk
- SB.after-auto (C++): omp unk
- SB.after-ref (C++): omp unk

## Held in the IL, not checked by cerastes (G with omp/ctor/unk/gctor/gunk/al)

- U.using-decl-before (C++): omp ctor unk gctor gunk; entry `using-decl.attributes`
- U.using-decl-after (C++): omp ctor unk gctor gunk; entry `using-decl.attributes`
- U.using-directive (C++): omp ctor unk gctor gunk; entry `using-decl.attributes`
- N.after-keyword (C++): omp ctor unk gctor gunk; entry `namespace.source_corresp.attributes`
- N.after-name (C++): gctor gunk; entry `namespace.source_corresp.attributes`
- N.anonymous (C++): omp ctor unk gctor gunk; entry `namespace.source_corresp.attributes`
- S.local-using (C++): omp ctor unk gctor gunk; entry `using-decl.attributes`
- S.local-using-dir (C++): omp ctor unk gctor gunk; entry `using-decl.attributes`

## Native compilers on the dropped (D) rows (clang-21 / g++-16, gcc-16)

- `[[gnu::constructor]]` / `__attribute__((constructor))`: acts on no D row (no global_ctors / .init_array entry; it warns or rejects). The ctor forms act natively only on rows that are H.
- omp acts on: OMP.file-threadprivate (both compilers make `g` thread_local; my automatic gcc check missed `.tbss`, checked by hand, `nat/d.c`, `nat/c.cpp`), OMP.using-prefix (same directive, C++), D.static_assert-block C++ (clang++ outlines a parallel region around the `static_assert` only: no change in behaviour). OMP.file-declare-target: warns/rejects, no host effect. A sequential host program behaves the same in all of these.
- **alignas / aligned in type-ids** (D for al, and for gnu spellings in X.*): g++-16 applies what EDG drops. `using T = int * alignas(16);` gives `alignof(T)` 16 in g++ (warning only; clang rejects), EDG 8, and `cerastes verify` writes `assert 8 == 8` for `CERASTES_CHECK(alignof(T) == alignof(int *))` (`al/b.cpp`, `al/b.vpr`, `al/nb.cpp`). `alignof(int alignas(16))` in C++: g++ 16, EDG 4 (`al/a.vpr` holds `assert 4 == 4`; clang rejects). `alignof(int * __attribute__((aligned(16))))` in C: gcc 16, clang 8, EDG 8.

## Beside the question: attributes EDG applies to a type with no attribute entry (not dropped, but cerastes never sees them)

`sizeof(int __attribute__((mode(__QI__))))`: EDG 1, gcc 1, **clang-21 4**. `alignof(int __attribute__((aligned(16))))`: EDG 16, gcc 16, **clang-21 4** (C and C++). Viper is written with EDG's value (`al/k*.vpr`). The same `mode` / `vector_size` / `aligned` on a block-scope declarator: `cleanup`, `aligned` are held and refused; `mode` changes the type with no entry (compilers agree there); `vector_size` is refused as `unsupported_type`.
