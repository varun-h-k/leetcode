#include <stdlib.h>

typedef struct {
    int** rects;
    int rectsSize;
    long long* prefix;
    long long totalPoints;
} Solution;

static long long rand_ll(long long bound) {
    // Combine two rand() calls to cover larger ranges than 15-bit/31-bit RAND_MAX.
    unsigned long long hi = (unsigned long long)rand();
    unsigned long long lo = (unsigned long long)rand();
    unsigned long long combined = (hi << 31) ^ lo;
    return (long long)(combined % (unsigned long long)bound);
}

Solution* solutionCreate(int** rects, int rectsSize, int* rectsColSize) {
    (void)rectsColSize;
    Solution* obj = (Solution*)malloc(sizeof(Solution));
    obj->rects = rects;
    obj->rectsSize = rectsSize;
    obj->prefix = (long long*)malloc((size_t)rectsSize * sizeof(long long));

    long long sum = 0;
    for (int i = 0; i < rectsSize; i++) {
        long long width = (long long)rects[i][2] - (long long)rects[i][0] + 1;
        long long height = (long long)rects[i][3] - (long long)rects[i][1] + 1;
        sum += width * height;
        obj->prefix[i] = sum;
    }
    obj->totalPoints = sum;
    return obj;
}

int* solutionPick(Solution* obj, int* retSize) {
    *retSize = 2;
    long long target = rand_ll(obj->totalPoints); // [0, totalPoints - 1]

    int lo = 0, hi = obj->rectsSize - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (obj->prefix[mid] <= target) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }

    int* r = obj->rects[lo];
    long long width = (long long)r[2] - (long long)r[0] + 1;
    long long height = (long long)r[3] - (long long)r[1] + 1;

    int dx = (int)rand_ll(width);
    int dy = (int)rand_ll(height);

    int* ans = (int*)malloc(2 * sizeof(int));
    ans[0] = r[0] + dx;
    ans[1] = r[1] + dy;
    return ans;
}

void solutionFree(Solution* obj) {
    if (!obj) return;
    free(obj->prefix);
    free(obj);
}
