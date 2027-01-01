#include <stddef.h>

struct ListNode* partition(struct ListNode* head, int x) {
    struct ListNode before_head;
    struct ListNode after_head;
    struct ListNode* before = &before_head;
    struct ListNode* after = &after_head;

    before_head.next = NULL;
    after_head.next = NULL;

    while (head != NULL) {
        if (head->val < x) {
            before->next = head;
            before = before->next;
        } else {
            after->next = head;
            after = after->next;
        }
        head = head->next;
    }

    after->next = NULL;
    before->next = after_head.next;

    return before_head.next;
}
