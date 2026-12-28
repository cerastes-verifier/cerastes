void g(void){
  int a = (int){5};
  int b = __builtin_choose_expr(1, 7, 8);
  int c = _Generic(1, int: 9, long: 10);
  int d = ({ 11; });
  int i = __extension__ 13;
  int k = __builtin_expect(14, 0);
  int l = (int){(15)};
  int m = 1 ? 16 : 2;
  int n = +17;
  int o = (1, 18);
  int p = __real__ 19;
  static int q = (int){20};
  static int r = __builtin_choose_expr(1, 21, 8);
}
