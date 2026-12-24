
struct M { int k; }; int *operator+(M, int);
extern "C" int *get() { return M{1} + 1; }
