
#include "vlinteger.h"
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>


struct linteger *vlintegerCreate(void){
	struct linteger *t1 = malloc(sizeof(struct linteger));
	t1->arr = NULL;
	t1->length = 0;	// no values in t1.
	return t1;
}

void vlintegerPrint(struct linteger *t1){
	printf("length=%d\n", t1->length);
	for (int i = 0; i < t1->length; ++i)
	{
		printf("%d", t1->arr[i]);
	}
	printf("\n");
}

void vlintegerDestroy(struct linteger *t1){
	if (t1)
	{
		free(t1->arr);	// free the inside array first
		free(t1);	// then free the structure
	}
}

void vlintegerRead(struct linteger *t1){	
	int i = 0, dig;
	t1->arr = malloc(10 * sizeof(int));
	int capacity = 10;

	while (scanf("%d", &dig))
	{
		if (i >= capacity) {
			capacity *= 2;
			t1->arr = realloc(t1->arr, capacity * sizeof(int));
		}
		t1->arr[i] = dig;
		i++;
	}
	t1->length = i;
}

struct linteger *vlintegerAdd(struct linteger *t1, struct linteger *t2){		
	struct linteger *topT, *botT, *sum = vlintegerCreate();
	if (t1->length >= t2->length) {
		topT = t1;
		botT = t2;
		sum->length = t1->length + 1;
	} else {
		topT = t2;
		botT = t1;
		sum->length = t2->length + 1;
	}

	sum->arr = calloc(sum->length, sizeof(int));

	int carry = 0;
	int sI = sum->length - 1;
	int tI = topT->length - 1;
	int bI = botT->length - 1;

	while (bI >= 0) {
		sum->arr[sI] = topT->arr[tI] + botT->arr[bI] + carry;
		carry = 0;
		if (sum->arr[sI] >= 10) {
			sum->arr[sI] -= 10;
			carry = 1;
		}
		sI--;
		tI--;
		bI--;
	}
	// remaining digits in topT
	while (tI >= 0) {
		sum->arr[sI] = topT->arr[tI] + carry;
		carry = 0;
		if (sum->arr[sI] >= 10) {
			sum->arr[sI] -= 10;
			carry = 1;
		}
		sI--;
		tI--;
	}
	if (carry == 1) {
		sum->arr[sI] = carry;
	} 
	// Remove the leading zero if no carry
	else {
		struct linteger *noCarry = vlintegerCreate();
		noCarry->arr = malloc((sum->length-1)*sizeof(int));
		noCarry->length = sum->length-1;
		for (int i = 1; i < sum->length; i++)
			noCarry->arr[i-1] = sum->arr[i];
		vlintegerDestroy(sum);
		sum = noCarry;
	}
	return sum;
}
