#include "student.h"

int countnode(std *p)
{
    int c = 0;
    while (p != NULL)
    {
        c++;
        p = p->next;
    }
    return c;
}

void sort(std *ptr)
{
    std *curr, *next;
    std temp;
    char op;
    int i, count;

    if (ptr == NULL)
    {
        printf("No records found\n");
        return;
    }

    if (ptr->next == NULL)
    {
        printf("Only one record is present; sorting is not needed.\n");
        return;
    }

    printf("Select N/n for sorting by name\n");
    printf("Select P/p for sorting by percentage\n");
    if (scanf(" %c", &op) != 1)
        return;

    if (op != 'n' && op != 'N' && op != 'p' && op != 'P')
    {
        printf("Invalid sorting choice\n");
        return;
    }

    count = countnode(ptr);

    for (i = 0; i < count - 1; i++)
    {
        curr = ptr;
        while (curr->next != NULL)
        {
            next = curr->next;

            if (((op == 'n' || op == 'N') &&
                 strcmp(curr->name, next->name) > 0) ||
                ((op == 'p' || op == 'P') &&
                 curr->percentage > next->percentage))
            {
                /* Swap the complete student record, not just selected fields. */
                temp.rollno = curr->rollno;
                strcpy(temp.name, curr->name);
                temp.percentage = curr->percentage;

                curr->rollno = next->rollno;
                strcpy(curr->name, next->name);
                curr->percentage = next->percentage;

                next->rollno = temp.rollno;
                strcpy(next->name, temp.name);
                next->percentage = temp.percentage;
            }

            curr = curr->next;
        }
    }

    if (op == 'n' || op == 'N')
        printf("Records sorted successfully by name.\n");
    else
        printf("Records sorted successfully by percentage.\n");
}
