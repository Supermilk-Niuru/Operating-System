#include <iostream>
#include <vector>
using namespace std;
struct Partition {
    int start;
    int size;
};
int main() {
    int n, m;
    cin >> n;
    vector<Partition> freeList(n);
    // 输入空闲分区
    for (int i = 0; i < n; i++) {
        cin >> freeList[i].start >> freeList[i].size;
    }
    cin >> m;
    // 依次输入进程请求
    for (int i = 0; i < m; i++) {
        int need;
        cin >> need;
        bool found = false;
        // 从第一个分区开始查找
        for (int j = 0; j < freeList.size(); j++) {
            if (freeList[j].size >= need) {
                cout << "分配成功，起始地址："
                     << freeList[j].start << endl;
                freeList[j].start += need;
                freeList[j].size -= need;
                // 空闲空间为0，删除该分区
                if (freeList[j].size == 0) {
                    freeList.erase(freeList.begin() + j);
                }
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "分配失败" << endl;
        }
    }
    // 输出最终空闲分区队列
    cout << "空闲分区队列：" << endl;
    for (auto p : freeList) {
        cout << p.start << " " << p.size << endl;
    }
    return 0;
}
