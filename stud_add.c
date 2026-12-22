#include "student.h"

void addnode(std **ptr)
{
    std *new_node;
    std *curr;
    std *prev = NULL;
    int rollno = 1;

    new_node = malloc(sizeof(std));
    if (new_node == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    printf("Enter student name and percentage: ");
    if (scanf("%49s %f", new_node->name, &new_node->percentage) != 2)
    {
        printf("Invalid input. Record was not added.\n");
        free(new_node);
        return;
    }

    if (new_node->percentage < 0.0f || new_node->percentage > 100.0f)
    {
        printf("Percentage must be between 0 and 100.\n");
        free(new_node);
        return;
    }

    /* Keep roll numbers in ascending order and reuse the first free number. */
    curr = *ptr;
    while (curr != NULL && curr->rollno == rollno)
    {
        prev = curr;
        curr = curr->next;
        rollno++;
    }

    new_node->rollno = rollno;
    new_node->next = curr;

    if (prev == NULL)
        *ptr = new_node;
    else
        prev->next = new_node;

    printf("Record added successfully. Roll number: %d\n", rollno);
}
