#include "stat.h"
#include <iostream>
#include <iomanip>
#include <map>
#include <string>
#include <ctime>
#include <cstdio>
#include "ui.h"

namespace {

// 解析 YYYY-MM-DD 日期；格式或日期本身不合法时返回 false。
// 功能：解析 YYYY-MM-DD 格式的日期，并检查日期本身是否合法。
// 参数：text，待解析的日期字符串；result，用于接收转换后的时间值。
// 返回值：日期格式正确且转换成功时返回 true，否则返回 false。
bool parseDate(const std::string& text, std::time_t& result) {
    if (text.length() != 10 || text[4] != '-' || text[7] != '-') return false;

    int year = 0, month = 0, day = 0, consumed = 0;
    if (std::sscanf(text.c_str(), "%4d-%2d-%2d%n",
                    &year, &month, &day, &consumed) != 3 ||
        consumed != 10 || month < 1 || month > 12 || day < 1 || day > 31) {
        return false;
    }

    std::tm value = {};
    value.tm_year = year - 1900;
    value.tm_mon = month - 1;
    value.tm_mday = day;
    value.tm_isdst = -1;

    result = std::mktime(&value);
    if (result == static_cast<std::time_t>(-1)) return false;

    // mktime 会自动修正非法日期，因此检查转换后的年月日。
    return value.tm_year == year - 1900 &&
           value.tm_mon == month - 1 &&
           value.tm_mday == day;
}

// 计算入库日至今天的整天数。
// 功能：计算从包裹入库日期到今天经过的整天数。
// 参数：inDate，包裹的入库日期；days，用于接收计算得到的滞留天数。
// 返回值：日期有效且计算成功时返回 true，否则返回 false。
bool calculateStayDays(const std::string& inDate, int& days) {
    std::time_t inTime;
    if (!parseDate(inDate, inTime)) return false;

    std::time_t now = std::time(NULL);
    std::tm* nowInfo = std::localtime(&now);
    if (nowInfo == NULL) return false;

    std::tm today = *nowInfo;
    today.tm_hour = 0;
    today.tm_min = 0;
    today.tm_sec = 0;
    today.tm_isdst = -1;

    std::time_t todayTime = std::mktime(&today);
    if (todayTime == static_cast<std::time_t>(-1)) return false;

    days = static_cast<int>(std::difftime(todayTime, inTime) / 86400.0);
    return true;
}

// 功能：检查包裹链表是否为空；为空时输出提示信息。
// 参数：head，包裹单链表的头指针。
// 返回值：链表为空时返回 true，否则返回 false。
bool checkEmpty(Node* head) {
    if (head == NULL) {
        std::cout << "暂无数据。" << std::endl;
        return true;
    }
    return false;
}

} // namespace

// 统计菜单
// 功能：显示统计报表菜单，并根据用户选择调用相应统计函数。
// 参数：head，包裹单链表的头指针。
// 返回值：无。
void statMenu(Node* head) {
    std::cout << "\n===== 统计报表 =====" << std::endl;
    std::cout << "1. 按包裹状态统计" << std::endl;
    std::cout << "2. 按快递公司统计" << std::endl;
    std::cout << "3. 按货架统计（含占用率）" << std::endl;
    std::cout << "4. 统计待取包裹平均滞留天数" << std::endl;
    std::cout << "5. 按日期区间统计入库量" << std::endl;
    std::cout << "0. 返回主菜单" << std::endl;

    int choice = inputInt("请选择统计方式（0-5）：", 0, 5);
    switch (choice) {
    case 1: countByStatus(head); break;
    case 2: countByCarrier(head); break;
    case 3: countByShelf(head); break;
    case 4: avgStayDays(head); break;
    case 5: statByDateRange(head); break;
    case 0: return;
    }
}

// 按状态统计数量和占比。
// 功能：统计待取、已取、已退回及其他状态的包裹数量和占比。
// 参数：head，包裹单链表的头指针。
// 返回值：无。
void countByStatus(Node* head) {
    if (checkEmpty(head)) return;

    int waiting = 0, picked = 0, returned = 0, other = 0, total = 0;
    for (Node* p = head; p != NULL; p = p->next) {
        total++;
        if (p->data.status == STATUS_WAITING) waiting++;
        else if (p->data.status == STATUS_PICKED) picked++;
        else if (p->data.status == STATUS_RETURNED) returned++;
        else other++;
    }

    std::cout << "\n===== 包裹状态统计 =====" << std::endl;
    std::cout << "包裹总数：" << total << std::endl;
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "待取件：" << waiting << " 件，占比 "
              << waiting * 100.0 / total << "%" << std::endl;
    std::cout << "已取件：" << picked << " 件，占比 "
              << picked * 100.0 / total << "%" << std::endl;
    std::cout << "已退回：" << returned << " 件，占比 "
              << returned * 100.0 / total << "%" << std::endl;
    if (other > 0) {
        std::cout << "其他/异常状态：" << other << " 件，占比 "
                  << other * 100.0 / total << "%" << std::endl;
    }
    std::cout << "各状态数量合计：" << waiting + picked + returned + other
              << std::endl;
}

// 按链表中实际出现的快递公司名称统计，不把公司名称写死。
// 功能：按照包裹记录中的快递公司名称统计各公司的包裹数量和占比。
// 参数：head，包裹单链表的头指针。
// 返回值：无。
void countByCarrier(Node* head) {
    if (checkEmpty(head)) return;

    std::map<std::string, int> counts;
    for (Node* p = head; p != NULL; p = p->next) {
        std::string name = p->data.carrier;
        if (name.empty()) name = "未填写";
        counts[name]++;
    }

    int total = 0;
    for (std::map<std::string, int>::const_iterator it = counts.begin();
         it != counts.end(); ++it) {
        total += it->second;
    }

    std::cout << "\n===== 快递公司统计 =====" << std::endl;
    std::cout << "包裹总数：" << total << std::endl;
    std::cout << std::fixed << std::setprecision(1);
    for (std::map<std::string, int>::const_iterator it = counts.begin();
         it != counts.end(); ++it) {
        std::cout << it->first << "：" << it->second << " 件，占比 "
                  << it->second * 100.0 / total << "%" << std::endl;
    }
}

// 按货架统计待取包裹数量和占用率。
// 功能：统计各货架上待取包裹的数量，并根据货架容量计算占用率。
// 参数：head，包裹单链表的头指针。
// 返回值：无。
void countByShelf(Node* head) {
    if (checkEmpty(head)) return;

    std::map<std::string, int> counts;
    int totalWaiting = 0;
    for (Node* p = head; p != NULL; p = p->next) {
        if (p->data.status == STATUS_WAITING) {
            std::string shelf = p->data.shelf;
            if (shelf.empty()) shelf = "未分配";
            counts[shelf]++;
            totalWaiting++;
        }
    }

    std::cout << "\n===== 货架占用统计 =====" << std::endl;
    std::cout << "待取包裹总数：" << totalWaiting << std::endl;
    if (counts.empty()) {
        std::cout << "当前没有待取包裹。" << std::endl;
        return;
    }

    std::cout << std::fixed << std::setprecision(1);
    for (std::map<std::string, int>::const_iterator it = counts.begin();
         it != counts.end(); ++it) {
        std::cout << "货架 " << it->first << "：待取 " << it->second
                  << " 件，占用率 "
                  << it->second * 100.0 / SHELF_CAPACITY << "%";
        if (it->second > SHELF_CAPACITY) {
            std::cout << "（超过设定容量，请检查数据）";
        }
        std::cout << std::endl;
    }
}

// 只计算状态为待取的包裹。
// 功能：计算所有日期有效的待取包裹的平均滞留天数。
// 参数：head，包裹单链表的头指针。
// 返回值：无。
void avgStayDays(Node* head) {
    if (checkEmpty(head)) return;

    int totalDays = 0, validCount = 0, invalidCount = 0;
    for (Node* p = head; p != NULL; p = p->next) {
        if (p->data.status == STATUS_WAITING) {
            int days = 0;
            if (calculateStayDays(p->data.inDate, days)) {
                totalDays += days;
                validCount++;
            } else {
                invalidCount++;
            }
        }
    }

    std::cout << "\n===== 待取包裹平均滞留天数 =====" << std::endl;
    if (validCount == 0) {
        std::cout << "没有可用于计算的待取包裹（可能没有待取包裹，或入库日期无效）。"
                  << std::endl;
        return;
    }

    std::cout << "参与统计的待取包裹数：" << validCount << std::endl;
    std::cout << std::fixed << std::setprecision(1);
    std::cout << "平均滞留天数："
              << static_cast<double>(totalDays) / validCount << " 天" << std::endl;
    if (invalidCount > 0) {
        std::cout << "另有 " << invalidCount
                  << " 件待取包裹的入库日期无效，未计入平均值。" << std::endl;
    }
}

// 按日期区间统计入库量，开始和结束日期均包含在内。
// 功能：根据用户输入的起止日期，统计该日期区间内的包裹入库数量。
// 参数：head，包裹单链表的头指针。
// 返回值：无。
void statByDateRange(Node* head) {
    if (checkEmpty(head)) return;

    std::cout << "\n===== 按日期区间统计入库量 =====" << std::endl;
    std::string startDate = inputLine("请输入开始日期（YYYY-MM-DD）：");
    while (!validDate(startDate)) {
        std::cout << "日期格式或日期不正确，请重新输入。" << std::endl;
        startDate = inputLine("请输入开始日期（YYYY-MM-DD）：");
    }

    std::string endDate = inputLine("请输入结束日期（YYYY-MM-DD）：");
    while (!validDate(endDate)) {
        std::cout << "日期格式或日期不正确，请重新输入。" << std::endl;
        endDate = inputLine("请输入结束日期（YYYY-MM-DD）：");
    }

    // 固定 YYYY-MM-DD 格式可以直接按字符串顺序比较。
    if (startDate > endDate) {
        std::cout << "开始日期不能晚于结束日期，本次统计取消。" << std::endl;
        return;
    }

    int count = 0, invalidCount = 0;
    for (Node* p = head; p != NULL; p = p->next) {
        const std::string& date = p->data.inDate;
        if (!validDate(date)) invalidCount++;
        else if (date >= startDate && date <= endDate) count++;
    }

    std::cout << "\n统计区间：" << startDate << " 至 " << endDate << std::endl;
    std::cout << "区间内入库包裹数量：" << count << " 件" << std::endl;
    if (invalidCount > 0) {
        std::cout << "另有 " << invalidCount
                  << " 件包裹的入库日期无效，无法判断是否属于该区间。"
                  << std::endl;
    }
}
