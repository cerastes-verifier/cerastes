_Bool owns(...);
struct w;
typedef void cb(struct w *self) [[edg::r_tplace(owns(*self))]];
typedef cb *P;
typedef cb *P;
