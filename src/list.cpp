#include "list.h"
#include <new>   // std::bad_alloc£¬´¦ÀínewÄÚ´æ·ÖÅäÊ§°Ü

// ´´½¨Ò»¸öĞÂ½áµã£¬°ÑÒ»Ìõ°ü¹üÊı¾İ¿½½ø½áµã£¬·µ»Ø½áµãµØÖ·
Node* createNode(const Parcel& p) {
    try {                                // try²¶»ñÄÚ´æ·ÖÅäÊ§°ÜÒì³£
        Node* node = new Node;           // ¶ÑÉÏÉêÇëNode½áµãÄÚ´æ
        node->data = p;                  // ½«´«ÈëµÄ°ü¹ü¿½±´½ø½áµãÊı¾İÓò
        node->next = nullptr;            // ĞÂ½áµãnextÖÃ¿Õ£¬´ú±íÔİÊ±Ã»ÓĞºó¼Ì
        return node;                     // ·µ»ØĞÂ½¨½áµãÖ¸Õë
    }
    catch (const std::bad_alloc&) {      // newÄÚ´æ²»×ãÅ×³öbad_alloc
        return nullptr;                  // ´´½¨Ê§°Ü·µ»Ø¿ÕÖ¸Õë
    }
}

// ¡¾µÚ1´ÎÌá½»µ½´Ë½áÊø£¡¡¿
Node* createNode(const Parcel& p) {
    // TODO(æˆå‘˜A): new ä¸€ä¸ª Nodeï¼ŒæŠŠ p æ‹·è¿› dataï¼Œnext ç½® nullptr
    //              è‹¥ new æŠ› bad_alloc éœ€å¤„ç†
    (void)p;
    return nullptr;
}

void appendNode(Node*& head, const Parcel& p) {
    // TODO(æˆå‘˜A): ç©ºè¡¨æ—¶ head ç›´æ¥æŒ‡å‘æ–°ç»“ç‚¹
    //              éç©ºè¡¨æ—¶éå†åˆ°å°¾ç»“ç‚¹ï¼ŒæŠŠæ–°ç»“ç‚¹æŒ‚åˆ° tail->next
    (void)head;
    (void)p;
}

int listLength(Node* head) {
    // TODO(æˆå‘˜A): ä»å¤´éå†è®¡æ•°
    (void)head;
    return 0;
}

Node* findNode(Node* head, const std::string& code) {
    // TODO(æˆå‘˜A): éå†å¹¶æ¯”è¾ƒ data.codeï¼Œæ‰¾åˆ°å³è¿”å›
    (void)head;
    (void)code;
    return nullptr;
}

Node* findPrev(Node* head, const std::string& code) {
    // TODO(æˆå‘˜A): ç›®æ ‡è‹¥ä¸ºå¤´ç»“ç‚¹è¿”å› nullptrï¼›å¦åˆ™è¿”å›å…¶å‰é©±
    (void)head;
    (void)code;
    return nullptr;
}

Node* findByPickCode(Node* head, const std::string& pickCode) {
    // TODO(æˆå‘˜A): éå†å¹¶æ¯”è¾ƒ data.pickCode
    (void)head;
    (void)pickCode;
    return nullptr;
}

bool deleteNode(Node*& head, const std::string& code) {
    // TODO(æˆå‘˜A): ä¸‰ç§æƒ…å†µåˆ†åˆ«å¤„ç†
    //   1) åˆ å¤´ç»“ç‚¹ï¼šhead = head->next
    //   2) åˆ ä¸­é—´/å°¾ç»“ç‚¹ï¼šprev->next = cur->next
    //   3) æ‰¾ä¸åˆ°è¿”å› false
    //   æœ€å delete curï¼Œé¿å…å†…å­˜æ³„æ¼ä¸é‡æŒ‡é’ˆ
    (void)head;
    (void)code;
    return false;
}

void clearList(Node*& head) {
    // TODO(æˆå‘˜A): é€ä¸ª deleteï¼Œæœ€å head ç½® nullptr
    (void)head;
}
