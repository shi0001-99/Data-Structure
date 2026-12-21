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
/*事件（顶点）的最早时间ve(v)：源点到事件v的最长路径  拓扑排序
                          有多个前驱u  ve(v)=max(ve(u)+weight(u,v))
事件（顶点）的最晚时间vl(v)   逆拓扑排序
                          有多个后继u  vl(v)=min(vl(u)-weight(v,u))

活动（弧）的最早时间ee(u,v) = ve(u)
活动（弧）的最晚时间el(u,v) = vl(v)-weight(u,v)

完成活动的时间余量 = el(u,v)-ee(u,v)  为0的是关键活动
*/