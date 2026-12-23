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
//��һ���ύ 
void appendNode(Node*& head, const Parcel& p) {
    Node* newNode = createNode(p);
    if (newNode == nullptr) {
        return;
    }
    // ��������ͷָ��ֱ��ָ���½��
    if (head == nullptr) {
        head = newNode;
        return;
    }
    // �ҵ����һ�����
    Node* cur = head;
    while (cur->next != nullptr) {
        cur = cur->next;
    }
    cur->next = newNode;
}

// ���������������
int listLength(Node* head) {
    int cnt = 0;
    Node* cur = head;
    while (cur != nullptr) {
        cnt++;
        cur = cur->next;
    }
    return cnt;
}
//�ڶ����ύ 
