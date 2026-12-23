extern int (**where(void))(void);
int (**get(void))(int)
{
  return where();
}
