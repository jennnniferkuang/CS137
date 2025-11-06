#include <stdio.h>
#include <assert.h>

typedef struct Point{
	int x;
	int y;
} point;

typedef struct Rectangle {
   point bottomLeft;
   int width;
   int height;
} rectangle;

int max(int a, int b){
	if (a >= b)
		return a;
	return b;
}

int min(int a, int b){
	if (a >= b)
		return b;
	return a;
}

rectangle intersection(rectangle rects[], int n){
	point r1BL = {rects[0].bottomLeft.x, rects[0].bottomLeft.y};
	point r1TR = {rects[0].bottomLeft.x + rects[0].width, rects[0].bottomLeft.y + rects[0].height};
	point r2BL, r2TR;
	rectangle overlap;

	for (int i = 1; i < n; i++){
		r2BL = (point){rects[i].bottomLeft.x, rects[i].bottomLeft.y};
		r2TR = (point){rects[i].bottomLeft.x + rects[i].width, rects[i].bottomLeft.y + rects[i].height};

		int xMidL, xMidR, yMidB, yMidT;

		// if sides touching |1||2|
		if (r1BL.x == r2TR.x){
			xMidL = r1BL.x;
			xMidR = r1BL.x;
		}
		// if sides touching |2||1|
		else if (r2BL.x == r1TR.x){
			xMidL = r2BL.x;
			xMidR = r2BL.x;
		}
		else{
			// find mid using max of bottomleftx
			xMidL = max(r1BL.x, r2BL.x);
		
			// if inside, then find min of toprightx
			if ((r1BL.x < xMidL && xMidL <= r1TR.x) || (r2BL.x < xMidL && xMidL <= r2TR.x))
				xMidR = min(r1TR.x, r2TR.x);
			else
				return (rectangle){{0, 0}, 0, 0};
		}

		// if sides touching |1||2|
		if (r1BL.y == r2TR.y){
			yMidB = r1BL.y;
			yMidT = r1BL.y;
		}
		// if sides touching |2||1|
		else if (r2BL.y == r1TR.y){
			yMidB = r2BL.y;
			yMidT = r2BL.y;
		}
		else{
			// same with y
			yMidB = max(r1BL.y, r2BL.y);
			// if sides touching
			if ((r1BL.y == yMidB == r2TR.y) || (r2BL.y == yMidB == r1TR.y))
				yMidT = yMidB;
			// if inside, then find min of toprighty
			else if ((r1BL.y < yMidB && yMidB <= r1TR.y) || (r2BL.y < yMidB && yMidB <= r2TR.y))
				yMidT = min(r1TR.y, r2TR.y);
			else
				return (rectangle){{0, 0}, 0, 0};
		}

		r1BL = (point){xMidL, yMidB};
		r1TR = (point){xMidR, yMidT};
		//printf("%d, %d, %d, %d\n", xMidL, yMidB, xMidR, yMidT);
	}
	return (rectangle){{r1BL.x, r1BL.y}, r1TR.x-r1BL.x, r1TR.y-r1BL.y};
}
/*
int main(){
	
	rectangle result;

	rectangle r = {{2,6},3,4};
	rectangle s = {{0,7},7,1};
	rectangle t = {{3,5},1,6};
	rectangle u = {{5,6},3,4};
	
	// Test 1
	rectangle rects1[2] = {r, s};
	result = intersection(rects1, 2);
	
	assert(result.bottomLeft.x == 2);
	assert(result.bottomLeft.y == 7);
	assert(result.width == 3);
	assert(result.height == 1);
	

	// Test 2
	rectangle rects2[3] = {r, s, t};
	result = intersection(rects2, 3);
	assert(result.bottomLeft.x == 3);
	assert(result.bottomLeft.y == 7);
	assert(result.width == 1);
	assert(result.height == 1);
	
	
	// Test 3
	rectangle rects3[4] = {r, s, t, u};
	result = intersection(rects3, 4);
	assert(result.bottomLeft.x == 0);
	assert(result.bottomLeft.y == 0);
	assert(result.width == 0);
	assert(result.height == 0);

	rectangle v = {{5, 6}, 1, 4};
	rectangle rects4[2] = {r, v};
	result = intersection(rects4, 2);
	printf("%d, %d, %d, %d\n", result.bottomLeft.x, result.bottomLeft.y, result.width, result.height);
	assert(result.bottomLeft.x == 5);
	assert(result.bottomLeft.y == 6);
	assert(result.width == 0);
	assert(result.height == 4);

	return 0;
}
*/