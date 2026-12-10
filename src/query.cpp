#include "query.h"
#include <iostream>

// ============================================================
// 查询模块 —— 负责人：成员C（xptawa）
// 所有查询无结果时必须输出「未找到符合条件的包裹」
// ============================================================

namespace {
void todo(const char* name) {
    std::cout << "【待实现】" << name << " 功能尚未完成。" << std::endl;
}
}

void queryMenu(Node* head) {
    (void)head;
    todo("查询菜单");
}

void queryByCode(Node* head) {
    // TODO: 精确比较 data.code
    (void)head;
    todo("按运单号查询");
}

void queryByReceiver(Node* head) {
    // TODO: 子串匹配 data.receiver.find(keyword) != npos
    (void)head;
    todo("按收件人查询");
}

void queryByPhone(Node* head) {
    // TODO: 比较 data.phone
    (void)head;
    todo("按手机尾号查询");
}

void queryByShelf(Node* head) {
    // TODO: 比较 data.shelf
    (void)head;
    todo("按货架号查询");
}

void queryByStatus(Node* head) {
    // TODO: 比较 data.status
    (void)head;
    todo("按状态查询");
}

void queryAll(Node* head) {
    // TODO: 遍历输出全部，空表提示「暂无数据」
    (void)head;
    todo("显示全部");
}
