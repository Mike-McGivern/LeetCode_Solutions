#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#define OFFSET 1000
#define RANGE 2001

static signed char memo[41][41][RANGE];
static char *a, *b;
static int n, m;

static bool dfs(int i, int j, int diff) {
    if(diff < -OFFSET || diff > OFFSET) return false;
    else if (i == n && j == m) return diff == 0;

    signed char *cached = &memo[i][j][diff + OFFSET];
    if(*cached != -1) return *cached == 1;

    //parse a number from s1
    if(i < n && isdigit((unsigned char)a[i])) {
        int value = 0;
        for(int k = i; k < n && k < i + 3; k++) {
            if(!isdigit((unsigned char)a[k])) break;
            value = value * 10 + (a[k] - '0');
            if(dfs(k + 1, j, diff + value)) return *cached = 1;
        }
    }
    //parse a number from s2
    if(j < m && isdigit((unsigned char)b[j])) {
        int value = 0;
        for(int k = j; k < m && k < j + 3; k++) {
            if(!isdigit((unsigned char)b[k])) break;
            value = value * 10 + (b[k] - '0');
            if(dfs(i, k + 1, diff - value)) return *cached = 1;
        }
    }

    //s1 has unmatched wildcard
    if(diff > 0 && j < m && isalpha((unsigned char)b[j])) {
        if(dfs(i, j + 1, diff - 1)) return *cached = 1;
    }

    //s2 has unmatched wildcard
    if(diff < 0 && i < n && isalpha((unsigned char)a[i])) {
        if(dfs(i + 1, j, diff + 1)) return *cached = 1;
    }

    //match literal chars
    if(diff == 0 && i < n && j < m && 
    isalpha((unsigned char)a[i]) && 
    isalpha((unsigned char)b[j]) && a[i] == b[j]) {
        if(dfs(i + 1, j + 1, 0)) return *cached = 1;
    }

    return *cached = 0;
}

bool possiblyEquals(char* s1, char* s2) {
    a = s1;
    b = s2;
    n = strlen(a);
    m = strlen(b);
    memset(memo, -1, sizeof(memo));
    return dfs(0, 0, 0);
}
