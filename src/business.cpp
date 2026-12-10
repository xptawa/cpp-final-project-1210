#include "business.h"
#include <iostream>

// ============================================================
// 业务模块 —— 负责人：成员B（myh-1026）+ 成员D（shziyexiao163）
// ============================================================

namespace {
// 统一的「尚未实现」提示，实现完成后删除对应调用
void todo(const char* name) {
    std::cout << "【待实现】" << name << " 功能尚未完成。" << std::endl;
}
}

bool addParcel(Node*& head) {
    // TODO: 录入字段 → 校验格式 → findNode 查重 → suggestShelf 分配货架
    //       → genPickCode 生成取件码 → appendNode 入链表 → appendLog
    (void)head;
    todo("包裹入库");
    return false;
}

bool removeParcel(Node*& head) {
    // TODO: inputLine 读运单号 → deleteNode → 成功/未找到提示
    (void)head;
    todo("删除记录");
    return false;
}

bool modifyParcel(Node*& head) {
    // TODO: findNode 定位 → 选择要改的字段 → 校验新值 → 写回
    (void)head;
    todo("修改信息");
    return false;
}

bool pickupParcel(Node*& head) {
    // TODO: findByPickCode 定位 → 判断状态 → 改为已取
    //       连续输错 3 次则结束本次操作
    (void)head;
    todo("包裹取件");
    return false;
}

bool returnParcel(Node*& head) {
    // TODO: findNode 定位 → 已退回的不能重复退件 → 状态改为退回
    (void)head;
    todo("包裹退件");
    return false;
}
