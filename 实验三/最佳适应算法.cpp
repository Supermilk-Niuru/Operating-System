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
        int best = -1;
        // 找到能够满足要求的最小分区
        for (int j = 0; j < freeList.size(); j++) {
            if (freeList[j].size >= need) {
                if (best == -1 ||
                    freeList[j].size < freeList[best].size) {
                    best = j;
                }
            }
        }
        if (best == -1) {
            cout << "分配失败" << endl;
        } else {
            cout << "分配成功，起始地址："
                 << freeList[best].start << endl;
            freeList[best].start += need;
            freeList[best].size -= need;
            if (freeList[best].size == 0) {
                freeList.erase(freeList.begin() + best);
            }
        }
    }
    cout << "空闲分区队列：" << endl;
    for (auto p : freeList) {
        cout << p.start << " " << p.size << endl;
    }
    return 0;
}
