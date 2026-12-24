typedef void on_fn(int *p);
static int *kept;
void keep(int *p) { kept = p; }
void each(on_fn *cb) { cb(kept); }
