/* Name: Shivraj Dasarwar
   Date: 07/09/2025
   Description: Arbitrary Precision Calculator
*/

#include "apc.h"

// Function to delete the first node from a doubly linked list
void delete_at_first(Dlist **head, Dlist **tail)
{
    if (!*head) // If list is empty
    {
        return;
    }

    Dlist *temp = *head;        // Store current head
    *head = (*head)->next;      // Move head forward

    if (*head)                  // If list is not empty after deletion
    {
        (*head)->prev = NULL;   // New head has no previous node
    }
    else
    {
        *tail = NULL;           // List became empty
    }

    free(temp);                 // Free old head
}

// Helper function to create a new node with given digit
Dlist *createNode(int digit)
{
    Dlist *newNode = (Dlist *)malloc(sizeof(Dlist));
    if (!newNode) // Memory allocation failed
    {
        printf("Memory allocation failed\n");
        exit(FAILURE);
    }
    newNode->data = digit;  // Store digit
    newNode->prev = NULL;   // No previous node initially
    newNode->next = NULL;   // No next node initially
    return newNode;
}

// Function to convert input strings into doubly linked lists
int digit_to_list(Dlist **head1, Dlist **tail1, int *sign1,
                  Dlist **head2, Dlist **tail2, int *sign2,
                  char *argv[])
{
    char *num1 = argv[1];  // First number
    char *num2 = argv[3];  // Second number

    // Handle sign for first number
    *sign1 = 0; // 0 = positive, 1 = negative
    int start1 = 0;
    if (num1[0] == '-') // Negative number
    {
        *sign1 = 1;
        start1 = 1;
    }
    else if (num1[0] == '+') // Explicit positive
    {
        start1 = 1;
    }

    // Convert digits of first number
    for (int i = start1; num1[i] != '\0'; i++)
    {
        Dlist *node = createNode(num1[i] - '0'); // Create node for digit
        if (*head1 == NULL)
        {
            *head1 = *tail1 = node; // First node
        }
        else
        {
            (*tail1)->next = node;  // Append at tail
            node->prev = *tail1;
            *tail1 = node;
        }
    }

    // Handle sign for second number
    *sign2 = 0; // 0 = positive, 1 = negative
    int start2 = 0;
    if (num2[0] == '-') // Negative number
    {
        *sign2 = 1;
        start2 = 1;
    }
    else if (num2[0] == '+') // Explicit positive
    {
        start2 = 1;
    }

    // Convert digits of second number
    for (int i = start2; num2[i] != '\0'; i++)
    {
        Dlist *node = createNode(num2[i] - '0'); // Create node for digit
        if (*head2 == NULL)
        {
            *head2 = *tail2 = node; // First node
        }
        else
        {
            (*tail2)->next = node;  // Append at tail
            node->prev = *tail2;
            *tail2 = node;
        }
    }

    return SUCCESS;
}

// Function to free memory of a doubly linked list
void free_list(Dlist **head, Dlist **tail)
{
    Dlist *current = *head;
    Dlist *nextNode;

    while (current)
    {
        nextNode = current->next; // Save next node
        free(current);            // Free current node
        current = nextNode;       // Move to next
    }

    // Reset pointers
    *head = NULL;
    *tail = NULL;
}

// Function to insert a digit at the beginning of a doubly linked list
int insert_at_first(Dlist **head, Dlist **tail, int digit)
{
    Dlist *newNode = (Dlist *)malloc(sizeof(Dlist));
    if (!newNode) // Memory allocation failed
    {
        return FAILURE;
    }

    newNode->data = digit;
    newNode->prev = NULL;
    newNode->next = *head;

    if (*head)
    {
        (*head)->prev = newNode;
    }
    *head = newNode;

    if (!*tail) // If list was empty
    {
        *tail = newNode;
    }

    return SUCCESS;
}

// Function to insert a digit at the end of a doubly linked list
int insert_at_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if (new == NULL) // Memory allocation failed
    {
        return FAILURE;
    }

    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    if (*head == NULL) // Empty list
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*tail)->next = new; // Append at tail
        *tail = new;
    }

    return SUCCESS;
}

// Function to print a number represented by a doubly linked list
void print_list(Dlist *head)
{
    if (head == NULL) // Empty list means 0
    {
        printf("0\n");
        return;
    }

    Dlist *temp = head;

    while (temp) // Traverse list and print digits
    {
        printf("%d", temp->data);
        temp = temp->next;
    }

    // printf("\n"); // Uncomment if newline is needed
}
