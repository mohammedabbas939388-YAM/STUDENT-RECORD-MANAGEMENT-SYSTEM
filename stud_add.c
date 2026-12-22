#include "header"

void addnode(std **ptr)
{
    std *new_node;
    std *curr;
    int rollno = 0;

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

    /*
     * Choose a new roll number above the current maximum. This remains
     * unique even after the list has been sorted by name or percentage.
     */
    curr = *ptr;
    while (curr != NULL)
    {
        if (curr->rollno > rollno)
            rollno = curr->rollno;
        curr = curr->next;
    }

    new_node->rollno = rollno + 1;
    new_node->next = NULL;

    if (*ptr == NULL)
        *ptr = new_node;
    else
    {
        curr = *ptr;
        while (curr->next != NULL)
            curr = curr->next;
        curr->next = new_node;
    }

    printf("Record added successfully. Roll number: %d\n", new_node->rollno);
}
