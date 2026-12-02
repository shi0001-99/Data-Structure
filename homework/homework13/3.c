#include <stdio.h>
#include <stdlib.h>

int parent[100005];

int find(int x)
{
    if (parent[x] != x)
        parent[x] = find(parent[x]);

    return parent[x];
}

void unite(int x, int y)
{
    int fx = find(x);
    int fy = find(y);

    if (fx != fy)
        parent[fx] = fy;
}

int main()
{
    int n, m, w;

    scanf("%d%d%d", &n, &m, &w);

    int c[100005];
    int d[100005];

    // 读取每件展览品的价格和价值
    for (int i = 1; i <= n; i++)
    {
        scanf("%d%d", &c[i], &d[i]);
        parent[i] = i;
    }

    // 读取搭配关系，使用并查集合并
    for (int i = 1; i <= m; i++)
    {
        int u, v;
        scanf("%d%d", &u, &v);

        unite(u, v);
    }

    // 统计每个集合的总价格和总价值
    long long cost[100005] = {0};
    long long value[100005] = {0};

    for (int i = 1; i <= n; i++)
    {
        int root = find(i);

        cost[root] += c[i];
        value[root] += d[i];
    }

    // 01背包
    long long *dp = (long long *)calloc(w + 1, sizeof(long long));

    for (int i = 1; i <= n; i++)
    {
        // 只处理集合的根节点
        if (parent[i] == i && cost[i] <= w)
        {
            for (int j = w; j >= cost[i]; j--)
            {
                long long temp = dp[j - cost[i]] + value[i];

                if (temp > dp[j])
                    dp[j] = temp;
            }
        }
    }

    printf("%lld\n", dp[w]);

    free(dp);

    return 0;
}
