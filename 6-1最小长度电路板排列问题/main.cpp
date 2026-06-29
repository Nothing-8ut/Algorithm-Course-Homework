#include <iostream>
#include <fstream>
using namespace std;

// n、m 最大为 20
const int N = 20;

// n：电路板数量
// m：连接块数量
int n, m;

// a[i][j] 表示第 i 块电路板是否属于第 j 个连接块
int a[N][N];

// total[j] 表示第 j 个连接块包含的电路板总数
int total[N];

// order 保存当前排列
// bestOrder 保存目前找到的最佳排列
int order[N], bestOrder[N];

// used[i] 表示第 i 块电路板是否已经加入排列
bool used[N];

// firstPos[j] 表示第 j 个连接块第一次出现的位置
// lastPos[j] 表示第 j 个连接块最后一次出现的位置
// placed[j] 表示第 j 个连接块中已经排列的电路板数量
int firstPos[N], lastPos[N], placed[N];

// 当前找到的最小最大连接块长度
int best;

/*
    计算一个完整排列的最大连接块长度。

    对于每一个连接块：
    1. 找到它包含的第一块电路板的位置；
    2. 找到它包含的最后一块电路板的位置；
    3. 两个位置之差就是该连接块的长度。

    最后取所有连接块长度中的最大值。
*/
int getLength(int x[])
{
    int ans = 0;

    // 依次检查每一个连接块
    for (int j = 0; j < m; j++)
    {
        int first = -1;
        int last = -1;

        // 按照当前排列查找该连接块的第一和最后位置
        for (int i = 0; i < n; i++)
        {
            // x[i] 是排列在第 i 个位置的电路板编号
            if (a[x[i]][j] == 1)
            {
                // 第一次遇到该连接块中的电路板
                if (first == -1)
                    first = i;

                // 每次遇到都更新最后位置
                last = i;
            }
        }

        // 更新所有连接块中的最大长度
        if (first != -1 && last - first > ans)
            ans = last - first;
    }

    return ans;
}

/*
    计算当前部分排列的下界。

    下界表示：
    从当前状态继续排列，最终结果至少是多少。

    如果下界已经大于或等于当前最优值，
    当前分支就不可能产生更优解，可以直接剪枝。
*/
int lowerBound(int depth)
{
    int ans = 0;

    // 分别计算每个连接块的长度下界
    for (int j = 0; j < m; j++)
    {
        int value = 0;

        /*
            一个连接块只包含零块或一块电路板时，
            第一块和最后一块的位置相同，长度为 0。
        */
        if (total[j] <= 1)
        {
            value = 0;
        }

        /*
            当前排列中还没有出现该连接块。

            该连接块一共有 total[j] 块电路板。
            即使以后将它们连续排列，长度也至少为：

            total[j] - 1
        */
        else if (placed[j] == 0)
        {
            value = total[j] - 1;
        }

        /*
            该连接块中的所有电路板都已经排列。

            此时连接块长度已经确定，为：

            最后位置 - 第一位置
        */
        else if (placed[j] == total[j])
        {
            value = lastPos[j] - firstPos[j];
        }

        /*
            该连接块已有部分电路板进入排列，
            但还有部分电路板没有排列。

            depth 是当前已经放置的电路板数量，
            下一块电路板最早只能放在 depth 位置。

            剩余电路板数量为：
            total[j] - placed[j]

            即使剩余电路板连续放置，
            最后一块电路板最早也在：

            depth + total[j] - placed[j] - 1

            因此长度至少为：

            depth + total[j] - placed[j] - 1 - firstPos[j]
        */
        else
        {
            value = depth + total[j] - placed[j]
                    - 1 - firstPos[j];
        }

        // 目标是最小化所有连接块中的最大长度
        if (value > ans)
            ans = value;
    }

    return ans;
}

/*
    递归搜索最佳排列。

    depth 表示当前已经排列了多少块电路板，
    同时也是下一块电路板要放入的位置。
*/
void search(int depth)
{
    /*
        如果当前下界已经不小于已有最优值，
        即使继续排列也不可能得到更优结果。
    */
    if (lowerBound(depth) >= best)
        return;

    /*
        depth 等于 n，说明所有电路板均已排列，
        当前已经得到一个完整方案。
    */
    if (depth == n)
    {
        // 完整排列时，下界就是实际最大连接块长度
        best = lowerBound(depth);

        // 保存新的最佳排列
        for (int i = 0; i < n; i++)
            bestOrder[i] = order[i];

        return;
    }

    /*
        尝试将每一块尚未使用的电路板
        放入当前的 depth 位置。
    */
    for (int board = 0; board < n; board++)
    {
        // 已经使用的电路板不能再次放入
        if (used[board])
            continue;

        /*
            保存修改前的数据。

            递归返回后，需要恢复这些数据，
            才能继续尝试其他电路板。
        */
        int oldFirst[N];
        int oldLast[N];
        int oldPlaced[N];

        for (int j = 0; j < m; j++)
        {
            oldFirst[j] = firstPos[j];
            oldLast[j] = lastPos[j];
            oldPlaced[j] = placed[j];
        }

        // 将当前电路板放入排列
        order[depth] = board;
        used[board] = true;

        /*
            根据当前加入的电路板，
            更新它所属的各个连接块。
        */
        for (int j = 0; j < m; j++)
        {
            if (a[board][j] == 1)
            {
                // 如果是该连接块第一次出现
                if (placed[j] == 0)
                    firstPos[j] = depth;

                // 更新最后一次出现的位置
                lastPos[j] = depth;

                // 已排列数量增加
                placed[j]++;
            }
        }

        // 继续安排下一块电路板
        search(depth + 1);

        /*
            回溯：
            取消当前选择，恢复修改前的状态。
        */
        used[board] = false;

        for (int j = 0; j < m; j++)
        {
            firstPos[j] = oldFirst[j];
            lastPos[j] = oldLast[j];
            placed[j] = oldPlaced[j];
        }
    }
}

int main()
{
    // 打开输入文件和输出文件
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    // 读取电路板数量和连接块数量
    fin >> n >> m;

    // 读取电路板和连接块之间的所属关系
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            fin >> a[i][j];

            // 统计每个连接块包含多少块电路板
            total[j] += a[i][j];
        }
    }

    /*
        先使用自然顺序：

        1 2 3 ... n

        作为初始可行方案。
    */
    for (int i = 0; i < n; i++)
    {
        order[i] = i;
        bestOrder[i] = i;
    }

    // -1 表示该连接块目前还没有出现
    for (int j = 0; j < m; j++)
    {
        firstPos[j] = -1;
        lastPos[j] = -1;
    }

    // 计算初始方案的最大连接块长度
    best = getLength(bestOrder);

    // 从第 0 个排列位置开始搜索
    search(0);

    // 输出最小长度
    fout << best << '\n';
    cout << best << '\n';

    // 输出最佳排列
    for (int i = 0; i < n; i++)
    {
        // 内部编号从 0 开始，输出编号需要加 1
        fout << bestOrder[i] + 1;
        cout << bestOrder[i] + 1;

        if (i < n - 1)
        {
            fout << ' ';
            cout << ' ';
        }
    }
    cout << '\n';

    return 0;
}
