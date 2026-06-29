# 题目内容

商店中的每种商品都有正常价格，同时还提供若干优惠商品组合。一个优惠方案可以包含一种或多种商品，并以低于正常购买价格的总价出售。

给定顾客需要购买的商品编号、数量和正常单价，以及商店提供的所有优惠方案，要求计算购买全部所需商品应支付的最少费用。

商品数据由文件 `input.txt` 提供。文件第一行为整数 B，表示需要购买的商品种类数，其中 `0≤B≤5`。接下来的 B 行中，每行包含三个整数 C、K 和 P，分别表示商品编号、需要购买的数量和正常单价。

优惠数据由文件 `offer.txt` 提供。文件第一行为整数 S，表示优惠方案数量。接下来的 S 行中，每行首先给出该优惠方案包含的商品种类数，随后给出每种商品的编号和数量，最后给出优惠方案的总价。

程序需要将购买全部所需商品的最少费用输出到终端，并写入文件 `output.txt`。

# 算法思路

本题采用动态规划方法求解。

由于顾客最多购买 5 种商品，并且每种商品的需要数量最多为 5，因此每种商品的已购买数量只有 0、1、2、3、4、5 六种可能。

程序将每种商品的已购买数量组合看作一个状态。

例如，顾客需要购买两种商品，某个状态为：

```text
2 1
```

表示第一种商品已经购买 2 个，第二种商品已经购买 1 个。

为了方便使用一维数组保存状态，程序使用六进制形式对状态进行编号。第 i 种商品的已购买数量放在六进制状态的第 i 位。

假设有三种商品，当前购买数量分别为：

```text
2 1 3
```

对应的状态编号为：

```text
2×6⁰+1×6¹+3×6²
```

程序定义：

```text
dp[state]
```

表示达到状态 `state` 时需要支付的最少费用。

开始时没有购买任何商品，因此：

```text
dp[0]=0
```

其他状态暂时无法到达，将其初始化为一个很大的数。

程序首先读取所有优惠方案。为了统一处理正常购买和优惠购买，还把每种商品的正常单买方式也加入购买方案中。

例如，某种商品的正常单价为 5 元，就增加一个购买方案：

```text
购买该商品1个，费用为5元
```

这样，动态规划过程中只需要统一尝试所有优惠方案和正常单买方案。

程序依次检查每一个可以到达的购买状态，并尝试使用每一个购买方案。

假设当前已经购买的商品数量为：

```text
current[0], current[1], ..., current[B-1]
```

使用某个购买方案后，首先检查每种商品的总数量是否超过顾客需要的数量。

如果某种商品购买后超过需要数量，则该方案不能在当前状态下使用。

如果没有超过需要数量，就计算使用方案后的新状态 `nextState`，并进行状态转移：

```text
dp[nextState]
=
min(dp[nextState], dp[state]+方案价格)
```

该式表示，到达新状态的最少费用，可以由原状态的最少费用加上当前购买方案的价格得到。

程序不断更新各个状态的最少费用，直到处理完全部状态。

最后，根据每种商品需要购买的数量计算目标状态。目标状态表示所有商品都已经达到要求数量。该状态对应的 `dp` 值就是购买全部商品所需要支付的最少费用。

最多有 5 种商品，每种商品有 6 种数量状态，因此状态总数最多为：

```text
6⁵=7776
```

每个状态最多尝试 104 个购买方案，每个方案最多检查 5 种商品。因此该算法的计算量较小，可以快速得到最优结果。

时间复杂度为：

```text
O(6^B×(S+B)×B)
```

空间复杂度为：

```text
O(6^B)
```

# 源代码

```cpp
#include <iostream>
#include <fstream>
using namespace std;

const int MAX_B = 5;
const int MAX_OFFER = 105;
const int MAX_STATE = 7776;
const int INF = 1000000000;

int B, S;
int code[MAX_B];
int need[MAX_B];
int unitPrice[MAX_B];
int offerQty[MAX_OFFER][MAX_B];
int offerPrice[MAX_OFFER];
int dp[MAX_STATE];
int power6[MAX_B];

int main()
{
    ifstream fin("input.txt");
    ifstream foffer("offer.txt");
    ofstream fout("output.txt");

    fin >> B;

    for(int i=0;i<B;i++)
        fin >> code[i] >> need[i] >> unitPrice[i];

    foffer >> S;

    for(int i=0;i<S;i++)
    {
        int kinds;
        foffer >> kinds;

        for(int j=0;j<kinds;j++)
        {
            int c, k;
            foffer >> c >> k;

            for(int t=0;t<B;t++)
                if(code[t] == c)
                    offerQty[i][t] += k;
        }

        foffer >> offerPrice[i];
    }

    for(int i=0;i<B;i++)
    {
        offerQty[S][i] = 1;
        offerPrice[S] = unitPrice[i];
        S++;
    }

    power6[0] = 1;

    for(int i=1;i<B;i++)
        power6[i] = power6[i - 1] * 6;

    int totalStates = 1;

    for(int i=0;i<B;i++)
        totalStates *= 6;

    for(int i=0;i<totalStates;i++)
        dp[i] = INF;

    dp[0] = 0;

    for(int state=0;state<totalStates;state++)
    {
        if(dp[state] == INF)
            continue;

        int current[MAX_B] = {0};
        int x = state;
        bool valid = true;

        for(int i=0;i<B;i++)
        {
            current[i] = x % 6;
            x /= 6;

            if(current[i] > need[i])
                valid = false;
        }

        if(!valid)
            continue;

        for(int i=0;i<S;i++)
        {
            int nextState = state;
            bool canUse = true;

            for(int j=0;j<B;j++)
            {
                if(current[j] + offerQty[i][j] > need[j])
                {
                    canUse = false;
                    break;
                }

                nextState += offerQty[i][j] * power6[j];
            }

            if(canUse && dp[nextState] > dp[state] + offerPrice[i])
                dp[nextState] = dp[state] + offerPrice[i];
        }
    }

    int target = 0;

    for(int i=0;i<B;i++)
        target += need[i] * power6[i];

    cout << "最少费用：" << dp[target] << '\n';
    fout << dp[target] << '\n';

    return 0;
}
```

# 运行结果

输入文件 `input.txt`：

```text
2
7 3 2
8 2 5
```

优惠文件 `offer.txt`：

```text
2
1 7 3 5
2 7 1 8 2 10
```

程序运行后，终端显示：

```text
最少费用：14
```

输出文件 `output.txt`：

```text
14
```

第一种购买方式是直接使用“3 个商品 7，价格为 5 元”的优惠方案，再正常购买 2 个商品 8，总费用为 15 元。

更优的购买方式是先使用“1 个商品 7 加 2 个商品 8，价格为 10 元”的优惠方案，再正常购买 2 个商品 7，共需 4 元，因此总费用为：

```text
10+4=14
```

所以购买全部所需商品的最少费用为 14 元。
