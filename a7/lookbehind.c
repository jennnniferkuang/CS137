#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

/*
void removeSub(char* str, int start, int len){
    int strLen = strlen(str);
    for (int i = start; i < strLen - len; i++){
        str[i] = str[i + len];
    }
    str[strLen - len] = '\0';
    free(str + (strLen - len));
}


void lookBehind(const char* check, const char* s_sub, char* word) {
    int checkLen = strlen(check);
    int subLen = strlen(s_sub);
    int wordLen = strlen(word);

    int i = 0;
    while (i <= wordLen - checkLen){
        char *curr = malloc(sizeof(char)*checkLen);
        strncpy(curr, word + i, checkLen);
        if (strcmp(curr, check) == 0 && (i <= wordLen - subLen) ){
            char *following = malloc(sizeof(char)*subLen);
            strncpy(following, word + i + 1, subLen);
            while ((i >= checkLen) && (strcmp(following, s_sub) == 0)){
                removeSub(word, i + 1, subLen);
                wordLen -= subLen;
                free(following);
                following = malloc(sizeof(char)*subLen);
                strncpy(following, word, subLen);
            }
            i++;
            free(following);
        }
        else
            i++;
        free(curr);
    }
}
*/


void removeSub(char* str, int start, int len) {
    int strLen = strlen(str);

    // Shift characters to remove the substring
    for (int i = start; i <= strLen - len; i++) {
        str[i] = str[i + len];
    }
    // Null-terminate the updated string
    str[strLen - len] = '\0';
}

void lookBehind(const char* check, const char* s_sub, char* word) {
    int checkLen = strlen(check);
    int subLen = strlen(s_sub);
    int wordLen = strlen(word);

    int i = 0;
    while (i <= wordLen - subLen) {
        // Check if `s_sub` is found at position `i`
        if (strncmp(word + i, s_sub, subLen) == 0) {
            // Check if `check` precedes `s_sub`
            if (i >= checkLen && strncmp(word + i - checkLen, check, checkLen) == 0) {
                // Remove `s_sub` using the updated removeSub function
                removeSub(word, i, subLen);
                wordLen -= subLen;
                // Move back to re-check for further occurrences
                i = (i >= checkLen) ? i - checkLen : 0;
            } else {
                // Move to the next character if `check` does not match
                i++;
            }
        } else {
            // Move to the next character if `s_sub` does not match
            i++;
        }
    }
}

/*
int main(void){
    
    char word[] = "foo bar loop hoop" ;
    lookBehind("l", "oo", word);
    assert(0==strcmp("foo bar lp hoop", word));
	lookBehind("o", "o", word);
    assert(0==strcmp("fo bar lp hop", word));
    
    char word3[] = "CS137137" ;
    lookBehind("CS", "137", word3);
    assert(0==strcmp("CS", word3));
    char word3b[] = "CS137 137" ;
    lookBehind("CS", "137", word3b);
    assert(0==strcmp("CS 137", word3b));
    
    char word4[] = "111111" ;
    lookBehind("1", "1", word4);
    assert(0==strcmp("1", word4));

    char word5[] = "wow" ;
    lookBehind("", "w", word5);
    assert(0==strcmp("o", word5));
    
    return 0;
}
*/