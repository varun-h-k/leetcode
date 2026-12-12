#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *BELOW_TWENTY[] = {
    "", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
    "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen", "Fourteen",
    "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"
};

static const char *TENS[] = {
    "", "", "Twenty", "Thirty", "Forty", "Fifty",
    "Sixty", "Seventy", "Eighty", "Ninety"
};

static const char *THOUSANDS[] = {
    "", "Thousand", "Million", "Billion"
};

static void append_word(char *buf, int *pos, const char *word) {
    if (*pos > 0) {
        buf[(*pos)++] = ' ';
    }
    int len = (int)strlen(word);
    memcpy(buf + *pos, word, len);
    *pos += len;
    buf[*pos] = '\0';
}

static void chunk_to_words(int n, char *buf, int *pos) {
    if (n == 0) {
        return;
    }
    if (n >= 100) {
        append_word(buf, pos, BELOW_TWENTY[n / 100]);
        append_word(buf, pos, "Hundred");
        n %= 100;
    }
    if (n >= 20) {
        append_word(buf, pos, TENS[n / 10]);
        n %= 10;
    }
    if (n > 0) {
        append_word(buf, pos, BELOW_TWENTY[n]);
    }
}

char *numberToWords(int num) {
    char *result = (char *)malloc(256);
    if (!result) {
        return NULL;
    }
    result[0] = '\0';

    if (num == 0) {
        strcpy(result, "Zero");
        return result;
    }

    int pos = 0;
    int group_idx = 0;
    int scales[4] = {1, 1000, 1000000, 1000000000};

    // Find highest scale <= num
    while (group_idx < 3 && num / scales[group_idx + 1] > 0) {
        group_idx++;
    }

    for (int i = group_idx; i >= 0; i--) {
        int chunk = (num / scales[i]) % 1000;
        if (chunk > 0) {
            chunk_to_words(chunk, result, &pos);
            if (THOUSANDS[i][0] != '\0') {
                append_word(result, &pos, THOUSANDS[i]);
            }
        }
    }

    return result;
}
