/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

// Helper function to find the middle of the list and split it into two halves
struct ListNode* getMidAndSplit(struct ListNode* head) {
    struct ListNode* slow = head;
    struct ListNode* fast = head->next;

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }

    struct ListNode* mid = slow->next;
    slow->next = NULL; // Cut the list into two halves
    return mid;
}

// Helper function to merge two sorted linked lists
struct ListNode* merge(struct ListNode* l1, struct ListNode* l2) {
    struct ListNode dummy;
    struct ListNode* tail = &dummy;
    dummy.next = NULL;

    while (l1 != NULL && l2 != NULL) {
        if (l1->val <= l2->val) {
            tail->next = l1;
            l1 = l1->next;
        } else {
            tail->next = l2;
            l2 = l2->next;
        }
        tail = tail->next;
    }

    // Attach remaining nodes
    tail->next = (l1 != NULL) ? l1 : l2;

    return dummy.next;
}

struct ListNode* sortList(struct ListNode* head) {
    // Base case: 0 or 1 node is already sorted
    if (head == NULL || head->next == NULL) {
        return head;
    }

    // 1. Split the list into two halves
    struct ListNode* mid = getMidAndSplit(head);

    // 2. Recursively sort both halves
    struct ListNode* left = sortList(head);
    struct ListNode* right = sortList(mid);

    // 3. Merge the sorted halves
    return merge(left, right);
}
