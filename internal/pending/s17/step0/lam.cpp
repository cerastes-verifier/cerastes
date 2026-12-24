bool g(bool);
#if K == 1
int f(const int n) pre([](int k) { return k > 0; }(n));
#elif K == 2
int f(const int n) pre(g([](int k) { return k > 0; }(n)));
#elif K == 3
int f(const int n) post(r : [](int k) { return k > 0; }(r));
#elif K == 4
int f(const int n) pre(([](int k) { return k > 0; }(n)));
#elif K == 5
int f(const int n) { contract_assert([](int k) { return k > 0; }(n)); return n; }
#elif K == 6
int f(const int n) pre([&] { return n > 0; }());
#endif
