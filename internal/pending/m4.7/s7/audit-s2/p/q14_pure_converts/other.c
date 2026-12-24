int *(*peek(void))(void);
int *get(void) { return peek()(); }
