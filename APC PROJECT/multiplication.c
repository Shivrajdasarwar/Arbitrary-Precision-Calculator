/* Name: Shivraj Dasarwar
   Date: 07/09/2025
   Description: Arbitrary Precision Calculator
*/
#include "apc.h"

// Multiply two numbers represented as doubly linked lists
int multiplication(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2,
                   Dlist **headR, Dlist **tailR)
{
    // Validate input lists (check if numbers exist)
    if (!head1 || !tail1 || !*head1 || !*tail1 ||
        !head2 || !tail2 || !*head2 || !*tail2)
    {
        printf("Error: one or both numbers are empty\n");
        return FAILURE;
    }

    *headR = *tailR = NULL;               // Final result
    Dlist *headR1 = NULL, *tailR1 = NULL; // Store accumulated sum
    Dlist *headR2 = NULL, *tailR2 = NULL; // Store current partial product

    Dlist *t2 = *tail2; // Start with least significant digit of 2nd number
    int count = 0;      // Track place value (for appending zeros)

    // Loop through all digits of second number
    while (t2)
    {
        int d2 = t2->data;   // Current digit of 2nd number
        int carry = 0;       // Carry for multiplication
        headR2 = tailR2 = NULL; // Reset partial product

        Dlist *t1 = *tail1; // Start from least significant digit of 1st number
        while (t1)
        {
            int d1 = t1->data;           // Current digit of 1st number
            int mul = d1 * d2 + carry;   // Multiply and add carry
            carry = mul / 10;            // Update carry
            insert_at_first(&headR2, &tailR2, mul % 10); // Insert result digit
            t1 = t1->prev;               // Move left in 1st number
        }

        // Insert remaining carry if any
        if (carry > 0)
        {
            insert_at_first(&headR2, &tailR2, carry);
        }

        // Append zeros at the end for place value
        for (int i = 0; i < count; i++)
        {
            insert_at_last(&headR2, &tailR2, 0);
        }

        // Add accumulated result (headR1) + current partial product (headR2) -> headR
        addition(&headR1, &tailR1, &headR2, &tailR2, headR, tailR);

        // Free old accumulated result (already copied into headR)
        free_list(&headR1, &tailR1);

        // Free used partial product
        free_list(&headR2, &tailR2);

        // Move current final result into headR1 for next iteration
        headR1 = *headR;
        tailR1 = *tailR;
        *headR = *tailR = NULL;

        t2 = t2->prev; // Move left in 2nd number
        count++;       // Increase place value
    }

    // Final result is in headR1 → move it to headR
    *headR = headR1;
    *tailR = tailR1;

    // Remove leading zeros if any
    remove_front_zeros(headR, tailR);

    // If multiplication result is empty, insert 0
    if (!*headR)
    {
        insert_at_first(headR, tailR, 0);
    }

    return SUCCESS;
}
