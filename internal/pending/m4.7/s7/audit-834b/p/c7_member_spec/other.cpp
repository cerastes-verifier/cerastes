
struct M { static int *peek(); };
extern "C" int *get() { return M::peek(); }
