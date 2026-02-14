#include "main.h"


Status display_database(Hash_t arr[])
{
    printf("-------------------------------DATA BASE-----------------------------------\n");
    printf("___________________________________________________________________________\n");
    printf("%-6s %-15s %-12s %-15s %-10s\n","INDEX","WORD","FILE_COUNT","FILE_NAME","WORD_COUNT");
    printf("---------------------------------------------------------------------------\n");
    for(int i=0 ; i<27 ; i++)
    {
        if(arr[i].link == NULL)
        {
            continue;
        }
        M_node *mtemp = arr[i].link;
        while (mtemp)
        { 
            S_node *stemp = mtemp->sub_link;
            int flag = 1;
            while(stemp)
            {
                if(flag)
                {
                    printf("%-6d %-15s %-12d %-15s %-10d\n", arr[i].index, mtemp->word, mtemp->file_count,stemp->filename, stemp->word_count);
                    flag = 0;

                }
                else
                {
                    printf("%-6s %-15s %-12s %-15s %-10d\n", "", "", "",stemp->filename, stemp->word_count);
                }
                stemp = stemp->slink;
            }
            printf("\n");
            mtemp = mtemp->main_link;
        }
    }
    return SUCCESS;
}