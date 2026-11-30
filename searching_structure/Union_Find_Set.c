TreeNode *Find(TreeNode *N) {//O(h)  最坏情况 O(n) -> 改进Union函数
    if (!N) return NULL;
    if (!N->parent) return N;
    return Find(N->parent);
}

TreeNode *Union(TreeNode *N, TreeNode *M) {
    assert(!N->parent && !M->parent && N!=M);
    M->parent = N;
    return N;
}

//优化
TreeNode *Union(TreeNode *N, TreeNode *M) {//加一个字段height
    assert(!N->parent && !M->parent && N≠M);
    if (M->height < N->height) { M->parent = N; return N; }
    if (M->height > N->height) { N->parent = M; return M; }
    else { M->parent = N; N->height++; return N; }
}

TreeNode *Union(TreeNode *N, TreeNode *M) {//任意两个N,M
    N = Find(N); 
    M = Find(M); 
    if (N==M) return N;
    if (M->height < N->height) { M->parent = N; return N; }
    if (M->height > N->height) { N->parent = M; return M; }
    else { M->parent = N; N->height++; return N; }
}

TreeNode *Find(TreeNode *N) {//优化Find,路径压缩
    if (!N) return NULL;
    if (!N->parent) return N;
    N->parent = Find(N->parent);
    return N->parent;
}