//排序，目的是将一组 无序 的记录调整为 有序 的记录序列

//排序的稳定性
/*比如冒泡排序(交换类)、插入排序(除了希尔排序)、归并排序是稳定的；
快速排序(交换类)、堆排序(选择类)、选择排序通常是不稳定的。
*/

//内部排序与外部排序

//内部排序的分类：简单排序O(n^2) 高级排序O(nlongn) 线性排序O(d*n)
//插入类 交换类 选择类 归并类      其他方法



//插入类
//从无序序列里面拿出一个元素，1.比较定位，2.移动相应的有序序列，3.插入

//直接插入排序 顺序  从右往左比较好(比较的时候直接移动了)
//最好情况O(n) 最差情况O(n^2) 平均情况O(n^2)
void InsertionSort(int *R,int length){//稳定的排序
    for(int i=1;i<length;i++){
        int x=R[i];
        for(int j=i-1;j>=0;j--){
            if(R[j]>x){
                R[j+1]=R[j];//移动
            }
            R[j+1]=x;//插入
            break;
        }
    }
}
//折半插入排序 折半  
//最好情况O(nlongn)  平均情况O(n^2) 减少了比较次数
//可以稳定可以不稳定，取决于折半查找的条件，条件强则稳定



//两路插入排序(略) 折半


//链表插入排序 链表存储
//平均情况O(n^2) 减少了移动次数


//希尔排序 逐趟缩小增量  
//平均时间不确定 最好时间O(nlongn) 
//不稳定





//交换类
//冒泡  交换相邻的两个数据
void BubbleSort(int *R,int n){
    int last_swap_pos=n-1;
    do{
        int end_bubble_pos=last_swap_pos;
        for(int j=0;j+1<=end_bubble_pos;j++){
            for(R[j]>R[j+1]){
                swap(R,j,j+1);
                last_swap_pos=j;
            }
        }
    }while(last_swap_pos!=end_bubble_pos);
}
//快速  交换相邻的两个数据块
//找到一个枢纽
int Partition(int *R,int low,int high){ //时间复杂度O(n)
    int pivot=R[low];
    while(low<high){
        while(low<high && R[high]>=pivot){
            high--;
        }
        R[low]=R[high];
        while(low<high && R[low]<=pivot){
            low++;
        }
        R[high]=R[low];
    }
    R[low]=pivot;
    return low;
}

int QuickSort(int *R,int low ,int high){ //时间复杂度O(n*logn) 最好/平均情况logn是树的高度
    if(low<high){//判断条件
        int pivot_pos=Partition(R,low,high);
        QuickSort(R,low,pivot_pos-1);
        QuickSort(R,pivot_pos+1,high);
    }
}
/*怎么选取避免最坏情况
1.随机选取元素
2.选取三个元素，取中间值
*/





//选择类
//简单选择排序
void SelectSort(int *R,int n){//三种时间复杂度都是O(n^2) 不稳定
    for(int i=0;i<n;i++){
        int j=SelectMin(R,n,i);//从i开始的最小值，j是索引
        swap(R,i,j);
    }
}
//树形选择排序(略)

//堆排序
//时间复杂度O(nlogn) 额外空间复杂度是O(1)




//归并类
//合并有序子序列

//单个归并操作
void Merge(int *New, int *R, int l, int m, int n) {//把R搬到New   l是起点，m、n是终点
    for (int r = l, p = l, q = m+1; p ≤ m && q ≤ n; ++r) {
        if (R[p] ≤ R[q]) New[r] = R[p++];
        else New[r] = R[q++];
    }
    if (p < m) New[r..n] = R[p..m];
    if (q < n) New[r..n] = R[q..n];
}

//一趟归并操作
void MergePass(int *New, int *R, int len, int n) {
    int i = 0;
    while (i + 2 * len < n) {
        Merge(New, R, i, i + len -1, i + 2*len -1);
        i += 2*len;
    }
    if (i + len < n)
        Merge(New, R, i, i + len - 1, n - 1);
    else
        New[i..n-1] = R[i..n-1];
}

//迭代的并归排序
void MergeSort(int *R, int n) {
    int *New = (int *) calloc(n, sizeof(int));
    for (int len = 1; len < n; len *= 2) {
        MergePass(New, R, len, n); // R -> New
        len *= 2;
        MergePass(R, New, len, n); // New -> R
    }
    free(New);
}




//递归的并归排序
void MergeSort(int *New, int *R, int i, int j) {
    if (i == j) New[i] = R[i];
    else {
        int mid = (i+j)/2;
        MergeSort(New, R, i, mid);
        MergeSort(New, R, mid+1, j);
        Merge(R, New, i, mid, j);
        New[i..j] = R[i..j];
    }
}