int f(int n) { (void)sizeof(((int (*)[({ int q = 3; q; })])0)[0][0]); return n; }
int main(){return f(0);}
