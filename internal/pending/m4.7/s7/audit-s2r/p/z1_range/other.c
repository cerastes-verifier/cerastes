
int run(void);
static char *kept;
void keep(char *p) { kept = p; }
char *get(void) { return kept; }
int main(void) { return run(); }
