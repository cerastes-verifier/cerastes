/* P86 (b): conversions on the integer operand */
enum E { E0, E1, E2 };
enum class_unused_dummy { X0 };
int *f(int *p, unsigned u, long l, char c, signed char sc, unsigned char uc, short s, unsigned long ul, bool b, enum E e, long long ll)
{
  int *r;
  r = p + u;      /* b1 */
  r = p + l;      /* b2 */
  r = p + c;      /* b3 */
  r = p + sc;     /* b4 */
  r = p + uc;     /* b5 */
  r = p + s;      /* b6 */
  r = p + ul;     /* b7 */
  r = p + b;      /* b8 */
  r = p + e;      /* b9 */
  r = p + ll;     /* b10 */
  r = u + p;      /* b11 */
  r = l + p;      /* b12 */
  r = e + p;      /* b13 */
  r = p - u;      /* b14 */
  r = p - l;      /* b15 */
  r = p - c;      /* b16 */
  r = p - e;      /* b17 */
  r = p - ul;     /* b18 */
  r = p + 1;      /* b19 */
  r = p + 1U;     /* b20 */
  r = p - 1;      /* b21 */
  r = 2 + p;      /* b22 */
  r = p + (-1);   /* b23 */
  r = p + 0;      /* b24 */
  return r;
}
int main(void) { return 0; }
