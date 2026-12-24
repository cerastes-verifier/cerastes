
bool peek(int **);
int *get(void) { return ({ int *z; peek(&z); z; }); }
