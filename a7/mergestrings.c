#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>


/*char* merge(char* s1, char* s2) {
    // base case 1: s1 is empty
    if (strlen(s1) == 0) {
        char* result = (char*)malloc(strlen(s2) + 1);
        if (result) strcpy(result, s2);
        return result;
    }

    // base case 2: s2 is empty
    if (strlen(s2) == 0) {
        char* result = (char*)malloc(strlen(s1) + 1);
        if (result) strcpy(result, s1);
        return result;
    }

    // Find the first space in s1 and s2
    int s1space = strchr(s1, ' ') ? strchr(s1, ' ') - s1 : strlen(s1);
    int s2space = strchr(s2, ' ') ? strchr(s2, ' ') - s2 : strlen(s2);

    // Allocate space for the first words from s1 and s2
    char* s1word = (char*)malloc(s1space + 2); // +2 for space and null terminator
    char* s2word = (char*)malloc(s2space + 2); // +2 for space and null terminator

    // Check allocation success
    if (!s1word || !s2word) {
        free(s1word);
        free(s2word);
        return NULL;
    }

    // Copy words from s1 and s2
    strncpy(s1word, s1, s1space);
    s1word[s1space] = '\0'; // Null terminate

    strncpy(s2word, s2, s2space);
    s2word[s2space] = '\0'; // Null terminate

    // Create the combined current words with a space in between
    char* s1s2comb = (char*)malloc(strlen(s1word) + strlen(s2word) + 2); // +2 for space and null terminator
    if (!s1s2comb) {
        free(s1word);
        free(s2word);
        return NULL;
    }
    strcpy(s1s2comb, s1word);
    strcat(s1s2comb, " ");
    strcat(s1s2comb, s2word);

    // Recurse for the remaining parts of s1 and s2
    char* remaining = merge(s1 + s1space + 1, s2 + s2space + 1);

    // Allocate memory for the final result
    char* result = (char*)malloc(strlen(s1s2comb) + strlen(remaining) + 1);
    if (result) {
        strcpy(result, s1s2comb);
        strcat(result, " ");
        strcat(result, remaining);
    }

    // Free temporary memory
    free(s1word);
    free(s2word);
    free(s1s2comb);
    free(remaining);
    free(s1);
    free(s2);

    return result;
}*/


/*char* mergeHelper(char* result, char* s1, char* s2){
    // base case: s1 and s2 empty
    if (strlen(s1) == 0 && strlen(s2) == 0){
        return result;
    }
    
    // base case: s1 is empty
    if (strlen(s1) == 0 && strlen(s2) > 0){
        result[strlen(result)] = ' ';
        strcat(result, s2);
        return result;
    }
    // base case: s2 is empty
    if (strlen(s2) == 0 && strlen(s1) > 0){
        result[strlen(result)] = ' ';
        strcat(result, s1);
        return result;
    }

    int s1space, s2space;
    // find word in s1
    for (int i = 0; i <= strlen(s1); i++){
        if (s1[i] == ' ' || i == strlen(s1))
            s1space = i;
    }
    // find word in s2
    for (int i = 0; i <= strlen(s2); i++){
        if (s2[i] == ' ' || i == strlen(s2))
            s2space = i;
    }
    // combine s1 word and s2 word

    strncat(result, s1, s1space + 1);
    if (strlen(s1) == s1space)
        s1 += s1space;
    else{
        result[strlen(result)] = ' ';
        s1 += s1space + 1;
    }

    strncat(result, s2, s2space + 1);
    if (strlen(s2) == s2space)
        s2 += s2space;
    else{
        result[strlen(result)] = ' ';
        s2 += s2space + 1;
    }
    
    return mergeHelper(result, s1, s2);
}


char* merge(char* s1, char* s2){
    char* result = calloc((strlen(s1) + strlen(s2) + 100), sizeof(char));
    result[strlen(s1) + strlen(s2)] = '\0';
    return mergeHelper(result, s1, s2);
}*/

// Helper function to merge words from s1 and s2 into result
char* mergeHelper(char* result, const char* s1, const char* s2) {
    // Base case: both s1 and s2 are empty
    if (strlen(s1) == 0 && strlen(s2) == 0) {
        return result;
    }

    // Base case: s1 is empty, append the remaining s2
    if (strlen(s1) == 0) {
        if (strlen(result) > 0) {
            strcat(result, " ");
        }
        strcat(result, s2);
        return result;
    }

    // Base case: s2 is empty, append the remaining s1
    if (strlen(s2) == 0) {
        if (strlen(result) > 0) {
            strcat(result, " ");
        }
        strcat(result, s1);
        return result;
    }

    // Find the first word boundary in s1
    int s1space = 0;
    for (int i = 0; s1[i] != '\0'; i++) {
        if (s1[i] == ' ') {
            s1space = i;
            break;
        }
    }
    // If no space was found, set s1space to the length of s1
    if (s1space == 0) {
        s1space = strlen(s1);
    }

    // Find the first word boundary in s2
    int s2space = 0;
    for (int i = 0; s2[i] != '\0'; i++) {
        if (s2[i] == ' ') {
            s2space = i;
            break;
        }
    }
    // If no space was found, set s2space to the length of s2
    if (s2space == 0) {
        s2space = strlen(s2);
    }

    // Append the first word from s1 to the result
    if (strlen(result) > 0) {
        strcat(result, " ");
    }
    strncat(result, s1, s1space);

    // Append the first word from s2 to the result
    strcat(result, " ");
    strncat(result, s2, s2space);

    // Recursive call for the rest of s1 and s2
    return mergeHelper(result, 
                       s1 + (s1space < strlen(s1) ? s1space + 1 : s1space),
                       s2 + (s2space < strlen(s2) ? s2space + 1 : s2space));
}

// Merge function that initializes the result buffer
char* merge(const char* s1, const char* s2) {
    // Allocate enough space for the result (s1 + s2 length + extra space)
    size_t result_size = strlen(s1) + strlen(s2) + 100; // Adding extra buffer for spaces
    char* result = (char*)calloc(result_size, sizeof(char));

    // Call the helper function
    return mergeHelper(result, s1, s2);
}

/*
int main(void){
    char s1[] = "The brown jumps the dog";
    char s2[] = "quick fox over lazy";
    char *s = merge(s1, s2);
    printf("%s\n", s);
    assert(!strcmp(s, "The quick brown fox jumps over the lazy dog"));
    free(s);
    
    char s3[] = "the brown";
    char s4[] = "quick fox is sleeping today";  
    s = merge(s3,s4);
    printf("%s\n", s);
    assert(!strcmp(s, "the quick brown fox is sleeping today"));
    free(s);
    
    char* s5 = "happy to you";
    char* s6 = "birthday";  
    s = merge(s5,s6);
    printf("%s\n", s);
    assert(!strcmp(s, "happy birthday to you"));
    free(s);

    // New test cases
    
    // Test case 1: Both strings are empty
    char s7[] = "";
    char s8[] = "";
    s = merge(s7, s8);
    printf("%s\n", s);
    assert(!strcmp(s, ""));
    free(s);

    // Test case 2: First string is empty
    char s9[] = "";
    char s10[] = "fox jumps high";
    s = merge(s9, s10);
    printf("%s\n", s);
    assert(!strcmp(s, "fox jumps high"));
    free(s);

    // Test case 3: Second string is empty
    char s11[] = "jumps high";
    char s12[] = "";
    s = merge(s11, s12);
    printf("%s\n", s);
    assert(!strcmp(s, "jumps high"));
    free(s);

    // Test case 4: Single word in each string
    char s13[] = "hello";
    char s14[] = "world";
    s = merge(s13, s14);
    printf("%s\n", s);
    assert(!strcmp(s, "hello world"));
    free(s);

    // Test case 5: Long sentences with multiple words
    char s15[] = "language learning can be fun and challenging";
    char s16[] = "helps connect people across cultures";
    s = merge(s15, s16);
    printf("%s\n", s);
    assert(!strcmp(s, "language helps learning connect can people be across fun cultures and challenging"));
    free(s);

    // Test case 6: First string is much longer than the second
    char s17[] = "a very long string of words that goes on and on";
    char s18[] = "short";
    s = merge(s17, s18);
    printf("%s\n", s);
    assert(!strcmp(s, "a short very long string of words that goes on and on"));
    free(s);

    // Test case 7: Different capitalizations
    char s19[] = "Apples and oranges";
    char s20[] = "bananas grapes pineapples";
    s = merge(s19, s20);
    printf("%s\n", s);
    assert(!strcmp(s, "Apples bananas and grapes oranges pineapples"));
    free(s);

    // Test case 8: Same word order in both strings
    char s21[] = "the quick brown fox";
    char s22[] = "the quick brown fox";
    s = merge(s21, s22);
    printf("%s\n", s);
    assert(!strcmp(s, "the the quick quick brown brown fox fox"));
    free(s);

    return 0;
}
*/