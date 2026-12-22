#include "list.h"
#include <new>   // std::bad_alloc，处理 new 内存分配失败

// ============================================================
// 单链表模块 —— 负责人：成员A（sqjgoat）
// 所有函数体必须手写，禁止使用 std::list / vector 等容器
// ============================================================

// 创建一个新结点，把一条包裹数据拷进结点，返回结点地址
Node* createNode(const Parcel& p) {
    try {                                // try 捕获内存分配失败异常
        Node* node = new Node;           // 堆上申请 Node 结点内存
        node->data = p;                  // 将传入的包裹拷贝进结点数据域
        node->next = nullptr;            // 新结点 next 置空，代表暂时没有后继
        return node;                     // 返回新建结点指针
    }
    catch (const std::bad_alloc&) {      // new 内存不足抛出 bad_alloc
        return nullptr;                  // 创建失败返回空指针
    }
}

void appendNode(Node*& head, const Parcel& p) {
    // TODO(成员A): 空表时 head 直接指向新结点
    //              非空表时遍历到尾结点，把新结点挂到 tail->next
    (void)head;
    (void)p;
}

int listLength(Node* head) {
    // TODO(成员A): 从头遍历计数
    (void)head;
    return 0;
}

Node* findNode(Node* head, const std::string& code) {
    // TODO(成员A): 遍历并比较 data.code，找到即返回
    (void)head;
    (void)code;
    return nullptr;
}

Node* findPrev(Node* head, const std::string& code) {
    // TODO(成员A): 目标若为头结点返回 nullptr；否则返回其前驱
    (void)head;
    (void)code;
    return nullptr;
}

Node* findByPickCode(Node* head, const std::string& pickCode) {
    // TODO(成员A): 遍历并比较 data.pickCode
    (void)head;
    (void)pickCode;
    return nullptr;
}

bool deleteNode(Node*& head, const std::string& code) {
    // TODO(成员A): 三种情况分别处理
    //   1) 删头结点：head = head->next
    //   2) 删中间/尾结点：prev->next = cur->next
    //   3) 找不到返回 false
    //   最后 delete cur，避免内存泄漏与野指针
    (void)head;
    (void)code;
    return false;
}

void clearList(Node*& head) {
    // TODO(成员A): 逐个 delete，最后 head 置 nullptr
    (void)head;
}
