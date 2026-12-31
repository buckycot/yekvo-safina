#define N 5
static volatile unsigned calls; static unsigned ready_at;
volatile unsigned r_ok[4], r_calls[4];
static int mock_ready(void) { calls++; return ready_at && calls >= ready_at; }
static int wait_ready(int (*ready)(void), unsigned max) {
#ifdef OFF_BY_ONE
    for (unsigned i = 1; i < max; i++)
#else
    for (unsigned i = 1; i <= max; i++)
#endif
        if (ready()) return 1;
    return 0;
}
__attribute__((noinline)) void done(void) { for (;;) { __asm__ volatile(""); } }
int main(void) {
    const unsigned at[4] = {1, 3, 5, 0};
    for (int s = 0; s < 4; s++) {
        calls = 0; ready_at = *(const volatile unsigned *)&at[s];
        r_ok[s] = wait_ready(mock_ready, N);
        r_calls[s] = calls;
    }
    done();
}
