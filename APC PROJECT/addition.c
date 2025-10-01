/* Name: Shivraj Dasarwar
   Date: 07/09/2025
   Description: Arbitrary Precision Calculator
*/

#include "apc.h"
// head1, tail1 : pointers to first number (list 1)
// head2, tail2 : pointers to second number (list 2)
// headR, tailR : pointers to store result list
// Returns SUCCESS (0) or FAILURE (-1)
int addition(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR)
{
    Dlist *t1 = *tail1;   // Pointer to last digit of number 1
    Dlist *t2 = *tail2;   // Pointer to last digit of number 2
    int carry = 0;        // Carry for addition

    // Traverse until both lists are processed
    while (t1 || t2)
    {
        int sum = carry;  // Start with carry

        if (t1)  // Add digit from first number if available
        {
            sum += t1->data;
            t1 = t1->prev;
        }

        if (t2)  // Add digit from second number if available
        {
            sum += t2->data;
            t2 = t2->prev;
        }

        carry = sum / 10;       // Calculate new carry
        int digit = sum % 10;   // Extract result digit

        // Insert digit at the beginning of result list
        if (insert_at_first(headR, tailR, digit) == FAILURE)
        {
            printf("Memory allocation failed in addition()\n");
            return FAILURE;
        }
    }

    // If carry remains after loop, insert it
    if (carry)
    {
        if (insert_at_first(headR, tailR, carry) == FAILURE)
        {
            printf("Memory allocation failed in addition()\n");
            return FAILURE;
        }
    }

    // Remove any unnecessary leading zeros
    while (*headR && (*headR)->data == 0 && (*headR)->next)
    {
        delete_at_first(headR, tailR);
    }

    return SUCCESS;  // Indicate success
}
