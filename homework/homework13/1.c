#include <stdio.h>
#include <stdbool.h>

#define MAX_N 26 

// 并查集数组，parent[i] 表示节点 i 的父节点
int parent[MAX_N];

void init() {
    for (int i = 0; i < MAX_N; i++) {
        parent[i] = i; // 每个节点的父节点初始化为自己
    }
}

int find(int x) {
    if (parent[x] != x) {
        parent[x] = find(parent[x]); // 路径压缩
    }
    return parent[x];
}

void unionSets(int x, int y) {
    int rootX = find(x);
    int rootY = find(y);
    if (rootX != rootY) {
        parent[rootX] = rootY; // 将一个集合的根节点指向另一个集合的根节点
    }
}

int main() {
    int m;
    scanf("%d", &m);

    init(); 

    // 用于存储所有 "a!=b" 的契约，以便稍后检查
    // 因为最多只有 26 个字母，契约数量不会特别大，可以用数组存
    int neq_pairs[1000][2];
    int neq_count = 0;

    char s[10]; // 用于读取契约字符串，如 "a==b"

    for (int i = 0; i < m; i++) {
        scanf("%s", s);
        int a = s[0] - 'a'; // 将字符 'a'-'z' 转换为 0-25 的索引
        int b = s[3] - 'a';

        if (s[1] == '=') {
            unionSets(a, b);
        } else {
            neq_pairs[neq_count][0] = a;
            neq_pairs[neq_count][1] = b;
            neq_count++;
        }
    }

    bool possible = true;
    for (int i = 0; i < neq_count; i++) {
        int a = neq_pairs[i][0];
        int b = neq_pairs[i][1];
    
        if (find(a) == find(b)) {
            possible = false;
            break;
        }
    }

    // 输出结果
    if (possible) {
        printf("true\n");
    } else {
        printf("false\n");
    }

    return 0;
}