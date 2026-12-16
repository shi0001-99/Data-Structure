#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define MAXN 200005

int parent[MAXN];

void init(int n) {
    for (int i = 0; i < n; i++) {
        parent[i] = i;
    }
}

int find(int x) {
    if (parent[x] != x) {
        parent[x] = find(parent[x]); // 路径压缩
    }
    return parent[x];
}

void union_sets(int a, int b) {
    int rootA = find(a);
    int rootB = find(b);
    if (rootA != rootB) {
        parent[rootA] = rootB; // 将一个根节点指向另一个根节点
    }
}

int main() {
    int n, m, source, destination;
    
    if (scanf("%d %d %d %d", &n, &m, &source, &destination) != 4) {
        return 0;
    }

    init(n);

    // 读取每条边并合并
    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        union_sets(u, v);
    }

    if (find(source) == find(destination)) {
        printf("true\n");
    } else {
        printf("false\n");
    }

    return 0;
}