/* Name: Shivraj Dasarwar
   Date: 07/09/2025
   Description: Arbitrary Precision Calculator
*/
#include "apc.h"

// Function to calculate base^exponent using big integer linked lists
int power(Dlist **headB, Dlist **tailB, Dlist **headE, Dlist **tailE, Dlist **headR, Dlist **tailR)
{
    // Initialize result = 1 (since anything^0 = 1)
    *headR = *tailR = NULL;
    insert_at_last(headR, tailR, 1);

    // If exponent is 0, just return 1
    if ((*headE)->data == 0 && *headE == *tailE)
    {
        return SUCCESS;
    }

    // Create copies of base and exponent so original values are not modified
    Dlist *baseH = NULL, *baseT = NULL;
    copy_list(*headB, *tailB, &baseH, &baseT);

    Dlist *expH = NULL, *expT = NULL;
    copy_list(*headE, *tailE, &expH, &expT);

    // Use Exponentiation by Squaring method for efficiency
    while (!(expH->data == 0 && expH == expT)) // while exponent > 0
    {
        // If exponent is odd, multiply result with current base
        if (expT->data % 2 != 0)
        {
            Dlist *tempH = NULL, *tempT = NULL;
            multiplication(headR, tailR, &baseH, &baseT, &tempH, &tempT);
            free_list(headR, tailR); // free old result
            *headR = tempH;
            *tailR = tempT;
        }

        // Square the base: base = base * base
        Dlist *tempBaseH = NULL, *tempBaseT = NULL;
        multiplication(&baseH, &baseT, &baseH, &baseT, &tempBaseH, &tempBaseT);
        free_list(&baseH, &baseT);
        baseH = tempBaseH;
        baseT = tempBaseT;

        // Divide exponent by 2
        divide_by_two(&expH, &expT);
    }

    // Free temporary lists used
    free_list(&baseH, &baseT);
    free_list(&expH, &expT);

    // Clean up leading zeros from result
    remove_front_zeros(headR, tailR); 
    return SUCCESS;
}

// Helper function to divide a number (represented as linked list) by 2
void divide_by_two(Dlist **head, Dlist **tail)
{
    if (!*head)
    {
        return;
    }

    Dlist *temp = *head;
    int carry = 0;

    // Perform division digit by digit
    while (temp)
    {
        int cur = carry * 10 + temp->data; // bring down next digit
        temp->data = cur / 2;              // store quotient
        carry = cur % 2;                   // remainder carried to next digit
        temp = temp->next;
    }

    // Remove any extra zeros at front
    remove_front_zeros(head, tail);
}
