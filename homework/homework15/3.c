#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// 定义邻接表节点
typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

int main() {
    int n, m;//n门课，m组关系
    if (scanf("%d %d", &n, &m) != 2) return 0;

    // 动态分配邻接表头指针数组
    Node** adjList = (Node**)calloc(n, sizeof(Node*));
    // 记录每门课程的入度
    int* inDegree = (int*)calloc(n, sizeof(int));

    // 读取关系并建图
    for (int i = 0; i < m; i++) {
        int after, before;
        scanf("%d %d", &after, &before);
        
        // 先修 before，再修 after，所以边是 before -> after
        Node* newNode = (Node*)malloc(sizeof(Node));
        newNode->vertex = after;
        newNode->next = adjList[before];
        adjList[before] = newNode;
        
        // after 的入度加 1
        inDegree[after]++;
    }

    // 使用数组模拟队列
    int* queue = (int*)malloc(n * sizeof(int));
    int front = 0, rear = 0;

    // 将所有入度为 0 的课程入队
    for (int i = 0; i < n; i++) {
        if (inDegree[i] == 0) {
            queue[rear++] = i;
        }
    }

    int count = 0; // 记录已修完的课程数

    // 拓扑排序过程
    while (front < rear) {
        int curr = queue[front++];
        count++; // 修完一门课

        // 遍历所有以 curr 为先修课的课程
        Node* temp = adjList[curr];
        while (temp != NULL) {
            int nextCourse = temp->vertex;
            inDegree[nextCourse]--;
            if (inDegree[nextCourse] == 0) {
                queue[rear++] = nextCourse;
            }
            temp = temp->next;
        }
    }

    // 如果修完的课程数等于总课程数，说明无环，可以修完
    if (count == n) {
        printf("true\n");
    } else {
        printf("false\n");
    }

    return 0;
}