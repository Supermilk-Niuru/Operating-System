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
    for (int i = 0; i < m; i++) {
        int need;
        cin >> need;
        int worst = -1;
        // 找到能够满足要求的最大分区
        for (int j = 0; j < freeList.size(); j++) {
            if (freeList[j].size >= need) {
                if (worst == -1 ||
                    freeList[j].size > freeList[worst].size) {
                    worst = j;
                }
            }
        }
        if (worst == -1) {
            cout << "分配失败" << endl;
        } else {
            cout << "分配成功，起始地址："
                 << freeList[worst].start << endl;
            freeList[worst].start += need;
            freeList[worst].size -= need;
            if (freeList[worst].size == 0) {
                freeList.erase(freeList.begin() + worst);
            }
        }
    }
    cout << "空闲分区队列：" << endl;
    for (auto p : freeList) {
        cout << p.start << " " << p.size << endl;
    }
    return 0;
}
