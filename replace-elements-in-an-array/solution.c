/*
 * AnyPush — AI explanation
 * (AnyPush: AI explanation unavailable — Gemini error 503: {
 *   "error": {
 *     "code": 503,
 *     "message": "This model is currently experiencing high demand. Spikes in demand are usually temporary. Please try again later.",
 *     "status": "UNAVAILABLE"
 *   }
 * }
 * )
 */

int* arrayChange(int* nums, int numsSize, int** operations, int operationsSize, int* operationsColSize, int* returnSize) {
    int* ans = (int*)malloc(numsSize * sizeof(int));
    int* pos = (int*)malloc(1000001 * sizeof(int));
    memcpy(ans, nums, numsSize * sizeof(int));

    for (int i = 0; i < numsSize; pos[ans[i]] = i,i++);

    for (int i = 0,idx = pos[operations[i][0]]; i < operationsSize; idx = pos[operations[i][0]],ans[idx] = operations[i][1],pos[operations[i][1]] = idx,i++);

    free(pos);
    *returnSize = numsSize;
    return ans;
}
