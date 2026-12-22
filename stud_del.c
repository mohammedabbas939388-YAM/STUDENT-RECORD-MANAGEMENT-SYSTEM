#include "student.h"

void deletenode(std **ptr)
{
    std *del = *ptr;
    std *priv = NULL;
    int rln;
    char op, name[50];

    if (del == NULL)
    {
        printf("No records found\n");
        return;
    }

    printf("Select one option:\n");
    printf("Enter r/R to delete by roll number\n");
    printf("Enter n/N to delete by name\n");
    if (scanf(" %c", &op) != 1)
        return;

    switch (op)
    {
        case 'r':
        case 'R':
            printf("Enter roll number to delete: ");
            if (scanf("%d", &rln) != 1)
            {
                printf("Invalid roll number\n");
                return;
            }

            while (del != NULL && del->rollno != rln)
            {
                priv = del;
                del = del->next;
            }
            break;

        case 'n':
        case 'N':
            printf("Enter name to delete: ");
            if (scanf("%49s", name) != 1)
            {
                printf("Invalid name\n");
                return;
            }

            while (del != NULL && strcmp(name, del->name) != 0)
            {
                priv = del;
                del = del->next;
            }
            break;

        default:
            printf("Unknown choice\n");
            return;
    }

    if (del == NULL)
    {
        printf("Record not found\n");
        return;
    }

    if (priv == NULL)
        *ptr = del->next;
    else
        priv->next = del->next;

    free(del);
    printf("Record deleted successfully\n");
}

void del_all(std **ptr)
{
    std *del;

    if (ptr == NULL || *ptr == NULL)
    {
        printf("\nNo records found.\n");
        return;
    }

    while (*ptr != NULL)
    {
        del = *ptr;
        *ptr = del->next;
        free(del);
    }

    printf("All records deleted successfully.\n");
}
