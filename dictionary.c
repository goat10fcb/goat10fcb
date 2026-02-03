// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <strings.h>
#include "dictionary.h"
#include <string.h>
#include <stdio.h>   // 解决 FILE, fopen, fscanf, fclose 的报错
#include <stdlib.h>  // 解决 malloc, free 的报错
#include <string.h>  // 解决 strcpy 的报错

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
const unsigned int N = 40000;

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    int n=hash(word);
    node *cursor=table[n];
    while(cursor!=NULL)
    {
        if (strcasecmp(word, cursor->word)==0)
        {
            return true;
        }
        else
        {
            cursor=cursor->next;
        }
    }
    return false;
}

// Hashes word to a number


unsigned int hash(const char *word)
{
    unsigned long hash=5381;
    int i;

    while((i=*word++))
    {
        hash=tolower(i)+(hash<<5)+hash;
    }

    return hash%N;

}

unsigned int word_count=0;
// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    FILE *source=fopen(dictionary,"r");
    char word[LENGTH+1];
    while (fscanf(source,"%s",word)!=EOF)
    {
        node *n=malloc(sizeof(node));
        strcpy(n->word,word);
        int index = hash(word);
        n->next = table[index];
        table[index] = n;
        word_count++;

    }







    fclose(source);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{

    return word_count;
}

// Unloads dictionary from memory, returning true if successful, else false
void freefunc(node *spot)
{
    while(spot!=NULL)
    {
        node *cursor=spot;
        spot=spot->next;
        free(cursor);
    }
}
bool unload(void)
{
    for (int i=0;i<N;i++)
    {
        freefunc(table[i]);
    }
    return true;
}
