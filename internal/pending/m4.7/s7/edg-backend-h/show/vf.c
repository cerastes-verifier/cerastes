static int g = 0;
static int buf[4];
void vec_free(int *p) { g = 1; }
int main(void) { vec_free(buf); return g == 1 ? 0 : 1; }
