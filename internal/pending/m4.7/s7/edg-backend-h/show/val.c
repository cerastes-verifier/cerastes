typedef __SIZE_TYPE__ size_t;
static int g = 0;
static int buf[4];
int *NAME(size_t n) { g = 1; return buf; }
int main(void) { (void)NAME(16); return g == 1 ? 0 : 1; }
