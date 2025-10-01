/* Name: Shivraj Dasarwar
   Date: 07/09/2025
   Description: Arbitrary Precision Calculator
*/
#include "apc.h"

// head1, tail1 → dividend
// head2, tail2 → divisor
// headR, tailR → remainder result
int modulo(Dlist **head1, Dlist **tail1,
           Dlist **head2, Dlist **tail2,
           Dlist **headR, Dlist **tailR)
{
    // If dividend < divisor → remainder = dividend itself
    if (compare_list(head1, head2) < 0)
    {
        copy_list(*head1, *tail1, headR, tailR);
        return SUCCESS;
    }

    // Temporary list to store subtraction result
    Dlist *tempHead = NULL, *tempTail = NULL;

    // Repeat subtraction until dividend < divisor
    while (compare_list(head1, head2) >= 0)
    {
        // Subtract divisor from dividend, store in temp list
        subtraction(head1, tail1, head2, tail2, &tempHead, &tempTail);

        // Free old dividend
        free_list(head1, tail1);

        // Update dividend with subtraction result
        *head1 = tempHead;
        *tail1 = tempTail;

        // Reset temp pointers
        tempHead = NULL;
        tempTail = NULL;
    }

    // Remaining dividend is the remainder → copy to result
    copy_list(*head1, *tail1, headR, tailR);

    return SUCCESS;
}
