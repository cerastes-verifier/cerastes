extern int * (**where(void))();
int (**get(void))(int) { return where(); }
