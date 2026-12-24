int main(void);
static int depth;
void tick(void) { if (depth++ == 0) main(); }
