extern int helper_add1(int x);
volatile int abi_out;
int main(void) {
    abi_out = helper_add1(41);
    return 0;
}
