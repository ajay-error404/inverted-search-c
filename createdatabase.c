#include "main.h"

Status create_database(Hash_t arr[], Flist *head)
{

    Flist *temp = head;
    while(temp)
    {
        // buffer to store words one by one from file
        char word[50];
        FILE *fp = fopen(temp->filename, "r");
        if(fp == NULL)
        {
            printf("File open Failed\n");
            temp = temp->link;
            continue;
        }
    
        while((fscanf(fp, "%49s", word)) != EOF)
        {
            int index = 26; // default index to store non- alphabets
            int i=0;

            // change the case to lower
            while(word[i])
            {
                word[i] = tolower(word[i]);
                i++;
            }
            if(word[0] >= 'a' && word[0] <= 'z')
                index = word[0] - 'a'; // if alphabet , store in corresponding index
            upload_to_database(index, word, arr, temp->filename);
        }
        fclose(fp);
        
        temp = temp->link;
    }
    return SUCCESS;
}

Status upload_to_database(int index, char *word, Hash_t arr[], char *filename)
{
    M_node *mtemp = arr[index].link;

    while(mtemp)
    {
        if(strcmp(mtemp->word, word) == 0)
        {
            S_node *stemp = mtemp->sub_link;
            while(stemp)
            {
                if(strcmp(stemp->filename, filename) == 0)
                {
                    stemp->word_count++;
                    return SUCCESS;
                }
                stemp = stemp->slink;
            }

            S_node *snew = malloc(sizeof(S_node));
            if(snew == NULL)
            {
                printf("Sub node creation failed\n");
            return FAILURE;
            }
            strcpy(snew->filename, filename);
            snew->word_count = 1;
            mtemp->file_count++;
            snew->slink = mtemp->sub_link;
            mtemp->sub_link = snew;

            return SUCCESS;
        }
        mtemp = mtemp->main_link;
    }
    // subnode
    S_node *snew = malloc(sizeof(S_node));
    if(snew == NULL)
    {
        printf("Sub node creation failed\n");
        return FAILURE;
    }
    strcpy(snew->filename, filename);
    snew->word_count = 1;
    snew->slink = NULL;
    // main node
    M_node *mnew = malloc(sizeof(M_node));
    if(mnew == NULL)
    {
        free(snew);
        printf("Main node creation failed\n");
        return FAILURE;
    }
    mnew->file_count = 1;
    strcpy(mnew->word, word);
    mnew->sub_link = snew;
    mnew->main_link = arr[index].link;
    arr[index].link = mnew;

    return SUCCESS;
}