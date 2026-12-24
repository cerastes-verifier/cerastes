typedef void cb_fn(void);
void run(cb_fn *f) { f(); }
