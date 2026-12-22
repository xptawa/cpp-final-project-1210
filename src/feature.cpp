#include "feature.h"
#include <iostream>

using namespace std;

// ============================================================
// 特色功能模块 —— 负责人：成员D（shziyexiao163）
// 规则定义见 docs/01-场景定义书.md 第 5 节
// ============================================================

namespace {
void todo(const char* name) {
    cout << "【待实现】" << name << " 功能尚未完成。" << endl;
}
}

bool isLeapYear(int year) {
    // 闰年规则：能被 4 整除但不能被 100 整除，或者能被 400 整除
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int year, int month) {
    if (month == 2) {                    // 2 月特殊处理
        return isLeapYear(year) ? 29 : 28; // 闰年 29 天，平年 28 天
    }
    if (month == 4 || month == 6 || month == 9 || month == 11) { // 小月
        return 30;                       // 4、6、9、11 月 30 天
    }
    return 31;                           // 其余月份 31 天
}

int stayDays(const string& inDate, const string& today) {
    // TODO: 解析两个 YYYY-MM-DD，转成「距离某固定日期的天数」后相减
    //       建议写一个 dateToSerial(y, m, d) 辅助函数
    //       格式非法返回 -1
    (void)inDate;
    (void)today;
    return -1;
}

string genPickCode(Node* head, const string& phone, const string& date) {
    // TODO: 前 4 位取 phone；后 2 位从 01 递增，
    //       用 findByPickCode 检查是否已被占用，直到唯一
    (void)head;
    (void)phone;
    (void)date;
    return "";
}

void showOverdue(Node* head) {
    // TODO: 遍历，取 status == 0 且 stayDays >= OVERDUE_DAYS 的包裹
    //       按滞留天数降序输出，标注「超期」或「建议退回」
    //       列表为空时输出「当前没有超期包裹」
    (void)head;
    todo("超期预警");
}

string suggestShelf(Node* head) {
    // TODO: 统计每个货架的待取数，选未满载中数量最少的；并列取字母序最小
    (void)head;
    return "";
}

void showShelfUsage(Node* head) {
    // TODO: 输出每个货架的占用数与占用率；>= 80% 标「接近满载」，= 100% 标「已满」
    (void)head;
    todo("货架容量监控");
}
