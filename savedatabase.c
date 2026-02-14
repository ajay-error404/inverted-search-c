#include"main.h"

Status save_database(Hash_t arr[])
{
    char save_file[50]; // file name to store the data
    printf("Enter File name : ");
    scanf(" %49s", save_file);

    char *ext = strrchr(save_file, '.');
    if(ext == NULL  || (strcmp(ext, ".txt") != 0))
    {
        printf("\n🛑File is not in .txt format🛑\n");
        return FAILURE;
    }

    FILE *fp = fopen(save_file, "w");
    if(fp == NULL)
    {
        printf("Error 🛑\n");
        return FAILURE;
    }

    // fprintf(fp, "-------------------------------DATA BASE-----------------------------------\n");
    // fprintf(fp, "___________________________________________________________________________\n");
    // fprintf(fp,"%-6s %-15s %-12s %-15s %-10s\n","INDEX","WORD","FILE_COUNT","FILE_NAME","WORD_COUNT");
    // fprintf(fp, "---------------------------------------------------------------------------\n");
    for(int i=0 ; i<27 ; i++)
    {
        if((arr[i].link) == NULL)
        {
            continue;
        }
        M_node *mtemp = arr[i].link;
        while(mtemp)
        {
            S_node *stemp = mtemp->sub_link;
            int flag = 1;

            // write in the given file
            while(stemp)
            {
                if(flag)
                {
                    fprintf(fp, "#%d;", i);
                    fprintf(fp, "%s;%d;", mtemp->word, mtemp->file_count);
                    //fprintf(fp,"%-6d %-15s %-12d %-15s %-10d\n", arr[i].index, mtemp->word, mtemp->file_count,stemp->filename, stemp->word_count);

                    flag = 0;
                }
                fprintf(fp, "%s;%d;", stemp->filename, stemp->word_count);
                //fprintf(fp,"%-6s %-15s %-12s %-15s %-10d\n", "", "", "",stemp->filename, stemp->word_count);
                stemp = stemp->slink;
            }
            fprintf(fp, "#\n");
            //fprintf(fp, "\n");
            mtemp = mtemp->main_link;
        }
    }
    fclose(fp);
    return SUCCESS;
}