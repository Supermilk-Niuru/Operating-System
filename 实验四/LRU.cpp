#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int main() {
    vector<int> memory;   // 从最近使用到最久未使用
    vector<int> out;      // 记录被淘汰的页面
    int page, fault = 0, total = 0;
    cout << "请输入页面请求序列\n";
    while (cin >> page) {
        total++;
        // 查找页面是否在内存中
        cout<<"访问的页面："<<page<<" ";
        auto it = find(memory.begin(), memory.end(), page);
        if (it != memory.end()) {
            // 页面存在，更新最新使用
            memory.erase(it);
            memory.insert(memory.begin(), page);
            cout<<"不发生缺页";
        } else {
            // 发生缺页
            fault++;
            if (memory.size() == 3) {
                // 淘汰最久未使用的页面
                cout<<"缺页"<<" "<<"页面"<<memory.back()<<"淘汰";
                out.push_back(memory.back());
                memory.pop_back();
            }else{
                cout<<"缺页";
                //cout<<"淘汰页面"<<memory.front();
            }
            // 新页面放到最前面
            memory.insert(memory.begin(), page);
            cout<<" "<<"页面"<<page<<"进入";
        }
        cout<<endl;
    }
    cout << "淘汰页面：";
    for (int p : out){
        cout << p << " ";
    }
    cout << endl;
    cout << "缺页总次数：" << fault << endl;
    cout << "缺页中断率：" << fault * 100.0 / total << "%" << endl;
    return 0;
}
