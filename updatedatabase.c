#include "main.h"

Status update_database(Hash_t arr[])
{
    for(int i=0 ; i<27 ; i++)
    {
        arr[i].index = i;
        arr[i].link = NULL;
    }
    char backup[50];
    printf("Enter backup file name : ");
    scanf(" %49s", backup);
    char *ext = strrchr(backup, '.');
    if(ext == NULL  || (strcmp(ext, ".txt") != 0))
    {
        printf("\n🛑File is not in .txt format🛑\n");
        return FAILURE;
    }

    FILE *fp_old = fopen(backup, "r");
    if(fp_old == NULL)
    {
        printf("Error 🛑\n");
        return FAILURE;
    }
    fseek(fp_old, 0, SEEK_END); // check file is empty or not
    if(ftell(fp_old) == 0)
    {
        printf("File is Empty 🛑\n");
        fclose(fp_old);
        return FAILURE;
    }
    fseek(fp_old, 0, SEEK_SET);

    int index_bf;
    char word_bf[50];
    int file_count_bf;

    while(fscanf(fp_old, " #%d;%49[^;];%d;", &index_bf, word_bf, &file_count_bf) == 3)
    {
        M_node *mnew = malloc(sizeof(M_node));
        if(mnew == NULL)
        {
            printf("Main node creation failed\n");
            return FAILURE;
        }
        mnew->file_count = file_count_bf;
        strcpy(mnew->word, word_bf);
        mnew->sub_link = NULL;
        mnew->main_link = NULL;
        if(arr[index_bf].link == NULL)
        {
            arr[index_bf].link = mnew;
        }
        else
        {
            M_node *mtemp = arr[index_bf].link;
            while(mtemp->main_link != NULL)
            {
                mtemp = mtemp->main_link;
            }
            mtemp->main_link = mnew;
        }
        
        S_node* sprev =  NULL;
        for(int i = 0; i < file_count_bf; i++) //reads from file till filecount times
        {
            char file_name_bf[50];
            int word_count_bf;
            fscanf(fp_old, "%49[^;];%d;", file_name_bf, &word_count_bf);
            S_node* snew = malloc(sizeof(S_node));
            if(snew == NULL)
            {
                printf("Sub node creation failed\n");
                return FAILURE;
            }
            strcpy(snew->filename, file_name_bf);
            snew->word_count = word_count_bf;
            snew->slink = NULL;
            if(i == 0)
            {
                mnew->sub_link = snew;
                sprev = snew;

            }
            else
            {
                sprev->slink = snew;
                sprev= snew;

            }
        }
        fscanf(fp_old, "#");

    }
    fclose(fp_old);
    return SUCCESS;
}
// new file to be added to the database
// char new_file[50];
// printf("Enter File name : ");
// scanf(" %s", new_file);

// char *ext = strrchr(new_file, '.');
// if(ext == NULL  || (strcmp(ext, ".txt") != 0))
// {
//     printf("\n🛑File is not in .txt format🛑\n");
//     return FAILURE;
// }
// FILE *fptr_new = fopen(new_file, "r");
// if(fptr_new == NULL)
// {
//     printf("Error 🛑\n");
//     return FAILURE;
// }
// fseek(fptr_new, 0, SEEK_END); // check file is empty or not
// if(ftell(fptr_new) == 0)
// {
//     printf("File is Empty\n");
//     fclose(fptr_new);
//      return FAILURE;
// }
// fseek(fptr_new, 0, SEEK_SET);
// Flist *new = malloc(sizeof(Flist));
// if(new == NULL)
// {
//     return FAILURE;
// }

// strcpy(new->filename, new_file);
// new->link = NULL;

// if(*head == NULL)
// {
//     *head = new;
//     fclose(fptr_new);
//     return SUCCESS;
// }
// Flist *temp = *head;
// while(temp)
// {
//     if(strcmp(temp->filename, new_file) == 0) // check for dupliaction
//         {
//             printf("Duplicate file found 🛑\n");
//             free(new_file);
//             return FAILURE;
//         }
//         if(temp->link == NULL)
//         {
//             break;
//         }
//         temp = temp->link;
// }
// temp->link = new;
//char word[50];
// while((fscanf(new_file, "%s", word)) != EOF)
// {
//     int index = 26;
//     int i=0;
//     while(word[i])
//     {
//         word[i] = tolower(word[i]);
//         i++;
//     }
//     if(word[0] >= 'a' && word[0] <= 'z')
//         index = word[0] - 'a';
//     upload_to_database(index, word, arr, new_file);
// }
 // fclose(fptr_new);