#include <iostream>
#include <fstream>
using namespace std;

/*
    将 n 个圆盘从起点柱移到终点柱。

    n     ：需要移动的圆盘数量
    from  ：起点柱
    help  ：辅助柱
    to    ：终点柱
*/
void hanoi(int n, char from, char help, char to, ofstream& fout)
{
    // 没有圆盘时，不需要移动
    if (n == 0)
        return;

    // 先把上面的 n-1 个圆盘移到辅助柱
    hanoi(n - 1, from, to, help, fout);

    // 将第 n 个圆盘移到终点柱
    fout << n << ' ' << from << ' ' << to << '\n';
    cout << n << ' ' << from << ' ' << to << '\n';

    // 再把辅助柱上的 n-1 个圆盘移到终点柱
    hanoi(n - 1, help, from, to, fout);
}

int main()
{
    // 打开输入文件和输出文件
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    int n;

    // 读取圆盘数量
    fin >> n;

    // 将所有圆盘从 A 柱移动到 B 柱，C 柱作为辅助柱
    hanoi(n, 'A', 'C', 'B', fout);

    // 关闭文件
    fin.close();
    fout.close();

    return 0;
}
