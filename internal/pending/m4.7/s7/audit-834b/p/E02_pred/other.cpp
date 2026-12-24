
bool peek(int **);
extern "C" int *get() { return ({ int *z; peek(&z); z; }); }
