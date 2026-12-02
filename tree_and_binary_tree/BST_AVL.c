int isBST(Node* root,int min_val, int max_val) {
    if (root == NULL) return 1;
    
    // 如果当前节点的值不在合法范围内，则不是 BST
    if (root->data <= min_val || root->data >= max_val) return 0;
    
    return isBST(root->left, min_val, root->data) && 
           isBST(root->right, root->data, max_val);
}

int isAVL(Node* root) {
    if (root == NULL) return 0;
    
    int left_h = isAVL(root->left);
    if (left_h == -1) return -1; // 左子树不平衡
    
    int right_h = isAVL(root->right);
    if (right_h == -1) return -1; // 右子树不平衡
    
    // 检查当前节点平衡因子
    if (left_h - right_h > 1 ||left_h - right_h < -1) return -1;
    
    // 返回当前树的高度
    return (left_h > right_h ? left_h : right_h) + 1;
}

//------------------------------------------------------------------
//二叉搜索树
TreeNode *Search(TreeNode* N,int x){
    if(!N){
        return NULL;
    }
    if(N->key==X){
        return N;
    }
    if(N->key<x){
        return Search(N->right,x);
    }
    return Search(N->left,x);
}

TreeNode *Insert(TreeNode* N,TreeNode *New){
    if(!N){
        return New;
    }
    if(N->key==New->key){
        return N;
    }
    if(N->key<New->key){
        N->right=Insert(N->right,New);
    }
    else{
        N->left=Insert(N->left,New);
    }
    return N;
}

/*删除
1.若为叶节点，直接删除
2.若右子树为空，左子树填补
3.若左子树为空，右子树填补
4.找到比N大的最小元素填补，再删除原节点
*/

TreeNode *Delete(TreeNode* Root,TreeNode *N){
    if (!Root) return NULL;
            
    if (N->key < Root->key) 
        Root->left = Delete(Root->left, N);
    else if (N->key > Root->key) 
        Root->right = Delete(Root->right, N);
    else {//找到N节点
        if (!Root->right) return Root->left;      
        if (!Root->left) return Root->right;
        // … find the left-most node, say S, of right tree
        Root->key = S->key;
        Root->right = Delete(Root->right, S);
    }
    return Root; // 返回更新后的当前子树根
}

//-----------------------------------------------------------
//AVL树
//AVL树高度为h,最少含有Fib h+2 -1个节点

//平衡旋转技术
/*左左 右旋
右右 左旋
左右 先左旋再右旋
右左 先右旋再左旋
*/

//----------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
// 1. 定义 AVL 树节点结构体
typedef struct TreeNode {
    int key;                // 键值
    int height;             // 节点高度
    struct TreeNode *left;  // 左孩子
    struct TreeNode *right; // 右孩子
} TreeNode;
// 2. 获取节点高度 (空节点高度为 0)
int getHeight(TreeNode *N) {
    if (N == NULL) return 0;
    return N->height;
}
// 3. 求最大值 (辅助函数)
int max(int a, int b) {
    return (a > b) ? a : b;
}
// 4. 创建新节点
TreeNode* createNode(int key) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    node->key = key;
    node->height = 1; // 新节点初始高度为 1
    node->left = NULL;
    node->right = NULL;
    return node;
}
// 右旋 (处理 LL 型失衡)
TreeNode* rightRotate(TreeNode *y) {
    TreeNode *x = y->left;
    TreeNode *T2 = x->right;

    //旋转过程
    x->right = y;
    y->left = T2;

    // 更新高度 (必须先更新 y，再更新 x)
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x; // 返回新的根节点
}
// 左旋 (处理 RR 型失衡)
TreeNode* leftRotate(TreeNode *x) {
    TreeNode *y = x->right;
    TreeNode *T2 = y->left;

    // 旋转过程
    y->left = x;
    x->right = T2;

    // 更新高度 (必须先更新 x，再更新 y)
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y; // 返回新的根节点
}

TreeNode* rebalance(TreeNode *N) {
    // 1. 更新当前节点的高度
    N->height = 1 + max(getHeight(N->left), getHeight(N->right));
    // 2. 计算平衡因子 (左子树高度 - 右子树高度)
    int balance = getHeight(N->left) - getHeight(N->right);
    // 3. 如果失衡，判断属于哪种情况并旋转
    // 情况 1: LL (左左) -> 右旋
    if (balance > 1 && getHeight(N->left->left) >= getHeight(N->left->right)) {
        return rightRotate(N);
    }
    // 情况 2: LR (左右) -> 先左旋后右旋
    if (balance > 1 && getHeight(N->left->right) > getHeight(N->left->left)) {
        N->left = leftRotate(N->left);
        return rightRotate(N);
    }
    // 情况 3: RR (右右) -> 左旋
    if (balance < -1 && getHeight(N->right->right) >= getHeight(N->right->left)) {
        return leftRotate(N);
    }
    // 情况 4: RL (右左) -> 先右旋后左旋
    if (balance < -1 && getHeight(N->right->left) > getHeight(N->right->right)) {
        N->right = rightRotate(N->right);
        return leftRotate(N);
    }
    // 如果平衡，直接返回原节点
    return N;
}

TreeNode* Insert(TreeNode *N, TreeNode *New) {//1-2次旋转
    // 1. 正常的 BST 插入
    if (N == NULL) return New; 
    if (New->key < N->key) {
        N->left = Insert(N->left, New);
    } else if (New->key > N->key) {
        N->right = Insert(N->right, New);
    } else {
        return N; // 不允许重复键值
    }
    // 2. 调用 rebalance 进行更新高度和旋转
    return rebalance(N);
}
//-----------------------------------------------------------------------------
TreeNode *Delete(TreeNode* Root,TreeNode *N){
    if (!Root) return NULL;
            
    if (N->key < Root->key) 
        Root->left = Delete(Root->left, N);
    else if (N->key > Root->key) 
        Root->right = Delete(Root->right, N);
    else {//找到N节点,开始执行删除
        if (!Root->right) return rebalance(Root->left);      
        if (!Root->left) return rebalance(Root->right);
        // … find the left-most node, say S, of right tree
        TreeNode* S = Root->right;
        while (S->left != NULL) {
            S = S->left;
        }
        Root->key = S->key;
        Root->right = Delete(Root->right, S);
    }
    return rebalance(Root); 
}