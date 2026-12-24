#include "list.h"
#include <new>   // std::bad_allocï¼Œå¤„ç† new å†…å­˜åˆ†é…å¤±è´¥

// ============================================================
// å•é“¾è¡¨æ¨¡å— â€”â€” è´Ÿè´£äººï¼šæˆå‘˜Aï¼ˆsqjgoatï¼‰
// æ‰€æœ‰å‡½æ•°ä½“å¿…é¡»æ‰‹å†™ï¼Œç¦æ­¢ä½¿ç”¨ std::list / vector ç­‰å®¹å™¨
// ============================================================

// åˆ›å»ºä¸€ä¸ªæ–°ç»“ç‚¹ï¼ŒæŠŠä¸€æ¡åŒ…è£¹æ•°æ®æ‹·è¿›ç»“ç‚¹ï¼Œè¿”å›ç»“ç‚¹åœ°å€
Node* createNode(const Parcel& p) {
    try {                                // try æ•è·å†…å­˜åˆ†é…å¤±è´¥å¼‚å¸¸
        Node* node = new Node;           // å †ä¸Šç”³è¯· Node ç»“ç‚¹å†…å­˜
        node->data = p;                  // å°†ä¼ å…¥çš„åŒ…è£¹æ‹·è´è¿›ç»“ç‚¹æ•°æ®åŸŸ
        node->next = nullptr;            // æ–°ç»“ç‚¹ next ç½®ç©ºï¼Œä»£è¡¨æš‚æ—¶æ²¡æœ‰åç»§
        return node;                     // è¿”å›æ–°å»ºç»“ç‚¹æŒ‡é’ˆ
    }
    catch (const std::bad_alloc&) {      // new å†…å­˜ä¸è¶³æŠ›å‡º bad_alloc
        return nullptr;                  // åˆ›å»ºå¤±è´¥è¿”å›ç©ºæŒ‡é’ˆ
    }
}
//µÚÒ»´ÎÌá½» 
void appendNode(Node*& head, const Parcel& p) {
    Node* newNode = createNode(p);
    if (newNode == nullptr) {
        return;
    }
    // ¿ÕÁ´±í£¬Í·Ö¸ÕëÖ±½ÓÖ¸ÏòĞÂ½áµã
    if (head == nullptr) {
        head = newNode;
        return;
    }
    // ÕÒµ½×îºóÒ»¸ö½áµã
    Node* cur = head;
    while (cur->next != nullptr) {
        cur = cur->next;
    }
    cur->next = newNode;
}

// ·µ»ØÁ´±í½áµã×ÜÊı
int listLength(Node* head) {
    int cnt = 0;
    Node* cur = head;
    while (cur != nullptr) {
        cnt++;
        cur = cur->next;
    }
    return cnt;
}
//µÚ¶ş´ÎÌá½» 
/**
 * @brief c
 * @param head Á´±íÍ·½áµãÖ¸Õë
 * @param code Ä¿±ê°ü¹üµÄÔËµ¥ºÅ£¨Ö÷¼ü£¬×Ö·û´®£©
 * @return ÕÒµ½·µ»ØÄ¿±ê½áµãÖ¸Õë£»Á´±íÎª¿Õ»òÔËµ¥ºÅ²»´æÔÚ·µ»Ø nullptr
 * @note ÓÃÓÚ°ü¹üĞŞ¸Ä¡¢É¾³ı¡¢²éÖØÒµÎñ£¬Ë³Ğò±éÀúÕû¸öÁ´±í
 */
Node* findNode(Node* head, const std::string& code)
{
    // cur×÷Îª±éÀúÖ¸Õë£¬´ÓÍ·½áµã¿ªÊ¼
    Node* cur = head;

    // Ñ­»·±éÀúÁ´±í£¬Ö±µ½×ßµ½Á´±íÄ©Î²
    while (cur != nullptr)
    {
        // ÅĞ¶Ïµ±Ç°½áµãÔËµ¥ºÅÊÇ·ñºÍÄ¿±êÔËµ¥ºÅÆ¥Åä
        if (cur->data.code == code)
        {
            // Æ¥Åä³É¹¦£¬Ö±½Ó·µ»Øµ±Ç°½áµãµØÖ·
            return cur;
        }
        // ²»Æ¥Åä£¬ÒÆ¶¯Ö¸Õë·ÃÎÊÏÂÒ»¸ö½áµã
        cur = cur->next;
    }
    // Ñ­»·½áÊøÈÔÎ´ÕÒµ½£¬´ú±íÎŞÆ¥Åä°ü¹ü¼ÇÂ¼
    return nullptr;
}
//µÚÈı´ÎÌá½» 
