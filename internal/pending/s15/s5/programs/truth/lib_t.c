struct account { const int number; int balance; };
void touch(struct account *a) { *(int *)&a->number = 5; a->balance = 1; }
