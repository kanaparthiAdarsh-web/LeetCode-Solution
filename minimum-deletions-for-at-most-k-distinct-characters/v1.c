/*
 * AnyPush — AI explanation
 * This solution finds
 */

int minDeletion(char* s, int k) {
    int freq[26] = {0};
    for (int i = 0; s[i] ; freq[s[i] - 'a']++,i++);

    int distinct = 0;
    for (int i = 0; i < 26; i++)
        if (freq[i] > 0)
            freq[distinct++] = freq[i];

    if (distinct <= k) 
        return 0;

    for (int i = 1; i < distinct; i++) {
        int key = freq[i];
        int j = i - 1;
        while (j >= 0 && freq[j] > key) {
            freq[j + 1] = freq[j];
            j--;
        }
        freq[j + 1] = key;
    }

    int deletions = 0;
    for (int i = 0; i < distinct - k; deletions += freq[i],i++);

    return deletions;
}
