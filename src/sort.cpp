#include "sort.h"
#include <iostream>
#include <string>
#include <ctime>
#include <cstdio>
#include "ui.h"

namespace {

// 将 YYYY-MM-DD 转换为当天零点对应的 time_t。
// 如果日期格式不正确，返回 false。
bool parseDate(const std::string& dateText, std::time_t& result) {
    if (dateText.length() != 10 ||
        dateText[4] != '-' || dateText[7] != '-') {
        return false;
    }

    int year = 0;
    int month = 0;
    int day = 0;
    int consumed = 0;

    if (std::sscanf(dateText.c_str(), "%4d-%2d-%2d%n",
                    &year, &month, &day, &consumed) != 3 ||
        consumed != 10) {
        return false;
    }

    if (month < 1 || month > 12 || day < 1 || day > 31) {
        return false;
    }

    std::tm date = {};
    date.tm_year = year - 1900;
    date.tm_mon = month - 1;
    date.tm_mday = day;
    date.tm_hour = 0;
    date.tm_min = 0;
    date.tm_sec = 0;
    date.tm_isdst = -1;

    result = std::mktime(&date);
    if (result == static_cast<std::time_t>(-1)) {
        return false;
    }

    // mktime 可能自动修正不存在的日期，因此再检查一次。
    if (date.tm_year != year - 1900 ||
        date.tm_mon != month - 1 ||
        date.tm_mday != day) {
        return false;
    }

    return true;
}

// 计算包裹从入库日期到今天已经滞留的天数。
// 日期无效时返回 0。
int getStayDays(const std::string& inDate) {
    std::time_t parcelTime;
    if (!parseDate(inDate, parcelTime)) {
        return 0;
    }

    std::time_t now = std::time(NULL);
    std::tm* todayInfo = std::localtime(&now);
    if (todayInfo == NULL) {
        return 0;
    }

    std::tm today = *todayInfo;
    today.tm_hour = 0;
    today.tm_min = 0;
    today.tm_sec = 0;
    today.tm_isdst = -1;

    std::time_t todayTime = std::mktime(&today);
    if (todayTime == static_cast<std::time_t>(-1)) {
        return 0;
    }

    double seconds = std::difftime(todayTime, parcelTime);
    return static_cast<int>(seconds / 86400.0);
}

// 显示当前链表中的全部包裹。
void showSortedList(Node* head) {
    if (head == NULL) {
        std::cout << "暂无数据。" << std::endl;
        return;
    }

    printHeader();

    Node* p = head;
    while (p != NULL) {
        printOne(p->data);
        p = p->next;
    }
}

} // namespace

// 排序菜单
void sortMenu(Node*& head) {
    std::cout << "\n===== 包裹排序 =====" << std::endl;
    std::cout << "1. 按入库日期升序" << std::endl;
    std::cout << "2. 按货架号升序" << std::endl;
    std::cout << "3. 按滞留天数降序" << std::endl;
    std::cout << "0. 返回主菜单" << std::endl;

    int choice = inputInt("请选择排序方式（0-3）：", 0, 3);

    switch (choice) {
    case 1:
        sortByDate(head);
        break;
    case 2:
        sortByShelf(head);
        break;
    case 3:
        sortByStayDays(head);
        break;
    case 0:
        return;
    }
}

// 按入库日期升序：较早入库的包裹排在前面。
void sortByDate(Node* head) {
    if (head == NULL) {
        std::cout << "暂无数据。" << std::endl;
        return;
    }

    // 冒泡排序：只交换 data，不交换 next 指针。
    for (Node* end = NULL; end != head; ) {
        Node* p = head;
        Node* lastSwap = NULL;

        while (p->next != end) {
            if (p->data.inDate > p->next->data.inDate) {
                Parcel temp = p->data;
                p->data = p->next->data;
                p->next->data = temp;
                lastSwap = p->next;
            }
            p = p->next;
        }

        end = lastSwap;
        if (lastSwap == NULL) {
            break;
        }
    }

    std::cout << "已按入库日期升序排列。" << std::endl;
    showSortedList(head);
}

// 按货架号升序。
void sortByShelf(Node* head) {
    if (head == NULL) {
        std::cout << "暂无数据。" << std::endl;
        return;
    }

    for (Node* end = NULL; end != head; ) {
        Node* p = head;
        Node* lastSwap = NULL;

        while (p->next != end) {
            if (p->data.shelf > p->next->data.shelf) {
                Parcel temp = p->data;
                p->data = p->next->data;
                p->next->data = temp;
                lastSwap = p->next;
            }
            p = p->next;
        }

        end = lastSwap;
        if (lastSwap == NULL) {
            break;
        }
    }

    std::cout << "已按货架号升序排列。" << std::endl;
    showSortedList(head);
}

// 按滞留天数降序：滞留时间较长的包裹排在前面。
void sortByStayDays(Node* head) {
    if (head == NULL) {
        std::cout << "暂无数据。" << std::endl;
        return;
    }

    for (Node* end = NULL; end != head; ) {
        Node* p = head;
        Node* lastSwap = NULL;

        while (p->next != end) {
            int days1 = getStayDays(p->data.inDate);
            int days2 = getStayDays(p->next->data.inDate);

            if (days1 < days2) {
                Parcel temp = p->data;
                p->data = p->next->data;
                p->next->data = temp;
                lastSwap = p->next;
            }
            p = p->next;
        }

        end = lastSwap;
        if (lastSwap == NULL) {
            break;
        }
    }

    std::cout << "已按滞留天数降序排列。" << std::endl;
    showSortedList(head);
}
