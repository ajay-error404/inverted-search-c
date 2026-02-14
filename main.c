/*
-----Description-----
    Name        : Inverted Search Project
    Date        : 25-01-2026
    AUTHOR      : AJAY KRISHNA M U

    Project Description     :
        Store words by index in database, display database, search words , save the database into a file, can add additional 
        file to store the words in database.
*/

#include "main.h"

int main(int argc, char *argv[])
{
    // check for the command line arguments passed
    if(argc < 2)
    {
        printf("Input file missing\n");
        return FAILURE;
    }
    // linked list initialise for storing  file name
    Flist *head = NULL;
    if(validation(argc, argv, &head) == FAILURE)
    {
        printf("Validation Failed\n");
        return FAILURE;
    }
    // hash table for initialisation
    Hash_t arr[27];
    for(int i=0 ; i<27 ; i++)
    {
        arr[i].index = i;
        arr[i].link = NULL;
    }

    // flag for check creation of database
    int creat_dp = 0;

    while(1)
    {
        printf("\n1. Create Database\n2. Display Database\n3. Search Database\n4. Save Database\n5. Update Database\n6. Exit");
        char ch;
        printf("\nEnter your choice : ");
        scanf(" %c", &ch);
        switch (ch)
        {
        case '1':
            if(creat_dp)
            {
                printf("Data base Already Created 🛑\n");
                break;
            }
                
            if(create_database(arr, head) == SUCCESS)
            {
                creat_dp = 1;
                printf("Database Created ✅\n");
            }
            else
            {
                printf("Database creation Failed 🛑\n");
            }
            break;
        case '2':
            if(!creat_dp)
            {
                printf("Data base is Empty 🛑\n");
                break;
            }
            display_database(arr);
            break;
        case '3':
            if(!creat_dp)
            {
                printf("Data base is Empty 🛑\n");
                break;
            }
            search_database(arr);
            break;
        case '4':
            if(!creat_dp)
            {
                printf("Data base is Empty 🛑\n");
                break;
            }
            if(save_database(arr) == SUCCESS)
            {
                printf("Database Saved ✅\n");
            }
            else
            {
                printf("Database saving Failed 🛑\n");
            }
            break;
        case '5':
            if(creat_dp)
            {
                printf("Data base is already Created 🛑\n");
                break;
            }
            if(update_database(arr) == SUCCESS)
            {
                printf("Database Updated ✅\n");
                creat_dp = 1;
            }
            else
            {
                printf("Database updation Failed 🛑\n");
            }
            break;
        case '6':
            printf("Exiting...\n");
            return 0;
            break;
        default:
            printf("Invalid Choice\n");
            break;
        }
        
    }
        
    return 0;
}