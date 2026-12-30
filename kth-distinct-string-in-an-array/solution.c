/*
 * AnyPush — AI explanation
 * Problem: Kth Distinct String in an Array (LeetCode Easy)
 *
 * Approach:
 * This solution uses a custom open-addressing hash table with linear probing, mapped to a fixed
 * size of 2048 slots to avoid dynamic memory allocation overhead. Strings are packed into integer
 * hash codes via bitwise shifting. A first pass populates frequency counts and records each string's
 * hash slot
 */

char* kthDistinct(char** arr, int arrSize, int k) {
    unsigned int keys[2048] = {0};
    unsigned char count[2048] = {0};
    unsigned short slot[1000];

    for (int i = 0; i < arrSize; i++) {
        unsigned int code = 0;
        for (char* p = arr[i]; *p ; code = (code << 5) | (unsigned int)(*p - 'a' + 1),p++);

        unsigned int idx = (code * 2654435761u) & 2047u;
        while (keys[idx] != 0 && keys[idx] != code)
            idx = (idx + 1u) & 2047u;
        keys[idx] = code;
        if (count[idx] < 2)
            count[idx]++;
        slot[i] = (unsigned short)idx;
    }

    for (int i = 0; i < arrSize; i++)
        if (count[slot[i]] == 1)
            if (--k == 0)
                return arr[i];

    return "";
}
