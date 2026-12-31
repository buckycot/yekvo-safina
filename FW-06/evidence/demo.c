volatile int result;
int triple(int x) { return x + x + x; }
int main(void) { result = triple(14); return 0; }
