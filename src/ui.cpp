#include "ui.h"
#include "feature.h"   // daysInMonth：validDate 需要判断当月天数
#include <iostream>
#include <string>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// ============================================================
// 界面与工具模块 —— 负责人：成员D（shziyexiao163）
// ============================================================

void initConsole() {
#ifdef _WIN32
    // Windows 控制台默认 936（GBK），切到 65001 才能正确显示 UTF-8 中文
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
}

void showMenu() {
    cout << "\n";
    cout << "================================================\n";
    cout << "       校园快递驿站包裹管理系统  v1.0\n";
    cout << "------------------------------------------------\n";
    cout << "   1. 加载数据文件      2. 保存数据文件\n";
    cout << "   3. 包裹入库          4. 包裹取件\n";
    cout << "   5. 包裹退件          6. 查询包裹\n";
    cout << "   7. 修改信息          8. 删除记录\n";
    cout << "   9. 排序             10. 统计报表\n";
    cout << "  11. 超期预警         12. 货架容量监控\n";
    cout << "   0. 退出系统\n";
    cout << "================================================\n";
}

int inputInt(const string& prompt, int lo, int hi) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return lo;  // 输入流结束，按最小值返回，避免死循环
        }

        // 去掉首尾空白
        string::size_type begin = line.find_first_not_of(" \t\r\n");
        if (begin == string::npos) {
            cout << "输入不能为空，请重新输入。" << endl;
            continue;
        }
        string::size_type end = line.find_last_not_of(" \t\r\n");
        line = line.substr(begin, end - begin + 1);

        bool digitsOnly = true;
        for (string::size_type i = 0; i < line.size(); ++i) {
            char c = line[i];
            if (i == 0 && c == '-') continue;
            if (c < '0' || c > '9') { digitsOnly = false; break; }
        }
        if (!digitsOnly) {
            cout << "请输入数字。" << endl;
            continue;
        }

        int value = atoi(line.c_str());
        if (value < lo || value > hi) {
            cout << "超出范围，请输入 " << lo << " 到 " << hi << " 之间的数。" << endl;
            continue;
        }
        return value;
    }
}

string inputLine(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return "";
        }
        string::size_type begin = line.find_first_not_of(" \t\r\n");
        if (begin == string::npos) {
            cout << "输入不能为空，请重新输入。" << endl;
            continue;
        }
        string::size_type end = line.find_last_not_of(" \t\r\n");
        return line.substr(begin, end - begin + 1);
    }
}

bool validDate(const string& s) {
    if (s.size() != 10) {                // 长度必须是 10
        return false;
    }
    if (s[4] != '-' || s[7] != '-') {    // 第 4、7 位必须是 '-'
        return false;
    }
    for (string::size_type i = 0; i < s.size(); ++i) { // 逐位检查
        if (i == 4 || i == 7) {          // 分隔符位置跳过
            continue;
        }
        if (s[i] < '0' || s[i] > '9') {  // 其他位置必须是数字
            return false;
        }
    }
    int y = atoi(s.substr(0, 4).c_str()); // 取年份
    int m = atoi(s.substr(5, 2).c_str()); // 取月份
    int d = atoi(s.substr(8, 2).c_str()); // 取日
    if (y < 1970 || y > 2100) {          // 年范围限制
        return false;
    }
    if (m < 1 || m > 12) {               // 月份 1~12
        return false;
    }
    if (d < 1 || d > daysInMonth(y, m)) { // 日的范围由当月天数决定
        return false;
    }
    return true;                         // 全部通过
}

bool validShelf(const string& s) {
    if (s.size() != 4) {                 // 长度必须是 4
        return false;
    }
    if (s[0] < 'A' || s[0] > 'F') {      // 区字母必须是 A~F
        return false;
    }
    if (s[1] != '-') {                   // 第 2 位必须是 '-'
        return false;
    }
    if (s[2] < '0' || s[2] > '9' || s[3] < '0' || s[3] > '9') { // 后两位必须是数字
        return false;
    }
    int num = (s[2] - '0') * 10 + (s[3] - '0'); // 拼成两位数字
    return num >= 1 && num <= SHELF_CAPACITY;   // 格号 01~20
}

bool validPhone(const string& s) {
    if (s.size() != 4) {                 // 长度必须是 4
        return false;
    }
    for (string::size_type i = 0; i < s.size(); ++i) { // 逐位检查
        if (s[i] < '0' || s[i] > '9') {  // 必须都是数字
            return false;
        }
    }
    return true;                         // 通过
}

void printHeader() {
    cout << "运单号 | 收件人 | 手机 | 快递公司 | 货架 | 入库日期 | 状态 | 取件码\n";
    cout << "--------------------------------------------------------------------\n";
}

void printOne(const Parcel& p) {
    // TODO(成员D): 建议用 <iomanip> 的 setw 做列对齐，并按状态显示中文
    cout << p.code << " | " << p.receiver << " | " << p.phone << " | "
              << p.carrier << " | " << p.shelf << " | " << p.inDate << " | "
              << p.status << " | " << p.pickCode << "\n";
}

void pauseScreen() {
    cout << "\n按回车键继续...";
    string dummy;
    getline(cin, dummy);
}
