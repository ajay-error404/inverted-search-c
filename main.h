#ifndef MAIN_H
#define MAIN_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// ----- structure for file
typedef struct node
{
	char filename[50];
	struct node *link; 
}Flist;
 // -----  status;
typedef enum
{
    SUCCESS,
    FAILURE
}Status;
// ------- subnode
typedef struct s_node
{
    int word_count;
    char filename[50];
    struct s_node *slink;
}S_node;
// ------- mainnode
typedef struct m_node
{
    int file_count;
    char word[50];
    S_node *sub_link;
    struct m_node *main_link;
}M_node;
// ------ hash table
typedef struct hash_t
{
    int index;
    M_node *link;
}Hash_t;

// validation of the input file
Status validation(int argc, char *argv[], Flist **head);
// insert the file to linked list
Status insert_at_last_file(char *file_name, Flist **head);
// creation of database
Status create_database(Hash_t arr[], Flist *head);
// upload words to database
Status upload_to_database(int index, char *word, Hash_t arr[], char *filename);
// display database
Status display_database(Hash_t arr[]);
// search words in databse
Status search_database(Hash_t arr[]);
// save database to file
Status save_database(Hash_t arr[]);
// update the database
Status update_database(Hash_t arr[]);
#endif