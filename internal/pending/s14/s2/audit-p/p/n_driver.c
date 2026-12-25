#define main port_main
#include "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/tests/memory/verifast/push_all.c"
#undef main
#include <stdio.h>
int main(void)
{
  for (int a = 0; a < 4; a++) for (int b = 0; b < 4; b++) {
    struct stack *s = create_stack(); struct stack *o = create_stack();
    for (int i = 0; i < a; i++) stack_push(s, i);
    for (int i = 0; i < b; i++) stack_push(o, 100 + i);
    stack_push_all(s, o);
    if (stack_get_count(s) != a + b) { puts("WRONG"); return 1; }
    for (int i = b - 1; i >= 0; i--) if (stack_pop(s) != 100 + i) { puts("WRONG"); return 1; }
    for (int i = a - 1; i >= 0; i--) if (stack_pop(s) != i) { puts("WRONG"); return 1; }
    stack_dispose(s);
  }
  puts("native ok"); return port_main();
}
