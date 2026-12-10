/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* arrayChange(int* nums, int numsSize, int** operations, int operationsSize, int* operationsColSize, int* returnSize) {
    const int MAXV = 1000000;
    int *pos = malloc((MAXV + 1) * sizeof(int));
    for(int i = 0; i <= MAXV; i++) {
        pos[i] = -1;
    }
    for(int i = 0; i < numsSize; i++) {
        pos[nums[i]] = i;
    }

    for(int i = 0; i < operationsSize; i++) {
        int oldVal = operations[i][0];
        int newVal = operations[i][1];
        int idx = pos[oldVal];
        nums[idx] = newVal;
        pos[oldVal] = -1;
        pos[newVal] = idx;
    }

    free(pos);

    *returnSize = numsSize;
    return nums;
}
