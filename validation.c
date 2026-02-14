#include "main.h"


Status validation(int argc, char *argv[], Flist **head)
{
    for(int i=1 ; i<argc ; i++)
    {
        // check file is in .txt format or not
        char *ext = strrchr(argv[i], '.');
        if((ext == NULL)  || (strcmp(ext, ".txt") != 0))
        {
            printf("File %d is not in .txt format\n", i);
            continue;
        }
        FILE *fptr = fopen(argv[i], "r");
        if(fptr == NULL)
        {
            printf("File %d not Present\n", i);
            continue;
        }
        fseek(fptr, 0, SEEK_END);
        // check file is empty or not
        if(ftell(fptr) == 0)
        {
            printf("File %d is Empty\n", i);
            fclose(fptr);
            continue;
        }
        fclose(fptr);
        if(insert_at_last_file(argv[i], head) == SUCCESS)
        {
            printf("File %d stored successfully\n", i);
        }
        else
        {
            printf("File %d storing Failed\n", i);
        }
    }
    return SUCCESS;
}

Status insert_at_last_file(char *file_name, Flist **head)
{
    Flist *new = malloc(sizeof(Flist));
    if(new == NULL)
    {
        return FAILURE;
    }

    strcpy(new->filename, file_name);
    new->link = NULL;

    if(*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }
    
    Flist *temp = *head;
    while(temp)
    {
        if(strcmp(temp->filename, file_name) == 0)
            {
                printf("Duplicate file found\n");
                free(new);
                return FAILURE;
            }
            if(temp->link == NULL)
            {
                break;
            }
            temp = temp->link;
    }
    temp->link = new;    
    return SUCCESS;
}