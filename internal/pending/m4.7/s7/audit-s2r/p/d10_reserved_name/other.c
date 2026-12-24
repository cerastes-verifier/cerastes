
_Bool cerastes_peek(int **);
int *get(void) { int *o; cerastes_peek(&o); return o; }
