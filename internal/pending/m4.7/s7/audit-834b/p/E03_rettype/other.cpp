
int *(*const *peek())();
extern "C" int *get() { return (*peek())(); }
