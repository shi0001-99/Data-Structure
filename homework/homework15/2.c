#include <stdio.h>
#include <stdlib.h>

// 求最大值辅助函数（仿照 max）
int min_val(int a, int b) {
    return a < b ? a : b;
}

int main() {
    int n, k, dest, src; // n代表总校区数, k代表最多中转数, dest目标校区, src起始校区
    scanf("%d %d %d %d", &n, &k, &dest, &src);

    int m; // 校车路线数量
    scanf("%d", &m);

    // 用一维数组存储每条路线的起点、终点、费用
    int *from = (int *)malloc(m * sizeof(int));
    int *to   = (int *)malloc(m * sizeof(int));
    int *cost = (int *)malloc(m * sizeof(int));

    for (int i = 0; i < m; ++i) {
        scanf("%d %d %d", &from[i], &to[i], &cost[i]);
    }

    int maxSteps = k + 1; // 最多中转k次，最多乘坐k+1趟车
    int INF = 1000000000; // 代表无穷大（不可达）

    // dp数组：dp[i][j]代表最多乘坐i趟车的情况下，到达校区j的最小花费
    int **dp = (int **)malloc((maxSteps + 1) * sizeof(int *));
    for (int i = 0; i <= maxSteps; i++) {
        dp[i] = (int *)malloc(n * sizeof(int));
        for (int j = 0; j < n; j++) {
            dp[i][j] = INF; // 全部初始化为无穷大
        }
    }

    // 初始化：0趟车时，只能待在起点src，花费为0
    dp[0][src] = 0;

    for (int i = 1; i <= maxSteps; i++) { // 遍历乘坐趟数（从1到k+1）
        // 1. 先继承上一趟的结果（因为“最多”坐i趟，可以少坐）
        for (int j = 0; j < n; j++) {
            dp[i][j] = dp[i - 1][j];
        }

        // 2. 遍历所有路线，尝试走一步
        for (int e = 0; e < m; e++) { // 遍历校车路线
            int u = from[e];
            int v = to[e];
            int w = cost[e];

            // 如果上一趟能到达u，且总花费更小，就更新dp[i][v]
            if (dp[i - 1][u] != INF) {
                dp[i][v] = min_val(dp[i][v], dp[i - 1][u] + w);
            }
        }
    }

    
    // 输出结果
    if (dp[maxSteps][dest] == INF) {
        printf("-1\n");
    } else {
        printf("%d\n", dp[maxSteps][dest]);
    }

    // 释放动态内存
    for (int i = 0; i <= maxSteps; i++) {
        free(dp[i]);
    }
    free(dp);
    free(from);
    free(to);
    free(cost);

    return 0;
}