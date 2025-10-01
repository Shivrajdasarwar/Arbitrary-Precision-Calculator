/* Name: Shivraj Dasarwar
   Date: 07/09/2025
   Description: Arbitrary Precision Calculator
*/
#include "apc.h"

// Compare two numbers represented by linked lists
int compare_list(Dlist **head1, Dlist **head2)
{
    Dlist *temp1 = *head1;
    Dlist *temp2 = *head2;

    int len1 = 0, len2 = 0;

    // Calculate lengths of both lists
    while (temp1)
    {
        len1++;
        temp1 = temp1->next;
    }
    while (temp2)
    {
        len2++;
        temp2 = temp2->next;
    }

    // Compare based on length first
    if (len1 > len2)
    {
        return 1;
    }
    else if (len1 < len2)
    {
        return -1;
    }

    // Lengths are equal → compare digit by digit from head
    temp1 = *head1;
    temp2 = *head2;

    while (temp1 && temp2)
    {
        if (temp1->data > temp2->data)
        {
            return 1;
        }
        else if (temp1->data < temp2->data)
        {
            return -1;
        }

        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return 0; // Both numbers are equal
}

// Remove leading zeros from the result list
void remove_front_zeros(Dlist **head, Dlist **tail)
{
    while (*head && (*head)->data == 0 && (*head != *tail))
    {
        Dlist *temp = *head;
        *head = (*head)->next;
        if (*head)
        {
            (*head)->prev = NULL;
        }
        free(temp);
    }
}

// Check if a number (list) is zero
int is_zero(Dlist *head, Dlist *tail)
{
    // Empty list is considered zero
    if (head == NULL)
    {
        return 1;
    }

    Dlist *temp = head;
    while (temp)
    {
        if (temp->data != 0)
        {
            return 0; // Found a non-zero digit → not zero
        }
        temp = temp->next;
    }

    return 1; // All digits were zero
}

// Check if number is odd (for exponent checks)
int is_odd(Dlist *head)
{
    if (head == NULL)
    {
        return 0; // Empty list → treat as even (0)
    }

    // Move to tail (last digit)
    Dlist *temp = head;
    while (temp->next)
    {
        temp = temp->next;
    }

    // Last digit determines odd/even
    return (temp->data % 2 != 0);
}

// Copy a number list (src) into (dest)
void copy_list(Dlist *srcH, Dlist *srcT, Dlist **destH, Dlist **destT)
{
    *destH = *destT = NULL;
    Dlist *temp = srcH;
    while (temp)
    {
        insert_at_last(destH, destT, temp->data);
        temp = temp->next;
    }
}
