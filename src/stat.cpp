#include "stat.h"
#include <iostream>

// ============================================================
// 统计模块 —— 负责人：成员C（xptawa）
// 各项统计的计数之和必须等于链表总长度
// ============================================================

namespace {
void todo(const char* name) {
    std::cout << "【待实现】" << name << " 功能尚未完成。" << std::endl;
}
}

void statMenu(Node* head) {
    (void)head;
    todo("统计菜单");
}

void countByStatus(Node* head) {
    // TODO: 分别统计状态 0/1/2 的数量，并算出占比
    (void)head;
    todo("按状态统计");
}

void countByCarrier(Node* head) {
    // TODO: 六家快递公司分别计数（可用 std::map 或平行数组，
    //       注意 map 只是计数的辅助，核心数据仍在链表里）
    (void)head;
    todo("按快递公司统计");
}

void countByShelf(Node* head) {
    // TODO: 按货架号统计待取数量与占用率（占用率 = 待取数 / SHELF_CAPACITY）
    (void)head;
    todo("按货架统计");
}

void avgStayDays(Node* head) {
    // TODO: 只统计待取包裹，累加 stayDays 后取平均；分母为 0 时要提示
    (void)head;
    todo("平均滞留天数");
}

void statByDateRange(Node* head) {
    // TODO: 输入起止日期，统计区间内入库数量
    (void)head;
    todo("按日期区间统计");
}
