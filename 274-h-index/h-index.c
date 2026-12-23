int hIndex(int* citations, int citationsSize) {
    
      int n = citationsSize;
    int* count = (int*)calloc((size_t)n + 1, sizeof(int));
    if (!count) {
        return 0;
    }

    for (int i = 0; i < n; i++) {
        int c = citations[i];
        if (c >= n) {
            count[n]++;
        } else {
            count[c]++;
        }
    }

    int papers = 0;
    for (int h = n; h >= 0; h--) {
        papers += count[h];
        if (papers >= h) {
            free(count);
            return h;
        }
    }

    free(count);
    return 0;
    
}