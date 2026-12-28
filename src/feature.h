#pragma once
// 特色功能模块：超期预警、货架容量监控、取件码生成
// 负责人：成员D（shziyexiao163）

#include <string>
#include "parcel.h"

// 返回今天的日期字符串 YYYY-MM-DD（供滞留天数计算与入库日期使用）
std::string todayString();

// 判断是否闰年
bool isLeapYear(int year);

// 返回指定年月的天数（用于日期合法性校验）
int daysInMonth(int year, int month);

// 计算滞留天数：today - inDate，单位天，入库当天为 0
// 日期格式非法时返回 -1
int stayDays(const std::string& inDate, const std::string& today);

// 生成 6 位唯一取件码：前 4 位手机尾号 + 后 2 位当日序号
// 冲突时序号递增，直到全局唯一
std::string genPickCode(Node* head, const std::string& phone, const std::string& date);

// 超期预警：列出待取且滞留 >= OVERDUE_DAYS 的包裹，按滞留天数降序
void showOverdue(Node* head);

// 推荐货架：在所有未满载的货架中选待取数最少的一个
// 返回货架号（如 "A-03"）；全部满载时返回空字符串
std::string suggestShelf(Node* head);

// 货架容量监控：显示每个货架的占用数与占用率，>=80% 预警
void showShelfUsage(Node* head);
