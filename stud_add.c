#include "header"

void addnode(std **ptr)
{
    std *new_node;
    std *curr;
   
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

    int rollno = 1;
int exists;

/* 1. Find the smallest positive rollno not currently used anywhere in the list */
while (1) {
    exists = 0;
    curr = *ptr;
    while (curr != NULL) {
        if (curr->rollno == rollno) {
            exists = 1;
            break;
        }
        curr = curr->next;
    }
    if (!exists) {
        break; /* Found an unused roll number */
    }
    rollno++;
}
new->rollno = rollno;

/* 2. Insert 'new' into the list in ascending order of rollno */
if (*ptr == NULL || (*ptr)->rollno > new->rollno) {
    new->next = *ptr;
    *ptr = new;
} else {
    curr = *ptr;
    while (curr->next != NULL && curr->next->rollno < new->rollno) {
        curr = curr->next;
    }
    new->next = curr->next;
    curr->next = new;
}

printf("Record added successfully. Roll number: %d\n", new->rollno);

}
