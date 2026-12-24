bool peek(int **out);
int *get(void) { int *p; peek(&p); return p; }
