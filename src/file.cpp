#include "file.h"
#include <iostream>

// ============================================================
// 文件模块 —— 负责人：成员B（myh-1026）
// 必须手写 ifstream / ofstream，禁止使用第三方库
// ============================================================

int loadFromFile(Node*& head, const std::string& path) {
    // TODO(成员B): 步骤提示
    //   1) ifstream 打开文件，失败返回 -1
    //   2) while (getline(in, line)) 逐行读，最后一行无换行符也不能丢
    //   3) 去掉行尾 '\r'，跳过空行与 '#' 注释行
    //   4) 按 '|' 拆成 8 个字段，字段数不对则跳过并记录行号
    //   5) 校验 status / phone / pickCode / inDate / shelf
    //   6) 运单号重复时保留第一条
    //   7) 用 appendNode 建表
    //   8) 输出「成功 N 条，跳过 M 条（第 x、y 行）」
    (void)head;
    (void)path;
    return -1;
}

bool saveToFile(Node* head, const std::string& path) {
    // TODO(成员B): ofstream 覆盖写入，按链表顺序逐行输出 8 个字段
    //              字段间用 '|'，行末 '\n'；打开失败返回 false
    (void)head;
    (void)path;
    return false;
}

bool appendLog(const std::string& action) {
    // TODO(成员B): 以追加模式打开 data/operation.log，写入 [时间] 操作内容
    (void)action;
    return false;
}
