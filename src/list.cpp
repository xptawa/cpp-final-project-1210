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
// ²éÕÒÄ³ÔËµ¥ºÅ½áµãµÄÇ°Çı£»Ä¿±êÊÇÍ·½áµã»ò²»´æÔÚÊ±·µ»Ø nullptr
Node* findPrev(Node* head, const std::string& code) {
    if (head == nullptr) {               // ¿Õ±íÃ»ÓĞÇ°Çı
        return nullptr;                  // ·µ»Ø¿ÕÖ¸Õë
    }
    if (head->data.code == code) {       // Èç¹ûÄ¿±ê¾ÍÊÇÍ·½áµã
        return nullptr;                  // Í·½áµãÃ»ÓĞÇ°Çı
    }
    Node* prev = head;                   // prev Ö¸Ïòµ±Ç°½áµãµÄÇ°Ò»¸ö
    Node* cur = head->next;              // cur Ö¸Ïòµ±Ç°½áµã
    while (cur != nullptr) {             // Ò»Ö±×ßµ½Ä©Î²
        if (cur->data.code == code) {    // ÕÒµ½Ä¿±ê½áµã
            return prev;                 // prev ¾ÍÊÇËüµÄÇ°Çı
        }
        prev = cur;                      // Ã»ÕÒµ½£¬Á½¸öÖ¸ÕëÒ»ÆğºóÒÆ
        cur = cur->next;                 // cur ÒÆµ½ÏÂÒ»¸ö
    }
    return nullptr;                      // ÕÒÍêÁËÒ²Ã»ÓĞ
}

// °´È¡¼şÂë²éÕÒ½áµã£¬ÓÃÓÚÈ¡¼ş¹¦ÄÜ
Node* findByPickCode(Node* head, const std::string& pickCode) {
    Node* cur = head;                        // ´ÓÍ·½áµã¿ªÊ¼ÕÒ
    while (cur != nullptr) {                 // ±éÀúÕûÌõÁ´±í
        if (cur->data.pickCode == pickCode) { // È¡¼şÂëÏàÍ¬
            return cur;                      // ·µ»Ø¸Ã½áµãµØÖ·
        }
        cur = cur->next;                     // ¼ÌĞø¿´ÏÂÒ»¸ö
    }
    return nullptr;                          // Ã»ÕÒµ½·µ»Ø¿ÕÖ¸Õë
}
//µÚËÄ´ÎÌá½» 
// É¾³ıÖ¸¶¨ÔËµ¥ºÅµÄ½áµã£¬·Ö±ğ´¦ÀíÍ·½áµã¡¢ÖĞ¼ä/Î²½áµã
bool deleteNode(Node*& head, const std::string& code) {
    if (head == nullptr) {               // ¿Õ±í²»ÄÜÉ¾³ı
        return false;                    // ·µ»ØÊ§°Ü
    }
    if (head->data.code == code) {       // Çé¿öÒ»£ºÒªÉ¾µÄÊÇÍ·½áµã
        Node* old = head;                // ÏÈ¼Ç×¡¾ÉÍ·½áµã
        head = head->next;               // Í·Ö¸ÕëÒÆµ½ÏÂÒ»¸ö½áµã
        delete old;                      // ÊÍ·Å¾ÉÍ·½áµãÕ¼ÓÃµÄÄÚ´æ
        return true;                     // É¾³ı³É¹¦
    }
    Node* prev = head;                   // prev Ö¸Ïò´ıÉ¾½áµãµÄÇ°Çı
    while (prev->next != nullptr && prev->next->data.code != code) {
        prev = prev->next;               // ÑØ×ÅÁ´±íÕÒ´ıÉ¾½áµãµÄÇ°Çı
    }
    if (prev->next == nullptr) {         // ×ßµ½ÁËÄ©Î²»¹Ã»ÕÒµ½
        return false;                    // ËµÃ÷ÔËµ¥ºÅ²»´æÔÚ
    }
    Node* old = prev->next;              // ¼Ç×¡ÒªÉ¾³ıµÄ½áµã
    prev->next = old->next;              // Ç°ÇıÖ±½ÓÁ¬µ½´ıÉ¾½áµãµÄºó¼Ì
    delete old;                          // ÊÍ·Å¸Ã½áµãÄÚ´æ
    return true;                         // É¾³ı³É¹¦
}
//µÚÎå´ÎÌá½»
 
