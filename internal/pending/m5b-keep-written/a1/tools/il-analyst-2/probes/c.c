const int N = 3;
struct S{int m;};
void g(void){
  int a = (int){5};
  int b = __builtin_choose_expr(1, 7, 8);
  static int b2 = __builtin_choose_expr(1, 7, 8);
  int c = _Generic(1, int: 9, long: 10);
  static int c2 = _Generic(1, int: 9, long: 10);
  int d = ({ 11; });
  int e = N;
  int f = (struct S){6}.m;
  int h = "ab"[1];
  int i = __extension__ 13;
  int j = (char)14;
  int k = 0 ?: 15;
  static int o = (17);
}
enum E{Q=12, R};
int p = Q;
int q = R;
enum E r = Q;
