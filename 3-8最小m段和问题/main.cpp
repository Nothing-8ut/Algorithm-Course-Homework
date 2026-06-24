#include <iostream>
#include <fstream>

using namespace std;

// 假设 n 不超过 1000
#define MAXN 1005

// 用一个很大的数表示“无穷大”
#define INF 9999999999

// sum[i]：前 i 个数的和
long long sum[MAXN];

// pre[i]：上一轮分段的结果
long long pre[MAXN];

// now[i]：当前轮分段的结果
long long now[MAXN];

int main()
{
    // 打开输入文件和输出文件
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    int n, m;
    fin >> n >> m;

    /*
        读取序列，同时计算前缀和。

        sum[i] 表示前 i 个数的总和。

        例如序列是：
        2 4 1 3

        那么：
        sum[0] = 0
        sum[1] = 2
        sum[2] = 6
        sum[3] = 7
        sum[4] = 10
    */
    sum[0] = 0;

    for (int i = 1; i <= n; i++)
    {
        long long x;
        fin >> x;

        sum[i] = sum[i - 1] + x;
    }

    /*
        先处理分成 1 段的情况。

        前 i 个数分成 1 段，
        只能把它们全部放在一起。

        所以这一段的和就是 sum[i]。
    */
    for (int i = 1; i <= n; i++)
    {
        pre[i] = sum[i];
    }

    /*
        k 表示当前要分成几段。

        因为分成 1 段已经计算过了，
        所以从分成 2 段开始。
    */
    for (int k = 2; k <= m; k++)
    {
        // 当前这一轮的答案先全部设成很大的数
        for (int i = 0; i <= n; i++)
        {
            now[i] = INF;
        }

        /*
            i 表示考虑前 i 个数。

            要分成 k 个非空段，
            至少需要 k 个数，
            所以 i 从 k 开始。
        */
        for (int i = k; i <= n; i++)
        {
            /*
                j 表示最后一次切割的位置。

                前 j 个数分成 k-1 段；
                第 j+1 个数到第 i 个数作为最后一段。
            */
            for (int j = k - 1; j < i; j++)
            {
                // 最后一段的和
                long long lastSum = sum[i] - sum[j];

                /*
                    pre[j] 是前面 k-1 段中的最大段和。

                    lastSum 是最后一段的和。

                    当前这种切法的最大段和，
                    就是这两个数中较大的一个。
                */
                long long maxSum;

                if (pre[j] > lastSum)
                {
                    maxSum = pre[j];
                }
                else
                {
                    maxSum = lastSum;
                }

                /*
                    题目要求最大段和尽量小。

                    所以在所有切法中，
                    保存最小的 maxSum。
                */
                if (maxSum < now[i])
                {
                    now[i] = maxSum;
                }
            }
        }

        /*
            当前这一轮计算完成后，
            把 now 中的结果复制到 pre。

            下一轮计算时，
            pre 就表示上一轮的结果。
        */
        for (int i = 1; i <= n; i++)
        {
            pre[i] = now[i];
        }
    }

    // pre[n] 就是最终答案
    fout << pre[n] << endl;
    cout << "最小的最大段和为：" << pre[n] << endl;

    fin.close();
    fout.close();

    return 0;
}