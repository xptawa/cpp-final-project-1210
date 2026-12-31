#include "feature.h"
#include "ui.h"       // validDate：parseDate 校验日期格式
#include <iostream>
#include <ctime>      // time / localtime / strftime

using namespace std;

// ============================================================
// 特色功能模块 —— 负责人：成员D（shziyexiao163）
// 规则定义见 docs/01-场景定义书.md 第 5 节
// ============================================================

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

// 返回今天的日期字符串，格式 YYYY-MM-DD
string todayString() {
    time_t now = time(nullptr);          // 取得当前时间的秒数
    struct tm* lt = localtime(&now);     // 转成本地时间结构
    char buf[16];                        // 存放日期字符串
    strftime(buf, sizeof(buf), "%Y-%m-%d", lt); // 格式化为 年-月-日
    return string(buf);                  // 转成 string 返回
}

// 把年月日换算成“从公元 1 年起的总天数”，用于两个日期相减
static long dateToSerial(int y, int m, int d) {
    long days = 0;                       // 累计天数
    for (int yy = 1; yy < y; ++yy) {     // 先累加之前每一整年的天数
        days += isLeapYear(yy) ? 366 : 365; // 闰年 366 天，平年 365 天
    }
    for (int mm = 1; mm < m; ++mm) {     // 再累加当年之前每一个整月
        days += daysInMonth(y, mm);      // 该月天数
    }
    days += d;                           // 最后加上当月第几天
    return days;                         // 返回总天数
}

// 把 "YYYY-MM-DD" 解析成年、月、日，格式不对返回 false
static bool parseDate(const string& s, int& y, int& m, int& d) {
    if (!validDate(s)) {                 // 先复用日期校验
        return false;
    }
    // validDate 已经保证每一位都是数字，直接用字符相减算数值
    y = (s[0] - '0') * 1000 + (s[1] - '0') * 100
      + (s[2] - '0') * 10 + (s[3] - '0'); // 前 4 位是年
    m = (s[5] - '0') * 10 + (s[6] - '0'); // 中间 2 位是月
    d = (s[8] - '0') * 10 + (s[9] - '0'); // 最后 2 位是日
    return true;                         // 解析成功
}

// 计算滞留天数：today - inDate，入库当天为 0；日期非法返回 -1
int stayDays(const string& inDate, const string& today) {
    int y1, m1, d1, y2, m2, d2;          // 存两个日期的年月日
    if (!parseDate(inDate, y1, m1, d1)) { // 入库日期非法
        return -1;
    }
    if (!parseDate(today, y2, m2, d2)) {  // 今天日期非法
        return -1;
    }
    return (int)(dateToSerial(y2, m2, d2) - dateToSerial(y1, m1, d1)); // 总天数相减
}

string genPickCode(Node* head, const string& phone, const string& date) {
    int seq = 1;                         // 当日序号从 01 开始
    for (Node* cur = head; cur != nullptr; cur = cur->next) { // 数一数当天已有多少件
        if (cur->data.inDate == date) {  // 入库日期是同一天
            ++seq;                       // 序号往后排
        }
    }
    for (int i = 0; i < 99; ++i) {       // 最多尝试 99 个序号
        if (seq > 99) {                  // 超过 99 无法生成
            break;
        }
        // 用字符串拼接出 6 位取件码：手机尾号 + 序号十位 + 序号个位
        string code = phone;             // 前 4 位是手机尾号
        code += (char)('0' + seq / 10);  // 第 5 位：序号的十位
        code += (char)('0' + seq % 10);  // 第 6 位：序号的个位
        bool used = false;               // 这个取件码是否已被占用
        for (Node* cur = head; cur != nullptr; cur = cur->next) { // 遍历链表查重
            if (cur->data.pickCode == code) { // 已存在相同的取件码
                used = true;             // 标记为已占用
                break;                   // 不用再往下找
            }
        }
        if (!used) {                     // 没被占用
            return code;                 // 返回取件码
        }
        ++seq;                           // 被占用了，序号加一继续试
    }
    return "";                           // 生成失败返回空字符串
}

void showOverdue(Node* head) {
    cout << "\n--- 超期预警（滞留 >= " << OVERDUE_DAYS << " 天）---" << endl;
    string today = todayString();        // 今天日期

    // 第一遍：找一找有没有超期包裹，并记下最大的滞留天数
    int upper = -1;
    for (Node* cur = head; cur != nullptr; cur = cur->next) { // 遍历整条链表
        if (cur->data.status == STATUS_WAITING) { // 只看待取包裹
            int d = stayDays(cur->data.inDate, today); // 滞留天数
            if (d >= OVERDUE_DAYS && d > upper) {  // 达到超期阈值且更大
                upper = d;
            }
        }
    }
    if (upper == -1) {                   // 一件超期的都没有
        cout << "当前没有超期包裹。" << endl;
        return;
    }

    printHeader();                       // 输出表头
    int total = 0;                       // 已打印的超期包裹数
    // 每一轮找出“不超过 upper 的最大滞留天数”，把这一批全部打印，再找下一批
    while (upper >= OVERDUE_DAYS) {
        int best = -1;
        for (Node* cur = head; cur != nullptr; cur = cur->next) { // 找这一轮的最大值
            if (cur->data.status == STATUS_WAITING) {
                int d = stayDays(cur->data.inDate, today);
                if (d >= OVERDUE_DAYS && d <= upper && d > best) {
                    best = d;
                }
            }
        }
        if (best == -1) {                // 已经没有更小的了
            break;
        }
        for (Node* cur = head; cur != nullptr; cur = cur->next) { // 打印滞留在 best 天的
            if (cur->data.status == STATUS_WAITING) {
                int d = stayDays(cur->data.inDate, today);
                if (d == best) {
                    printOne(cur->data); // 输出包裹信息
                    cout << "    滞留 " << d << " 天  "
                         << (d >= RETURN_DAYS ? "【建议退回】" : "【超期】") << endl;
                    ++total;
                }
            }
        }
        upper = best - 1;                // 下一轮只找更小的滞留天数
    }
    cout << "共 " << total << " 件超期包裹。" << endl;
}

string suggestShelf(Node* head) {
    string best = "";                    // 最合适的货架号
    int bestCount = SHELF_CAPACITY + 1;  // 当前最少的待取数（先设成比容量还大）
    for (char zone = 'A'; zone <= 'F'; ++zone) { // 遍历 6 个货架区
        for (int slot = 1; slot <= SHELF_CAPACITY; ++slot) { // 遍历每区 20 个格位
            // 用字符运算拼出货架号，例如 A-03
            string shelf = "";
            shelf += zone;                          // 区字母 A~F
            shelf += '-';                           // 连字符
            shelf += (char)('0' + slot / 10);       // 格号十位
            shelf += (char)('0' + slot % 10);       // 格号个位
            int count = 0;               // 这个货架上的待取包裹数
            for (Node* cur = head; cur != nullptr; cur = cur->next) { // 遍历链表统计
                if (cur->data.status == STATUS_WAITING && cur->data.shelf == shelf) {
                    ++count;             // 待取且属于该货架，计数加一
                }
            }
            if (count < SHELF_CAPACITY && count < bestCount) { // 未满且比当前最优更空
                bestCount = count;       // 更新最少占用数
                best = shelf;            // 更新最优货架
            }
        }
    }
    return best;                         // 返回最优货架（全满则为空字符串）
}

void showShelfUsage(Node* head) {
    cout << "\n--- 货架容量监控（每架 " << SHELF_CAPACITY << " 格）---" << endl;
    int nearFull = 0;                    // 接近满载的货架数
    int full = 0;                        // 已满的货架数
    for (char zone = 'A'; zone <= 'F'; ++zone) { // 遍历 6 个区
        for (int slot = 1; slot <= SHELF_CAPACITY; ++slot) { // 遍历 20 个格位
            // 用字符运算拼出货架号，例如 A-03
            string shelf = "";
            shelf += zone;
            shelf += '-';
            shelf += (char)('0' + slot / 10);
            shelf += (char)('0' + slot % 10);
            int count = 0;               // 该货架待取数
            for (Node* cur = head; cur != nullptr; cur = cur->next) { // 统计
                if (cur->data.status == STATUS_WAITING && cur->data.shelf == shelf) {
                    ++count;
                }
            }
            if (count == 0) {            // 空货架不打印，避免输出 120 行
                continue;
            }
            int percent = count * 100 / SHELF_CAPACITY; // 占用百分比
            cout << shelf << "：占用 " << count << "/" << SHELF_CAPACITY
                 << "（" << percent << "%）";
            if (count == SHELF_CAPACITY) { // 已满
                cout << " 【已满】";
                ++full;
            } else if (percent >= 80) {  // 接近满载
                cout << " 【接近满载】";
                ++nearFull;
            }
            cout << endl;
        }
    }
    if (nearFull == 0 && full == 0) {    // 没有需要预警的货架
        cout << "暂无货架预警。" << endl;
    } else {
        cout << "预警：已满 " << full << " 个，接近满载 " << nearFull << " 个。" << endl;
    }
}
