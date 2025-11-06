#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Person{
    int id;
    int speed;
    struct Person* next;
}Person;


Person updatePerson(int id, int speed) {
    Person* updated = malloc(sizeof(Person));
    updated->id = id;
    updated->speed = speed;
    updated->next = NULL;
    Person result = *updated;
    free(updated);
    return result;
}


void addPerson(Person** start, Person* new) {
    if (*start == NULL) {
        *start = new;
        new->next = new;
        return;
    }
    Person* curr = *start;
    while (curr->next != *start) {
        curr = curr->next;
    }
    curr->next = new;
    new->next = *start;
}


void elimPerson(Person** start, Person* p) {
    if (*start == p && (*start)->next == p) {
        free(p);
        *start = NULL;
        return;
    }
    Person* curr = *start;
    while (curr->next != p) {
        curr = curr->next;
    }
    curr->next = p->next;
    if (*start == p) {
        *start = p->next;
    }
    free(p);
}


Person* playMove(Person* P) {
    Person* curr = P->next;
    for (int i = 0; i < P->id; i++) {
        if (curr->id == P->id)
            curr = curr->next;
        printf("%d duck %d\n", P->id, curr->id);
        curr = curr->next;
    }
    if (curr->id == P->id)
        curr = curr->next;
    printf("%d goose! %d\n", P->id, curr->id);

    if (curr->speed >= P->speed) {
        elimPerson(&P, P);
        return curr;
    } else {
        elimPerson(&P, curr);
        return P;
    }
}


Person* play(Person* start) {
    while (start && start->next != start) {
        start = playMove(start);
    }
    printf("winner! %d\n", start->id);
    return start;
}

/*
int main(){
    int p, s;

    // List of people
    Person* lop = NULL;

    // Read in participants
    while (scanf("%d %d", &p, &s) == 2){
        Person* np = (Person*)malloc(sizeof(Person));
        *np = updatePerson(p, s);
        addPerson(&lop, np);
    }

    Person* winner = play(lop);
    free(winner);
}
*/