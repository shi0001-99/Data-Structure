#include <stdio.h>
#include <stdlib.h>

int *parent;

int find(int x)
{
    if (parent[x] != x)
        parent[x] = find(parent[x]);

    return parent[x];
}

void unite(int a, int b)
{
    int fa = find(a);
    int fb = find(b);

    if (fa != fb)
        parent[fa] = fb;
}

int main()
{
    int n;
    scanf("%d", &n);

    char **a = (char **)malloc(n * sizeof(char *));

    for (int i = 0; i < n; i++)
    {
        a[i] = (char *)malloc((n + 1) * sizeof(char));
        scanf("%s", a[i]);
    }

    int total = n * n * 4;

    parent = (int *)malloc(total * sizeof(int));

    for (int i = 0; i < total; i++)
        parent[i] = i;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            int k = (i * n + j) * 4;

            if (a[i][j] == '.')
            {
                unite(k, k + 1);
                unite(k, k + 2);
                unite(k, k + 3);
            }
            else if (a[i][j] == '/')
            {
                unite(k, k + 3);
                unite(k + 1, k + 2);
            }
            else if (a[i][j] == '\\')
            {
                unite(k, k + 1);
                unite(k + 2, k + 3);
            }

            // 与上方地砖连接
            if (i > 0)
            {
                int up = ((i - 1) * n + j) * 4;
                unite(k, up + 2);
            }

            // 与左边地砖连接
            if (j > 0)
            {
                int left = (i * n + j - 1) * 4;
                unite(k + 3, left + 1);
            }
        }
    }


    int ans = 0;

    for (int i = 0; i < total; i++)
    {
        if (find(i) == i)
            ans++;
    }

    printf("%d\n", ans);

    for (int i = 0; i < n; i++)
        free(a[i]);

    free(a);
    free(parent);

    return 0;
}
