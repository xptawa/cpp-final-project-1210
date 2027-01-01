#include "query.h"
#include <iostream>
#include "list.h"
#include "ui.h"

namespace {
// 功能：输出未找到符合查询条件的包裹时的提示信息。
// 参数：无。
// 返回值：无。
void printNoResult() {
    std::cout << "未找到符合条件的包裹。" << std::endl;
}

}

// 查询菜单
// 功能：显示包裹查询菜单，并根据用户选择调用对应查询函数。
// 参数：head，包裹单链表的头指针。
// 返回值：无。
void queryMenu(Node* head) {
    std::cout << "\n===== 包裹查询 =====" << std::endl;
    std::cout << "1. 按运单号查询" << std::endl;
    std::cout << "2. 按收件人查询" << std::endl;
    std::cout << "3. 按手机尾号查询" << std::endl;
    std::cout << "4. 按货架号查询" << std::endl;
    std::cout << "5. 按状态查询" << std::endl;
    std::cout << "6. 显示全部包裹" << std::endl;
    std::cout << "0. 返回主菜单" << std::endl;

    int choice = inputInt("请选择查询方式（0-6）：", 0, 6);

    switch (choice) {
    case 1: queryByCode(head); break;
    case 2: queryByReceiver(head); break;
    case 3: queryByPhone(head); break;
    case 4: queryByShelf(head); break;
    case 5: queryByStatus(head); break;
    case 6: queryAll(head); break;
    case 0: return;
    }
}

// 按运单号精确查询
// 功能：根据用户输入的运单号精确查询包裹并显示结果。
// 参数：head，包裹单链表的头指针。
// 返回值：无。
void queryByCode(Node* head) {
    std::string code = inputLine("请输入运单号：");
    Node* p = findNode(head, code);

    if (p == nullptr) {
        printNoResult();
        return;
    }

    printHeader();
    printOne(p->data);
}

// 按收件人关键词查询
// 功能：根据收件人姓名或关键词进行子串匹配，并显示所有符合条件的包裹。
// 参数：head，包裹单链表的头指针。
// 返回值：无。
void queryByReceiver(Node* head) {
    std::string keyword = inputLine("请输入收件人姓名或关键词：");
    Node* p = head;
    bool found = false;

    while (p != nullptr) {
        if (p->data.receiver.find(keyword) != std::string::npos) {
            if (!found) {
                printHeader();
                found = true;
            }
            printOne(p->data);
        }
        p = p->next;
    }

    if (!found) printNoResult();
}

// 按手机尾号查询（输入几位就匹配几位）
// 功能：根据用户输入的手机尾号进行后缀匹配，并显示符合条件的包裹。
// 参数：head，包裹单链表的头指针。
// 返回值：无。
void queryByPhone(Node* head) {
    std::string suffix = inputLine("请输入手机尾号：");
    Node* p = head;
    bool found = false;

    while (p != nullptr) {
        const std::string& phone = p->data.phone;

        if (phone.length() >= suffix.length() &&
            phone.substr(phone.length() - suffix.length()) == suffix) {
            if (!found) {
                printHeader();
                found = true;
            }
            printOne(p->data);
        }
        p = p->next;
    }

    if (!found) printNoResult();
}

// 按货架号精确查询
// 功能：根据货架号精确查询并显示该货架上的包裹。
// 参数：head，包裹单链表的头指针。
// 返回值：无。
void queryByShelf(Node* head) {
    std::string shelf = inputLine("请输入货架号：");
    Node* p = head;
    bool found = false;

    while (p != nullptr) {
        if (p->data.shelf == shelf) {
            if (!found) {
                printHeader();
                found = true;
            }
            printOne(p->data);
        }
        p = p->next;
    }

    if (!found) printNoResult();
}

// 按状态查询：0待取，1已取，2已退回
// 功能：根据用户选择的包裹状态查询并显示符合条件的包裹。
// 参数：head，包裹单链表的头指针。
// 返回值：无。
void queryByStatus(Node* head) {
    std::cout << "0. 待取件" << std::endl;
    std::cout << "1. 已取件" << std::endl;
    std::cout << "2. 已退回" << std::endl;

    int status = inputInt("请选择包裹状态（0-2）：", 0, 2);
    Node* p = head;
    bool found = false;

    while (p != nullptr) {
        if (p->data.status == status) {
            if (!found) {
                printHeader();
                found = true;
            }
            printOne(p->data);
        }
        p = p->next;
    }

    if (!found) printNoResult();
}

// 显示全部包裹
// 功能：遍历并显示链表中的全部包裹；链表为空时输出提示。
// 参数：head，包裹单链表的头指针。
// 返回值：无。
void queryAll(Node* head) {
    if (head == nullptr) {
        std::cout << "暂无数据。" << std::endl;
        return;
    }

    printHeader();
    Node* p = head;

    while (p != nullptr) {
        printOne(p->data);
        p = p->next;
    }
}
