#include "ui.h"
#include <iostream>
#include <string>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#endif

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
    std::cout << "\n";
    std::cout << "================================================\n";
    std::cout << "       校园快递驿站包裹管理系统  v1.0\n";
    std::cout << "------------------------------------------------\n";
    std::cout << "   1. 加载数据文件      2. 保存数据文件\n";
    std::cout << "   3. 包裹入库          4. 包裹取件\n";
    std::cout << "   5. 包裹退件          6. 查询包裹\n";
    std::cout << "   7. 修改信息          8. 删除记录\n";
    std::cout << "   9. 排序             10. 统计报表\n";
    std::cout << "  11. 超期预警         12. 货架容量监控\n";
    std::cout << "   0. 退出系统\n";
    std::cout << "================================================\n";
}

int inputInt(const std::string& prompt, int lo, int hi) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return lo;  // 输入流结束，按最小值返回，避免死循环
        }

        // 去掉首尾空白
        std::string::size_type begin = line.find_first_not_of(" \t\r\n");
        if (begin == std::string::npos) {
            std::cout << "输入不能为空，请重新输入。" << std::endl;
            continue;
        }
        std::string::size_type end = line.find_last_not_of(" \t\r\n");
        line = line.substr(begin, end - begin + 1);

        bool digitsOnly = true;
        for (std::string::size_type i = 0; i < line.size(); ++i) {
            char c = line[i];
            if (i == 0 && c == '-') continue;
            if (c < '0' || c > '9') { digitsOnly = false; break; }
        }
        if (!digitsOnly) {
            std::cout << "请输入数字。" << std::endl;
            continue;
        }

        int value = std::atoi(line.c_str());
        if (value < lo || value > hi) {
            std::cout << "超出范围，请输入 " << lo << " 到 " << hi << " 之间的数。" << std::endl;
            continue;
        }
        return value;
    }
}

std::string inputLine(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return "";
        }
        std::string::size_type begin = line.find_first_not_of(" \t\r\n");
        if (begin == std::string::npos) {
            std::cout << "输入不能为空，请重新输入。" << std::endl;
            continue;
        }
        std::string::size_type end = line.find_last_not_of(" \t\r\n");
        return line.substr(begin, end - begin + 1);
    }
}

bool validDate(const std::string& s) {
    // TODO(成员D): 校验长度为 10、分隔符为 '-'、年月日范围合法（含闰年）
    (void)s;
    return false;
}

bool validShelf(const std::string& s) {
    // TODO(成员D): 形如 A-01 ~ F-20，字母在 A-F，后两位在 01-20
    (void)s;
    return false;
}

bool validPhone(const std::string& s) {
    // TODO(成员D): 恰好 4 位且全为数字
    (void)s;
    return false;
}

void printHeader() {
    std::cout << "运单号 | 收件人 | 手机 | 快递公司 | 货架 | 入库日期 | 状态 | 取件码\n";
    std::cout << "--------------------------------------------------------------------\n";
}

void printOne(const Parcel& p) {
    // TODO(成员D): 建议用 <iomanip> 的 setw 做列对齐，并按状态显示中文
    std::cout << p.code << " | " << p.receiver << " | " << p.phone << " | "
              << p.carrier << " | " << p.shelf << " | " << p.inDate << " | "
              << p.status << " | " << p.pickCode << "\n";
}

void pauseScreen() {
    std::cout << "\n按回车键继续...";
    std::string dummy;
    std::getline(std::cin, dummy);
}
