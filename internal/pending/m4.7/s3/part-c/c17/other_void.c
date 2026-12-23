extern int (**where(void))();
int (**get(void))(void)
{
  return where();
}
