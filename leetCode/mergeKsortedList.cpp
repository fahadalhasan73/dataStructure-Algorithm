//Problem Link: https://leetcode.com/problems/merge-k-sorted-lists/description/?envType=problem-list-v2&envId=divide-and-conquer

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */

class Solution {
public:

    // STEP 3: COMBINE
    // Merging two sorted linked lists.
    ListNode* mergeTwoLists(ListNode* l1, ListNode* l2) {

        // Creating a dummy node to simplify merging.
        ListNode dummy(0);

        // Tail points to the last node of the merged list.
        ListNode* tail = &dummy;

        // Loop until either linked list becomes empty.
        while (l1 != nullptr && l2 != nullptr) {

            // Comparing the current nodes of both lists.
            if (l1->val <= l2->val) {

                // Attaching the smaller node from l1.
                tail->next = l1;

                // Moving l1 pointer to the next node.
                l1 = l1->next;

            } else {

                // Attaching the smaller node from l2.
                tail->next = l2;

                // Moving l2 pointer to the next node.
                l2 = l2->next;
            }

            // Moving tail to the newly attached node.
            tail = tail->next;
        }

        // Attaching all remaining nodes from either list.
        // They are already sorted.
        if (l1 != nullptr) {
            tail->next = l1;
        } else {
            tail->next = l2;
        }

        // Returning the merged list, skipping dummy node.
        return dummy.next;
    }


    // DIVIDE AND CONQUER RECURSIVE FUNCTION
    // Divides k lists into halves and merges the results.
    ListNode* divideAndConquer(vector<ListNode*>& lists,
                               int left, int right) {

        // BASE CASE:
        // If only one list remains, return that list.
        if (left == right) {
            return lists[left];
        }

        // STEP 1: DIVIDE
        // Calculating the middle index.
        int mid = left + (right - left) / 2;

        // STEP 2: CONQUER
        // Recursively process the left half.
        ListNode* leftList =
            divideAndConquer(lists, left, mid);

        // Recursively process the right half.
        ListNode* rightList =
            divideAndConquer(lists, mid + 1, right);

        // STEP 3: COMBINE
        // Merging the two sorted linked lists.
        return mergeTwoLists(leftList, rightList);
    }


    // Main
    ListNode* mergeKLists(vector<ListNode*>& lists) {

        // If no linked lists exist, Empty list will be returned.
        if (lists.empty()) {
            return nullptr;
        }

        // Begining of Divide and Conquer for all k lists.
        return divideAndConquer(lists, 0, lists.size() - 1);
    }
};
