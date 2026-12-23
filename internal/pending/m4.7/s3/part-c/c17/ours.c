static int (*s)(int);
int (**where(void))(int)
{
  return &s;
}
int (**get(void))(int);
int main(void)
{
  return get() != where();
}
