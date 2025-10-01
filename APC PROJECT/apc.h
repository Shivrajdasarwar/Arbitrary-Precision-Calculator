/* Name: Shivraj Dasarwar
   Date: 07/09/2025
   Description: Arbitrary Precision Calculator
*/

#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Status codes */
#define SUCCESS 0
#define FAILURE -1

// Doubly Linked List Node structure

typedef struct node
{
	struct node *prev; /* Pointer to previous node */
	int data;		   /* Stores one digit */
	struct node *next; /* Pointer to next node */
} Dlist;

/* Validate command-line arguments */
int read_and_validate(int argc, char *argv[]);

/* Check if the given string is a valid number (digits only) */
int is_valid_number(const char *str);

/* Create a new node with given digit */
Dlist *createNode(int digit);

/* Compare two linked lists representing numbers */
int compare_list(Dlist **head1, Dlist **head2);

/* Convert digit strings to doubly linked list representation */
int digit_to_list(Dlist **head1, Dlist **tail1, int *sign1,
				  Dlist **head2, Dlist **tail2, int *sign2, char *argv[]);

/* Perform Addition */
int addition(Dlist **head1, Dlist **tail1,
			 Dlist **head2, Dlist **tail2,
			 Dlist **headR, Dlist **tailR);

/* Perform Subtraction */
int subtraction(Dlist **head1, Dlist **tail1,
				Dlist **head2, Dlist **tail2,
				Dlist **headR, Dlist **tailR);

/* Perform Multiplication */
int multiplication(Dlist **head1, Dlist **tail1,
				   Dlist **head2, Dlist **tail2,
				   Dlist **headR, Dlist **tailR);

/* Perform Division */
int division(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);

/* Perform Modulo operation */
int modulo(Dlist **head1, Dlist **tail1, Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR);

/* Perform Power operation (headB^headE) */
int power(Dlist **headB, Dlist **tailB, Dlist **headE, Dlist **tailE, Dlist **headR, Dlist **tailR);

/* Insert digit at the beginning of list */
int insert_at_first(Dlist **head, Dlist **tail, int digit);

/* Insert digit at the end of list */
int insert_at_last(Dlist **head, Dlist **tail, int data);

/* Insert digit at the rear (alias for last) */
int insert_at_rear(Dlist **head, Dlist **tail, int digit);

/* Delete the first node in list */
void delete_at_first(Dlist **head, Dlist **tail);

/* Print the linked list number */
void print_list(Dlist *head);

/* Free all nodes from list */
void free_list(Dlist **head, Dlist **tail);

/* Remove leading zeros from list representation */
void remove_front_zeros(Dlist **head, Dlist **tail);

/* Copy one linked list into another */
void copy_list(Dlist *srcH, Dlist *srcT, Dlist **destH, Dlist **destT);

/* Divide a number by two (useful in power function) */
void divide_by_two(Dlist **head, Dlist **tail);

/* Add 1 to the number represented by list */
void add_one_to_list(Dlist **head, Dlist **tail);

/* Validate operands and determine sign flag */
char validate_operands(const char *num1, const char *num2, char input_operator, int *sign_flag);

/* Skip all leading zeros in string and return updated pointer */
const char *skip_leading_zeros(const char *str);

/* Check if a number is zero */
int is_zero(Dlist *head, Dlist *tail);

/* Check if a number is odd */
int is_odd(Dlist *head);

/* Compare absolute values of two numbers represented as strings */
int compare_large(const char *abs_num1, const char *abs_num2);

#endif /* APC_H */
