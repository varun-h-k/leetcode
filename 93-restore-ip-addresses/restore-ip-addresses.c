#include <stdlib.h>
#include <string.h>

static int is_valid_segment(char *s, int start, int len) {
    if (len <= 0 || len > 3) {
        return 0;
    }
    if (len > 1 && s[start] == '0') {
        return 0;
    }
    int val = 0;
    for (int i = 0; i < len; i++) {
        val = val * 10 + (s[start + i] - '0');
    }
    return val <= 255;
}

static void backtrack(
    char *s,
    int n,
    int idx,
    int seg,
    char *buf,
    int buf_pos,
    char ***result,
    int *count,
    int *capacity
) {
    if (seg == 4) {
        if (idx == n) {
            buf[buf_pos - 1] = '\0';
            if (*count == *capacity) {
                *capacity = (*capacity == 0) ? 8 : (*capacity * 2);
                char **temp = realloc(*result, sizeof(char *) * (*capacity));
                if (!temp) {
                    return;
                }
                *result = temp;
            }
            (*result)[*count] = malloc((size_t)buf_pos);
            if ((*result)[*count]) {
                strcpy((*result)[*count], buf);
                (*count)++;
            }
        }
        return;
    }

    int remaining_digits = n - idx;
    int remaining_segs = 4 - seg;
    if (remaining_digits < remaining_segs || remaining_digits > remaining_segs * 3) {
        return;
    }

    for (int len = 1; len <= 3 && idx + len <= n; len++) {
        if (is_valid_segment(s, idx, len)) {
            memcpy(buf + buf_pos, s + idx, (size_t)len);
            buf[buf_pos + len] = '.';
            backtrack(
                s,
                n,
                idx + len,
                seg + 1,
                buf,
                buf_pos + len + 1,
                result,
                count,
                capacity
            );
        }
    }
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
char** restoreIpAddresses(char* s, int* returnSize) {
    *returnSize = 0;
    if (!s) {
        return NULL;
    }

    int n = (int)strlen(s);
    if (n < 4 || n > 12) {
        return NULL;
    }

    char **result = NULL;
    int count = 0;
    int capacity = 0;
    char buf[17];

    backtrack(s, n, 0, 0, buf, 0, &result, &count, &capacity);
    *returnSize = count;
    return result;
}
