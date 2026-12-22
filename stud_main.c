#include "student.h"

std *hdptr = NULL;

int main(void)
{
    FILE *fp = fopen("stud.dat", "r");

    if (fp != NULL)
    {
        std **ptr = &hdptr;
        std *new_node, *last;

        while (1)
        {
            new_node = malloc(sizeof(std));
            if (new_node == NULL)
            {
                printf("Memory allocation failed while loading records.\n");
                break;
            }

            if (fscanf(fp, "%d %49s %f",
                       &new_node->rollno,
                       new_node->name,
                       &new_node->percentage) != 3)
            {
                free(new_node);
                break;
            }

            new_node->next = NULL;
            if (*ptr == NULL)
                *ptr = new_node;
            else
            {
                last = *ptr;
                while (last->next != NULL)
                    last = last->next;
                last->next = new_node;
            }
        }

        fclose(fp);
        printf("\033[31;3m\nStudent records copied from file...\n\033[0m");
    }

    char op;
    while (1)
    {
        printf("*** STUDENT RECORD MENU ***\n");
        printf("\033[32ma/A : Add new record \nd/D : Delete a record \ns/S : Show the list \nm/M : Modify a record \nv/V : Save records \ne/E : Exit \nt/T : Sort the list \nl/L : Delete all the records \nr/R : Reverse the list \n\nEnter Your Choice:\033[0m\n");

        if (scanf(" %c", &op) != 1)
        {
            printf("Input error. Exiting.\n");
            exitm(&hdptr);
        }

        switch (op)
        {
            case 'a':
            case 'A':
                addnode(&hdptr);
                break;
            case 'd':
            case 'D':
                deletenode(&hdptr);
                break;
            case 's':
            case 'S':
                displayrecords(hdptr);
                break;
            case 'm':
            case 'M':
                modifyrecord(hdptr);
                break;
            case 'v':
            case 'V':
                saverecfile(hdptr);
                break;
            case 'e':
            case 'E':
                exitm(&hdptr);
                break;
            case 't':
            case 'T':
                sort(hdptr);
                break;
            case 'l':
            case 'L':
                del_all(&hdptr);
                break;
            case 'r':
            case 'R':
                rev_list(&hdptr);
                break;
            default:
                printf("Unknown choice\n");
        }
    }
}

/* The original project declared exitm() but did not define it. */
void exitm(std **ptr)
{
    char choice;

    printf("Save records before exit? (y/n): ");
    if (scanf(" %c", &choice) == 1 &&
        (choice == 'y' || choice == 'Y'))
        saverecfile(*ptr);

    del_all(ptr);
    exit(EXIT_SUCCESS);
}
