/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
 #include <stdlib.h>
 #include <string.h>

 #define HASH_SIZE 262144
 #define MAXV 200005

 typedef struct Edge {
    int to;
    struct Edge *next;
 } Edge;

 typedef struct {
    int value;
    int indeg;
    int outdeg;
 } NodeInfo;

static NodeInfo nodes[MAXV];
static int nodeCnt;

typedef struct {
    int key;
    int idx;
    char used;
} HashEntry;

static HashEntry table[HASH_SIZE];
static unsigned hashInt(int x) {
    return ((unsigned)x * 2654435761u) & (HASH_SIZE - 1);
}

static void initHash() {
    memset(table, 0, sizeof(table));
    nodeCnt = 0;
}

static int getIndex(int value) {
    unsigned h = hashInt(value);
    while(table[h].used) {
        if(table[h].key == value)
            return table[h].idx;
        h = (h + 1) & (HASH_SIZE - 1);
    }
    int idx = nodeCnt++;
    
    table[h].used = 1;
    table[h].key = value;
    table[h].idx = idx;
    
    nodes[idx].value = value;
    nodes[idx].indeg = 0;
    nodes[idx].outdeg = 0;

    return idx;
}


int** validArrangement(int** pairs, int pairsSize, int* pairsColSize, int* returnSize, int** returnColumnSizes) {
    initHash();
    Edge **graph = calloc(MAXV, sizeof(Edge*));
    for(int i = 0; i < pairsSize; i++) {
        int u = getIndex(pairs[i][0]);
        int v = getIndex(pairs[i][1]);

        Edge *e = malloc(sizeof(Edge));
        e->to = v;
        e->next = graph[u];
        graph[u] = e;

        nodes[u].outdeg++;
        nodes[v].indeg++;
    }

    int start = getIndex(pairs[0][0]);

    for(int i = 0; i < nodeCnt; i++) {
        if(nodes[i].outdeg - nodes[i].indeg == 1) {
            start = i;
            break;
        }
    }

    int *stack = malloc(sizeof(int) * (pairsSize + 1));
    int top = 0;

    int *path = malloc(sizeof(int) * (pairsSize + 1));
    int pathLen = 0;

    stack[top++] = start;
    while(top) {
        int u = stack[top - 1];
        if(graph[u]) {
            Edge *e = graph[u];
            graph[u] = e->next;
            stack[top++] = e->to;
            free(e);
        } else {
            path[pathLen++] = u;
            top--;
        }
    }

    for(int l = 0, r = pathLen - 1; l < r; l++, r--) {
        int t = path[l];
        path[l] = path[r];
        path[r] = t;
    }

    int **ans = malloc(sizeof(int*) * pairsSize);
    *returnColumnSizes = malloc(sizeof(int) * pairsSize);

    for(int i = 0; i < pairsSize; i++) {
        ans[i] = malloc(sizeof(int) * 2);
        ans[i][0] = nodes[path[i]].value;
        ans[i][1] = nodes[path[i + 1]].value;
        (*returnColumnSizes)[i] = 2;
    }

    *returnSize = pairsSize;

    free(stack);
    free(path);
    free(graph);

    return ans;
}
    
