#include "sort.h"
#include <iostream>

// ============================================================
// 排序模块 —— 负责人：成员C（xptawa）
// 约定：交换数据域，不重接指针（理由见 docs/03-功能模块图.md 4.5）
// 排序后元素个数必须不变，且链表结构完好
// ============================================================

namespace {
void todo(const char* name) {
    std::cout << "【待实现】" << name << " 功能尚未完成。" << std::endl;
}
}

void sortMenu(Node*& head) {
    (void)head;
    todo("排序菜单");
}

void sortByDate(Node* head) {
    // TODO: 冒泡排序，比较 data.inDate（YYYY-MM-DD 可直接按字典序比较）
    //       交换的是 Node 的 data，不是结点本身
    (void)head;
    todo("按入库日期排序");
}

void sortByShelf(Node* head) {
    // TODO: 冒泡排序，比较 data.shelf
    (void)head;
    todo("按货架号排序");
}

void sortByStayDays(Node* head) {
    // TODO: 冒泡排序，比较 stayDays(data.inDate, 今天)，降序
    (void)head;
    todo("按滞留天数排序");
}
