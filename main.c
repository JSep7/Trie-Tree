/* COP 3502C Programming Assignment 6
This program is written by: Jaime Sepulveda */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXSIZE 2000000

typedef struct trie {
    int nodeFrequency; // Similar to count
    int maxChild; // Current max frequency of child node
    int sumF; // Sum of frequencies for which this string is a prefix of words in the dictionary
    struct trie *next[26];
}trie;

//This function will malloc the right space and initialize the variables
trie* initTrie(){
    trie* tree = (trie*)malloc(sizeof(trie));
    tree->nodeFrequency = 0;
    tree->maxChild = 0;
    tree->sumF = 0;

    //Loops through all the letters
    for (int i = 0; i < 26; i++)
    {
        tree->next[i] = NULL;
    }

    return tree;
}

// Insert function from the lecture modified to insert and update the max
void insert(trie* tree, char* word, int f, int k, int length) { // Sidenote: best case for insert is O(k) worst O(k)
    tree->sumF += f;

    if (k == length)
    {
        // Count of this word
        tree->nodeFrequency += f;
        return;
    }

    // Traversing through the trie to get the index
    int nextIdx = word[k] - 'a';

    if (tree->next[nextIdx] == NULL)
    {
        // Make it NULL point c to that node
        tree->next[nextIdx] = initTrie();
    }

    // Check if next is greater
    // Keep the max of (current node max or the new childs freq)
    int temp = tree->next[nextIdx]->sumF + f; // 40 + 25
    //Only want to update if temp is > tree->max
    if (temp > tree->maxChild)
    {
        tree->maxChild = temp;
    }


    // Recursive call goes to the next index and then increase K tracker
    insert(tree->next[nextIdx], word, f, k + 1, length);
}

// Queries the trie to find the char with max frequency
char* query(trie* tree, char* word, int k, int length) {
    int saved = 0; // Flag to track position in array

    if (k == length)
    {
        int count = 0; // Counter for characters

        for (int i = 0; i < 26; i++)
        {
            // If the next index does not equal null and we have the max child freq increment count
            if(tree->next[i] != NULL && tree->next[i]->sumF == tree->maxChild)
            {
                count++;
            }
        }

        // If no char matches max return NULL
        if (count == 0)
        {
            return NULL;
        }

        // Malloc for the result string count + null terminator
        char* winner = (char*)malloc(sizeof(char) * (count + 1));
        winner[count] = '\0';

        // Another for loop that is similar but will populate the winner with characters
        for (int i = 0; i < 26; i++)
        {
            if (tree->next[i] != NULL && tree->next[i]->sumF == tree->maxChild)
            {
                winner[saved++] = (char)('a' + i); // Converts the index to characters
            }
        }
        return winner;
    }

    int nextIdx = word[k] - 'a';

    if (tree->next[nextIdx] == NULL)
    {
        return NULL;
    }

    return query(tree->next[nextIdx], word, k + 1, length);
}

// Free the trie popular at each node
void freeTree(trie* tree) {
    if(tree == NULL)
    {
        return;
    }

    for (int i = 0; i < 26; i++)
    {
        if (tree->next[i] != NULL)
        {
            freeTree(tree->next[i]);
        }
    }
    free(tree);
}

int main(void) {

    // Initialize the tree
    trie* tree = initTrie();
    int cmd;
    int choice;

    scanf("%d", &cmd);

    // Scan for commands either 1 or 2
    for (int i = 0; i < cmd; i++)
    {
        scanf("%d", &choice);
        // If the choice it 1 we want to scan for the word and frequency and then call the insert function
        if (choice == 1)
        {
            char word[MAXSIZE + 1];
            int f; //frequency
            scanf("%s %d", word, &f);
            int len = strlen(word);
            int k = 0;

            insert(tree, word, f, k, len);
        }

        // If the choice is 2 we want to scan for the word and set the winner to equal what the query will return
        else if (choice == 2)
        {
            char word[MAXSIZE + 1];
            scanf("%s", word);
            int len = strlen(word);
            int k = 0;
            char* winner = query(tree, word, k, len);
            if (winner != NULL)
            {
                printf("%s\n", winner);
                free(winner); // Properly frees winner because it was malloced
            }
            else
            {
                printf("unrecognized prefix\n");
            }
        }
    }

    freeTree(tree);
    return 0;
}
