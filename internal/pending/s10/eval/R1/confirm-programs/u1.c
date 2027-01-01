typedef void fn(void);
fn die;
fn tick;
__attribute__((noreturn)) void die(void);
int k(void) { tick(); }
