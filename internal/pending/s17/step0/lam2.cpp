#include "proto.h"
#if K == 1
int f(const int n) post(r : (([](int k) { return k > 0; }(r))));
#elif K == 2
int f(const int n) post(r : CLAUSE_([](int k) { return k > 0; }(r)));
#elif K == 3
int f(const int n) post([](int k) { return k > 0; }(n));
#elif K == 4
int f(const int n) REQUIRES([](int k) { return k > 0; }(n));
#elif K == 5
int f(const int n) REQUIRES([](auto e) { return e(); }([&] { return n > 0; }));
#endif
