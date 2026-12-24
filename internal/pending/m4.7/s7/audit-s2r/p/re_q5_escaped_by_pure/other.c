int peek(void);
static int depth;
void tick(void) { if (depth++ == 0) peek(); }
