#include <iostream>
#include <string>

#include "parcel.h"
#include "list.h"
#include "file.h"
#include "business.h"
#include "query.h"
#include "sort.h"
#include "stat.h"
#include "feature.h"
#include "ui.h"

// ============================================================
// 主程序 —— 只负责调度，具体功能都在各自模块的函数里
// 维护：组长（xptawa）
// ============================================================

int main() {
    initConsole();

    Node* head = nullptr;   // 单链表头指针，整个系统只有这一份数据

    // ---------- 启动时加载数据（对应要求 1.1：用户选择文件） ----------
    std::cout << "请输入数据文件路径（直接回车使用默认 data/parcels.txt）：";
    std::string path;
    std::getline(std::cin, path);
    if (path.empty()) {
        path = "data/parcels.txt";
    }

    int count = loadFromFile(head, path);
    if (count < 0) {
        std::cout << "文件打开失败，将以空表启动。" << std::endl;
    } else {
        std::cout << "加载完成：共 " << count << " 条记录。" << std::endl;
    }

    // ---------- 主循环：反复操作直至退出（对应要求 2.1） ----------
    int choice = -1;
    while (choice != 0) {
        showMenu();
        choice = inputInt("请输入选项(0-12)：", 0, 12);

        switch (choice) {
        case 1: {
            std::string newPath = inputLine("请输入数据文件路径：");
            clearList(head);            // 重新加载前先释放旧链表，避免内存泄漏
            count = loadFromFile(head, newPath);
            if (count < 0) {
                std::cout << "文件打开失败，当前为空表。" << std::endl;
            } else {
                path = newPath;
                std::cout << "加载完成：共 " << count << " 条记录。" << std::endl;
            }
            break;
        }
        case 2:
            if (saveToFile(head, path)) {
                std::cout << "已保存 " << listLength(head) << " 条记录到 " << path << std::endl;
            } else {
                std::cout << "保存失败：无法写入文件。" << std::endl;
            }
            break;
        case 3:  addParcel(head);      break;
        case 4:  pickupParcel(head);   break;
        case 5:  returnParcel(head);   break;
        case 6:  queryMenu(head);      break;
        case 7:  modifyParcel(head);   break;
        case 8:  removeParcel(head);   break;
        case 9:  sortMenu(head);       break;
        case 10: statMenu(head);       break;
        case 11: showOverdue(head);    break;
        case 12: showShelfUsage(head); break;
        case 0:                        break;
        default:
            std::cout << "无效选项，请重新输入。" << std::endl;
            break;
        }

        if (choice != 0) {
            pauseScreen();
        }
    }

    // ---------- 退出前自动保存并释放内存（对应要求 1.2） ----------
    if (saveToFile(head, path)) {
        std::cout << "退出前已保存 " << listLength(head) << " 条记录到 " << path << std::endl;
    } else {
        std::cout << "警告：退出前保存失败，请检查文件路径与权限。" << std::endl;
    }
    clearList(head);

    std::cout << "感谢使用，再见！" << std::endl;
    return 0;
}
