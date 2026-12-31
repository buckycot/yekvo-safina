int f(int a, int b) {
    int acc = 0;
    for (int i = 0; i < 4; i++) acc += (a + i) ^ b;
    return acc;
}
