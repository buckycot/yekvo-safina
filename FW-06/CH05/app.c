#ifndef NSAMPLES
#define NSAMPLES 16
#endif
const unsigned gain_table[4] = {1, 2, 4, 8};   /* read-only        */
volatile unsigned gain = 3;                    /* initialised      */
volatile unsigned samples[NSAMPLES];           /* zero-initialised */
volatile unsigned helper_seen, result;
volatile unsigned tail __attribute__((section(".sbss.tail")));  /* last word of .bss */

unsigned read_gain(void) { return gain; }

unsigned weighted(unsigned x) {                /* code + automatic local */
    unsigned local = 0;
    for (unsigned i = 0; i < gain; i++) local += x;
    return local + gain_table[2];
}

int main(void) {
    samples[0] = 7;
    result = weighted(samples[0]);             /* 3*7 + 4 = 25 */
    return 0;
}
