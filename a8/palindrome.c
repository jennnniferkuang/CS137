#include <stdio.h>
#include <string.h>
#include <assert.h>

// assume that the input string has at most 1000 characters (so you can define a fixed array).

// Function to check if it is possible to rearrange the characters to form a palindrome
void canFormPalindrome(char *str) {
    // check if each character has an even number of occurences
    // and only one or no character with an odd number of occurences
    // use ascii to index into array?
    // ascii of a is 97

    int occ[26] = {0};
    for(int i = 0; i < strlen(str); i++)
        occ[str[i]-97]++;

    int oddCount = 0;
    for(int i = 0; i < 26; i++){
        if (occ[i] % 2 == 1)
            oddCount++;
    }

    if ((oddCount >= 1 && strlen(str) % 2 == 0) || oddCount > 1)
        printf("NO\n");
    else
        printf("YES\n");
}
 
/*
//Do not change this part for testing. Do not submit it.
int main() {
    char inputString[1001];  // you can make it bigger if you want to test longer strings
 
    // Read the input string
    printf("Enter a string of lowercase characters: ");
    scanf("%1000s", inputString);
 
    // Check if it is possible to rearrange the characters to form a palindrome
    canFormPalindrome(inputString);
 
    return 0;
}*/

