// expect: error function-type:postcondition @ L41
// mode: c23, c++20
// twin: tests/memory/fnptr_prog_command_table.c
// Pins: R3: a command that can pass the accumulator's bound
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef void cmd_fn(int *acc)
    CERASTES_REQUIRES(cerastes_owns(*acc) && 0 <= *acc && *acc <= 1000)
    CERASTES_ENSURES(cerastes_owns(*acc) && 0 <= *acc && *acc <= 1000);

static void cmd_inc(int *acc)
    CERASTES_REQUIRES(cerastes_owns(*acc) && 0 <= *acc && *acc <= 1000)
    CERASTES_ENSURES(cerastes_owns(*acc) && 0 <= *acc && *acc <= 1001)
{
  *acc += 1;
}

static void cmd_halve(int *acc)
    CERASTES_REQUIRES(cerastes_owns(*acc) && 0 <= *acc && *acc <= 1000)
    CERASTES_ENSURES(cerastes_owns(*acc) && 0 <= *acc && *acc <= 1000)
{
  *acc /= 2;
}

static void cmd_reset(int *acc)
    CERASTES_REQUIRES(cerastes_owns(*acc))
    CERASTES_ENSURES(cerastes_owns(*acc) && *acc == 0)
{
  *acc = 0;
}

struct command
{
  char name;
  cmd_fn *run;
};

static struct command commands[3] = {{'+', cmd_inc},  // <- here
    {'/', cmd_halve}, {'0', cmd_reset}};

static void execute(char name, int *acc)
    CERASTES_REQUIRES(cerastes_reads(commands))
    CERASTES_REQUIRES(cerastes_owns(*acc) && 0 <= *acc && *acc <= 1000)
    CERASTES_ENSURES(cerastes_reads(commands))
    CERASTES_ENSURES(cerastes_owns(*acc) && 0 <= *acc && *acc <= 1000)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_owns(*acc) && 0 <= *acc && *acc <= 1000)
  CERASTES_DECREASES(3 - i)
  while (i < 3)
  {
    if (commands[i].name == name && commands[i].run != NULL)
    {
      commands[i].run(acc);
      return;
    }
    i++;
  }
}

int main(void)
{
  int acc = 4;
  execute('+', &acc);
  execute('/', &acc);
  CERASTES_CHECK(0 <= acc && acc <= 1000);
  return acc <= 1000 ? 0 : 1;
}
