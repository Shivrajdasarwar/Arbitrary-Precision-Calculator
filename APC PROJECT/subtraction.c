/* Name: Shivraj Dasarwar
   Date: 07/09/2025
   Description: Arbitrary Precision Calculator
*/
#include "apc.h"

// Function to perform subtraction of two big integers
int subtraction(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
  // Start from the least significant digits
  Dlist *t1 = *tail1;
  Dlist *t2 = *tail2;
  int borrow = 0;

  // Process until both numbers are traversed
  while (t1 || t2)
  {
    int val1 = (t1) ? t1->data : 0; // digit from number1
    int val2 = (t2) ? t2->data : 0; // digit from number2

    int diff = val1 - val2 - borrow; // subtract with borrow

    if (diff < 0)
    {
      diff += 10;   // adjust if negative
      borrow = 1;   // set borrow
    }
    else
    {
      borrow = 0;   // no borrow
    }

    // Insert the result digit at the beginning of result list
    insert_at_first(headR, tailR, diff);

    if (t1)
    {
      t1 = t1->prev;
    }
    if (t2)
    {
      t2 = t2->prev;
    }
  }

  // Remove leading zeros (if any remain)
  while (*headR && (*headR)->data == 0 && (*headR)->next)
  {
    delete_at_first(headR, tailR);
  }

  return SUCCESS;
}
