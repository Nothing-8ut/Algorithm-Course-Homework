# 题目内容

给定 n 块电路板和 m 个连接块，需要将所有电路板按照一定顺序插入具有 n 个插槽的机箱中。

设电路板集合为：

```text
B={1,2,...,n}
```

连接块集合为：

```text
L={N1,N2,...,Nm}
```

每个连接块由若干块电路板组成。在一种确定的电路板排列中，一个连接块的长度等于该连接块所包含的第一块电路板与最后一块电路板之间的位置距离。

不同的电路板排列会产生不同的连接块长度。要求找出一种最佳排列，使所有连接块中的最大长度达到最小。

输入文件为 `input.txt`。第一行包含两个正整数 n 和 m，其中 `1≤n,m≤20`。接下来的 n 行每行包含 m 个数。第 i 行第 j 个数为 1，表示第 i 块电路板属于第 j 个连接块；为 0，表示第 i 块电路板不属于第 j 个连接块。

输出文件为 `output.txt`。第一行输出最小的最大连接块长度，第二行输出对应的最佳电路板排列。

# 算法思路

本题需要从 n 块电路板的所有排列中找出最佳排列。n 块电路板一共有 n! 种排列，如果直接枚举所有排列，并在每个完整排列形成后再计算结果，会产生较大的计算量。

程序采用递归分支限界法进行搜索。

递归过程按照从左到右的顺序确定电路板排列。设当前已经排列了 `depth` 块电路板，则下一块电路板需要放入下标为 `depth` 的位置。

程序使用数组 `used` 记录每块电路板是否已经加入排列。对于每一个尚未使用的电路板，程序依次尝试将其放到当前位置，然后继续递归安排剩余电路板。

如果不进行剪枝，递归搜索仍然会检查全部 n! 种排列。因此，程序为每一个部分排列计算一个下界，并根据下界判断该分支是否值得继续搜索。

对于第 j 个连接块，程序记录以下信息：

```text
total[j]
```

表示该连接块一共包含多少块电路板。

```text
placed[j]
```

表示该连接块中已经进入当前排列的电路板数量。

```text
firstPos[j]
```

表示该连接块在当前排列中第一次出现的位置。

```text
lastPos[j]
```

表示该连接块在当前排列中最后一次出现的位置。

计算下界时，根据连接块当前的排列情况分为三种情况。

第一种情况是该连接块还没有任何电路板进入当前排列，即：

```text
placed[j]=0
```

假设该连接块包含 `total[j]` 块电路板，即使这些电路板以后全部连续排列，第一块电路板与最后一块电路板之间的距离也至少为：

```text
total[j]-1
```

因此，该值可以作为连接块长度的下界。

第二种情况是该连接块中的所有电路板都已经进入当前排列，即：

```text
placed[j]=total[j]
```

此时该连接块的长度已经完全确定，其长度为：

```text
lastPos[j]-firstPos[j]
```

第三种情况是该连接块已经有部分电路板进入排列，但仍有部分电路板没有排列。

当前已经排列了 `depth` 块电路板，因此下一块电路板最早只能放在下标为 `depth` 的位置。

该连接块剩余的电路板数量为：

```text
total[j]-placed[j]
```

即使将这些剩余电路板全部连续放置，最后一块电路板最早也只能位于：

```text
depth+total[j]-placed[j]-1
```

因此，该连接块最终长度至少为：

```text
depth+total[j]-placed[j]-1-firstPos[j]
```

程序分别计算所有连接块的长度下界，并取其中的最大值，作为当前部分排列的整体下界。

程序首先使用自然顺序：

```text
1 2 3 ... n
```

构造一个完整排列，并计算这个排列的最大连接块长度，将其作为初始最优值。

搜索过程中，如果当前部分排列的下界已经大于或等于当前最优值，说明从该部分排列继续搜索，不可能产生更小的最大连接块长度。因此，程序直接结束该分支，不再继续递归。

如果当前下界小于最优值，程序继续尝试尚未使用的电路板。

当 `depth` 等于 n 时，表示所有电路板都已经进入排列。此时得到一个完整排列，当前下界就是该排列的实际最大连接块长度。

如果该长度小于当前最优值，程序就更新最优长度，并保存当前排列。

每次尝试一块电路板后，程序都需要记录修改前的连接块信息。递归返回时，再将这些信息恢复，从而继续尝试其他电路板。这一过程称为回溯。

当所有可能得到更优结果的分支都搜索完成后，保存的结果就是最小的最大连接块长度及其对应排列。

该算法在最坏情况下仍可能检查全部排列，最坏时间复杂度约为：

```text
O(m·n!)
```

递归深度最大为 n。程序通过下界剪枝，可以提前排除大量不可能产生更优结果的排列，因此实际搜索数量通常远少于 n!。

# 源代码

```cpp
#include <iostream>
#include <fstream>
using namespace std;

const int N=20;
int n,m,a[N][N],total[N];
int order[N],bestOrder[N];
bool used[N];
int firstPos[N],lastPos[N],placed[N];
int best;

int getLength(int x[]){
    int ans=0;
    for(int j=0;j<m;j++){
        int first=-1,last=-1;
        for(int i=0;i<n;i++)
            if(a[x[i]][j]){
                if(first==-1)first=i;
                last=i;
            }
        if(first!=-1&&last-first>ans)ans=last-first;
    }
    return ans;
}

int lowerBound(int depth){
    int ans=0;
    for(int j=0;j<m;j++){
        int value;
        if(total[j]<=1)value=0;
        else if(placed[j]==0)value=total[j]-1;
        else if(placed[j]==total[j])value=lastPos[j]-firstPos[j];
        else value=depth+total[j]-placed[j]-1-firstPos[j];
        if(value>ans)ans=value;
    }
    return ans;
}

void search(int depth){
    if(lowerBound(depth)>=best)return;
    if(depth==n){
        best=lowerBound(depth);
        for(int i=0;i<n;i++)bestOrder[i]=order[i];
        return;
    }

    for(int board=0;board<n;board++){
        if(used[board])continue;

        int oldFirst[N],oldLast[N],oldPlaced[N];
        for(int j=0;j<m;j++){
            oldFirst[j]=firstPos[j];
            oldLast[j]=lastPos[j];
            oldPlaced[j]=placed[j];
        }

        order[depth]=board;
        used[board]=true;

        for(int j=0;j<m;j++)
            if(a[board][j]){
                if(placed[j]==0)firstPos[j]=depth;
                lastPos[j]=depth;
                placed[j]++;
            }

        search(depth+1);
        used[board]=false;

        for(int j=0;j<m;j++){
            firstPos[j]=oldFirst[j];
            lastPos[j]=oldLast[j];
            placed[j]=oldPlaced[j];
        }
    }
}

int main(){
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    fin>>n>>m;
    for(int i=0;i<n;i++)
        for(int j=0;j<m;j++){
            fin>>a[i][j];
            total[j]+=a[i][j];
        }

    for(int i=0;i<n;i++)order[i]=bestOrder[i]=i;
    for(int j=0;j<m;j++)firstPos[j]=lastPos[j]=-1;

    best=getLength(bestOrder);
    search(0);

    fout<<best<<'\n';
    cout<<best<<'\n';

    for(int i=0;i<n;i++){
        fout<<bestOrder[i]+1;
        cout<<bestOrder[i]+1;
        if(i<n-1){
            fout<<' ';
            cout<<' ';
        }
    }
    cout<<'\n';

    return 0;
}
```

# 运行结果

输入文件 `input.txt`：

```text
8 5
1 1 1 1 1
0 1 0 1 0
0 1 1 1 0
1 0 1 1 0
1 0 1 0 0
1 1 0 1 0
0 0 0 0 1
0 1 0 0 1
```

输出文件 `output.txt`：

```text
4
5 4 3 1 6 2 8 7
```

在排列 `5 4 3 1 6 2 8 7` 中，所有连接块的长度均不超过 4，因此该排列的最大连接块长度为 4。经过分支限界搜索，没有能够得到最大连接块长度小于 4 的排列，所以最终最小长度为 4。
