_Bool owns(...);
struct w;
typedef void cb([[maybe_unused]] struct w *self) [[edg::r_tplace(owns(*self))]];
typedef cb *P;
typedef cb *P;
struct w { P p; int n; };
typedef void cb2(struct w *self) [[edg::r_tplace(owns(*self))]];
typedef cb2 *P;
