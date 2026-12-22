int nthSuperUglyNumber(int n, int* primes, int primesSize) {
        long* ugly = (long*)malloc(n * sizeof(long));
    ugly[0] = 1;

    // Pointers tracking the index in 'ugly' for each prime
    int* idx = (int*)calloc(primesSize, sizeof(int));
    
    // Precalculate the next candidate values for each prime
    long* next_val = (long*)malloc(primesSize * sizeof(long));
    for (int j = 0; j < primesSize; j++) {
        next_val[j] = primes[j];
    }

    for (int i = 1; i < n; i++) {
        // Find the smallest candidate among all primes
        long min_val = LONG_MAX;
        for (int j = 0; j < primesSize; j++) {
            if (next_val[j] < min_val) {
                min_val = next_val[j];
            }
        }
        ugly[i] = min_val;

        // Advance pointers for ALL primes that produced min_val to avoid duplicates
        for (int j = 0; j < primesSize; j++) {
            if (next_val[j] == min_val) {
                idx[j]++;
                next_val[j] = ugly[idx[j]] * (long)primes[j];
            }
        }
    }

    int ans = (int)ugly[n - 1];

    free(ugly);
    free(idx);
    free(next_val);

    return ans;

    
}