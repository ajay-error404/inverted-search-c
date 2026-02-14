#include "main.h"

Status search_database(Hash_t arr[])
{
    // buffer to store input word from user
    char word[50];
    printf("Enter the Word to search : ");
    scanf(" %s", word);

    int i=0;
    while(word[i])
    {
        word[i] = tolower(word[i]);
        i++;
    }
    int index = 26;
    if(word[0] >= 'a' && word[0] <= 'z')
                index = word[0] - 'a';

    
    if(arr[index].link == NULL) // check index of the word NULL or not
    {
        printf("\n🛑 RESULT NOT FOUND 🛑\n");
        return SUCCESS;
    }

    M_node *mtemp = arr[index].link;
    while(mtemp)
    {
        if((strcmp(word, mtemp->word)) == 0) // compare input word and word in main node
        {
            printf("\nRESULT  FOUND ✅\n");
            printf("-------------------------------DATA BASE-----------------------------------\n");
            printf("___________________________________________________________________________\n");
            printf("%-6s %-15s %-12s %-15s %-10s\n","INDEX","WORD","FILE_COUNT","FILE_NAME","WORD_COUNT");
            printf("---------------------------------------------------------------------------\n");
            S_node *stemp = mtemp->sub_link;
            int flag = 1;
            while(stemp)
            {
                if(flag)
                {
                    printf("%-6d %-15s %-12d %-15s %-10d\n", arr[index].index, mtemp->word, mtemp->file_count,stemp->filename, stemp->word_count);
                    flag = 0;

                }
                else
                {
                    printf("%-6s %-15s %-12s %-15s %-10d\n", "", "", "",stemp->filename, stemp->word_count);
                }
                stemp = stemp->slink;
            }

            return SUCCESS;
        }
        mtemp = mtemp->main_link;
    }
    printf("\n🛑 RESULT NOT FOUND 🛑\n");
    
    return SUCCESS;
}