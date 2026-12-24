
const int *peek();
extern "C" int *get() { return (int *)peek(); }
