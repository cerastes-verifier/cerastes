static int *kept;
void keep(int *p) { kept = p; }
int *get(void) { return kept; }
