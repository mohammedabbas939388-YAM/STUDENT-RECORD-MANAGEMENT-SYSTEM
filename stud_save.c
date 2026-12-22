#include "student.h"

void saverecfile(std *ptr)
{
    FILE *fp = fopen("stud.dat", "w");
    if (fp == NULL)
    {
        printf("Unable to open stud.dat for writing\n");
        return;
    }

    /* Open in write mode even for an empty list so old records are cleared. */
    while (ptr != NULL)
    {
        if (fprintf(fp, "%d %s %.2f\n",
                    ptr->rollno, ptr->name, ptr->percentage) < 0)
        {
            printf("Error while writing student records\n");
            fclose(fp);
            return;
        }
        ptr = ptr->next;
    }

    if (fclose(fp) != 0)
    {
        printf("Error while closing stud.dat\n");
        return;
    }

    printf("Student records saved successfully in stud.dat\n");
}
