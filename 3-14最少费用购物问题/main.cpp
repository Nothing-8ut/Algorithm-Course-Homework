#include <iostream>
#include <fstream>
using namespace std;

// 最多购买 5 种商品
const int MAX_B = 5;

// 最多 99 种优惠方案，再加 5 种商品的正常单买方案
const int MAX_OFFER = 105;

// 每种商品最多购买 5 个，每种商品有 0～5 共 6 种数量状态
// 最多有 6^5 = 7776 个状态
const int MAX_STATE = 7776;

// 表示一个很大的费用
const int INF = 1000000000;

// B：需要购买的商品种类数
// S：优惠方案数量
int B, S;

// code[i]：第 i 种商品的编号
// need[i]：第 i 种商品需要购买的数量
// unitPrice[i]：第 i 种商品的正常单价
int code[MAX_B];
int need[MAX_B];
int unitPrice[MAX_B];

// offerQty[i][j]：第 i 个方案中包含第 j 种商品的数量
// offerPrice[i]：第 i 个方案的价格
int offerQty[MAX_OFFER][MAX_B];
int offerPrice[MAX_OFFER];

// dp[state]：达到 state 所表示的购买数量时需要的最少费用
int dp[MAX_STATE];

// power6[i] 保存 6 的 i 次方，用于表示购买状态
int power6[MAX_B];

int main()
{
    // 打开商品信息文件、优惠信息文件和输出文件
    ifstream fin("input.txt");
    ifstream foffer("offer.txt");
    ofstream fout("output.txt");

    // 读取需要购买的商品种类数
    fin >> B;

    // 读取每种商品的编号、需要数量和正常单价
    for (int i = 0; i < B; i++)
        fin >> code[i] >> need[i] >> unitPrice[i];

    // 读取优惠方案数量
    foffer >> S;

    // 读取每个优惠方案
    for (int i = 0; i < S; i++)
    {
        // kinds 表示该优惠方案中包含几种商品
        int kinds;
        foffer >> kinds;

        // 读取优惠方案中的每一种商品
        for (int j = 0; j < kinds; j++)
        {
            int c, k;

            // c 是商品编号，k 是商品数量
            foffer >> c >> k;

            // 根据商品编号找到它在购物清单中的位置
            for (int t = 0; t < B; t++)
            {
                if (code[t] == c)
                    offerQty[i][t] += k;
            }
        }

        // 读取该优惠方案的总价
        foffer >> offerPrice[i];
    }

    /*
        除了优惠方案，还需要加入正常单买方案。

        例如某种商品单价为 5，
        就加入一个“购买 1 个该商品，费用为 5”的方案。

        这样后面的动态规划只需要统一处理所有购买方案。
    */
    for (int i = 0; i < B; i++)
    {
        offerQty[S][i] = 1;
        offerPrice[S] = unitPrice[i];
        S++;
    }

    /*
        每种商品的购买数量为 0～5，
        因此使用六进制表示购买状态。

        power6[i] 表示 6 的 i 次方。
    */
    power6[0] = 1;

    for (int i = 1; i < B; i++)
        power6[i] = power6[i - 1] * 6;

    // 计算全部状态数量，即 6 的 B 次方
    int totalStates = 1;

    for (int i = 0; i < B; i++)
        totalStates *= 6;

    // 初始时所有状态都不可达
    for (int i = 0; i < totalStates; i++)
        dp[i] = INF;

    // 状态 0 表示什么商品都没有购买，费用为 0
    dp[0] = 0;

    // 依次处理每一个购买状态
    for (int state = 0; state < totalStates; state++)
    {
        // 当前状态不可达时直接跳过
        if (dp[state] == INF)
            continue;

        // current[i] 表示当前已经购买的第 i 种商品数量
        int current[MAX_B] = {0};

        // 将六进制状态转换成每种商品的购买数量
        int x = state;
        bool valid = true;

        for (int i = 0; i < B; i++)
        {
            current[i] = x % 6;
            x /= 6;

            // 已购买数量不能超过需要数量
            if (current[i] > need[i])
                valid = false;
        }

        if (!valid)
            continue;

        // 尝试使用每一个购买方案
        for (int i = 0; i < S; i++)
        {
            int nextState = state;
            bool canUse = true;

            // 检查使用该方案后是否超过所需数量
            for (int j = 0; j < B; j++)
            {
                if (current[j] + offerQty[i][j] > need[j])
                {
                    canUse = false;
                    break;
                }

                // 计算使用该方案后的新状态
                nextState += offerQty[i][j] * power6[j];
            }

            /*
                如果可以使用该方案，并且费用更少，
                就更新新状态的最少费用。
            */
            if (canUse &&
                dp[nextState] > dp[state] + offerPrice[i])
            {
                dp[nextState] = dp[state] + offerPrice[i];
            }
        }
    }

    // 计算购买数量完全达到要求时的目标状态
    int target = 0;

    for (int i = 0; i < B; i++)
        target += need[i] * power6[i];

    // 在终端显示结果
    cout << "最少费用：" << dp[target] << '\n';

    // 同时将结果写入 output.txt
    fout << dp[target] << '\n';

    return 0;
}