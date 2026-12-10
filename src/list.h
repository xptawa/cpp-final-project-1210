#pragma once
// 单链表模块：结点创建、插入、查找、删除、释放
// 负责人：成员A（sqjgoat）
// 注意：本模块必须手写实现，不依赖任何 STL 容器

#include <string>
#include "parcel.h"

// 创建新结点，返回结点指针；内存不足时返回 nullptr
Node* createNode(const Parcel& p);

// 尾插：把 p 追加到链表末尾（空表与非空表都要正确）
void appendNode(Node*& head, const Parcel& p);

// 返回链表结点个数
int listLength(Node* head);

// 按运单号查找，找到返回结点指针，否则返回 nullptr
Node* findNode(Node* head, const std::string& code);

// 查找运单号对应结点的前驱；若目标为头结点或不存在，返回 nullptr
Node* findPrev(Node* head, const std::string& code);

// 按取件码查找，用于取件功能
Node* findByPickCode(Node* head, const std::string& pickCode);

// 删除指定运单号的结点：需分别处理头结点、中间结点、尾结点
// 删除成功返回 true
bool deleteNode(Node*& head, const std::string& code);

// 释放整条链表并把 head 置空
void clearList(Node*& head);
