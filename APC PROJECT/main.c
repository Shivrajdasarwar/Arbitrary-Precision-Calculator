/* Name: Shivraj Dasarwar
   Date: 07/09/2025
   Description: Arbitrary Precision Calculator
*/
#include "apc.h"

int main(int argc, char *argv[])
{
    // Expecting: ./a.out <number1> <operator> <number2>
    if (read_and_validate(argc, argv) == FAILURE)
    {
        return FAILURE;
    }

    // Doubly linked list heads and tails for operands & result
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;

    int sign1 = 0, sign2 = 0, sign_flag = 0; // sign tracking

    // Validate operator & set sign behavior
    char operator = validate_operands(argv[1], argv[3], argv[2][0], &sign_flag);
    if (operator == 'e')
    {
        return FAILURE;
    }

    // Convert input numbers into doubly linked lists
    if (digit_to_list(&head1, &tail1, &sign1, &head2, &tail2, &sign2, argv) == FAILURE)
    {
        return FAILURE;
    }

    // Make copies for printing original operands (non-destructive)
    Dlist *op1_copy_head = NULL, *op1_copy_tail = NULL;
    copy_list(head1, tail1, &op1_copy_head, &op1_copy_tail);

    Dlist *op2_copy_head = NULL, *op2_copy_tail = NULL;
    copy_list(head2, tail2, &op2_copy_head, &op2_copy_tail);

    // Perform selected arithmetic operation
    switch (operator)
    {
    case '+': // Addition
        if (addition(&head1, &tail1, &head2, &tail2, &headR, &tailR) == FAILURE)
        {
            return FAILURE;
        }
        break;

    case '-': // Subtraction
    {
        int cmp = compare_list(&head1, &head2); // Compare operands

        if (cmp == 0) // Numbers are equal
        {
            insert_at_last(&headR, &tailR, 0); // result = 0
        }
        else if (cmp == 1) // First > Second
        {
            subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR);
        }    
        else // Second > First
        {
            subtraction(&head2, &tail2, &head1, &tail1, &headR, &tailR);
        }
        break;
    }

    case 'x': // Multiplication
        multiplication(&head1, &tail1, &head2, &tail2, &headR, &tailR);
        if (sign1 ^ sign2) // XOR check for signs
        {    
            sign_flag = 1; // result negative
        }
        break;

    case '/': // Division
        if (is_zero(head2, tail2)) // Division by zero check
        {
            printf("Error: Division by zero\n");
            return FAILURE;
        }
        division(&head1, &tail1, &head2, &tail2, &headR, &tailR);
        break;

    case '%': // Modulo
        if (is_zero(head2, tail2)) // Modulo by zero check
        {
            printf("Error: Modulo by zero\n");
            return FAILURE;
        }
        modulo(&head1, &tail1, &head2, &tail2, &headR, &tailR);
        if (sign1) // Result takes dividend sign
        {
            sign_flag = 1;
        }
        break;

    case 'p': // Power
        power(&head1, &tail1, &head2, &tail2, &headR, &tailR);
        if (sign1 && is_odd(head2)) // Negative base & odd exponent
        {
            sign_flag = 1;
        }
        break;

    default: // Invalid operator
        printf("Invalid operator: %c. Use +, -, x (*), /, %%, or p (^)\n", operator);
        printf("💡 Usage: ./apc <number1> <operator> <number2>\n\n");
        printf("Operators For Operation:\n ➕ Adiition:       +\n ➖ Subtraction:    -\n ✖️  Multiplication: x\n ➗ Division:       /\n 🟠 Modulo:         %%\n 🔼 Power:          p \n\n");
        return FAILURE;
    }

    // Print operand 1
    if (argv[1][0] == '-')
    {
        printf("-");
    }
    print_list(op1_copy_head);

    printf(" %s ", argv[2]); // Operator

    // Print operand 2
    if (argv[3][0] == '-')
    {
        printf("-");
    }
    print_list(op2_copy_head);

    printf(" = ");

    // Print result (handle negative sign)
    if (sign_flag)
    {
        printf("-");
    }
    print_list(headR);

    printf("\n");

    // Free all lists
    free_list(&head1, &tail1);
    free_list(&head2, &tail2);
    free_list(&headR, &tailR);
    free_list(&op1_copy_head, &op1_copy_tail);
    free_list(&op2_copy_head, &op2_copy_tail);

    return SUCCESS;
}
