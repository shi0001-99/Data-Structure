//AOV网
procedure TopplogicalSort(V,E){//O(V+E)  AOV网需要是 有向无环图
    int Indegree[|V|]={0};
    foreach (u, v) in E: InDegree[v]++;

    Stack TopoStack;
    foreach v in V: if InDegree[v] = 0: TopoStack.push(v);

    while (!TopoStack.empty()):
        v = TopoStack.pop();
        print(v);
        foreach (v, u) in E:
            InDegree[u]--;
            if InDegree[u] = 0: TopoStack.push(u);
}

//拓扑序列=后序遍历顺序的逆序列

//------------------------------------------------------
//AOE网
//所有活动的最少时间 以及 关键活动（增加活动时间，必定导致整体时间增加）