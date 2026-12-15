
static int g = 3;
__attribute__((constructor)) static_assert(1, "cerastes lemma"); 
void init(void)
    
    
{
  g = 5;
}
int main(void)
    
{
  ;
  ;
  return g - 3;
}
