#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 100

// Hash table made using 2D array storing strings
char hashTable[N][50];
//Keeps track of whether slot is used or not
//where 1 = filled and 0 = empty
int occupied[N];

// Hash function
int hashFunction(char* word) 
{
    int sum = 0;
    for (int i = 0; word[i] != '\0'; i++) 
	{
        sum += word[i];			//converts characters to ASCII values
    }
    return sum % N;		//used modulo-division method			
}

// Insert word into hash table using linear probing method
void insert(char* word) 
{
    int index = hashFunction(word);		

	int i = 0;
    while (occupied[(index + i) % N] == 1) 
	{
        i++;  // move forward if already occupied
    }

    int newIndex = (index + i) % N;		//empty slot found
    strcpy(hashTable[newIndex], word);	//copy word into that slot
    occupied[newIndex] = 1;		//mark index as filled
    
}

// Search word in hash table
int search(char* word) 
{
    int index = hashFunction(word);
    
    int i = 0;
    while (occupied[(index + i) % N] != 0)	//searches until empty slot is hit
	{
        int currentIndex = (index + i) % N;

        if (strcmp(hashTable[currentIndex], word) == 0)
		{
            return 1; // word found
        }

        i++;
    }    
    
    return 0; // word Not found
}

int main() {
    // Initialize hash table
    for (int i = 0; i < N; i++) 
	{
        occupied[i] = 0;	//sets all slots to empty at start
    }

    // Sample dictionary words
    insert("apple");
    insert("banana");
    insert("orange");
    insert("grape");
    insert("mango");

    char input[50];

    printf("Enter a word to check: ");
    scanf("%s", input);

    if (search(input)) 
	{
        printf("Correct spelling!\n");
    }
	else 
	{
        printf("Spelling error!\n");
    }

    return 0;
}
