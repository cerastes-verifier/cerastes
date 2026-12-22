extern int (**where(void))(int);
int (**get(void))(char)
{
  void *v = where();
  return v;
}
