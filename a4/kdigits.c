#include <stdio.h>

typedef long long int ll;

//sorts from smallest to largest
void bubbleSort(int arr[20]){
    int swap = 1;
    while(swap == 1){
        swap = 0;
        for (int i = 0; i < (20 - 1); i++){
            if (arr[i] > arr[i+1]){
                int temp = arr[i];
                arr[i] = arr[i+1];
                arr[i+1] = temp;
                swap = 1;
            }
        }
    }
} // end bubbleSort

// converts each digit in n to an element in arr
void toArray(int arr[20], ll n){
    int i = 0;
    while(n > 0){
        arr[i] = n%10;
        n /= 10;
        i++;
    }
} // end toArray

// converts each element in arr to a digit in n
ll toInt(int arr[20]){
    ll n = 0;
    for (int i = 0; i < 20; i++){
        if (arr[i] > 0){
            n *= 10;
            n += arr[i];
        }
    }
    return n;
} // end toInt

// main removekdigits method
int removekdigits(ll n, int k){
    // initialize array
    int arr[20];
    for (int i = 0; i < 20; i++)
        arr[i] = 0;
    toArray(arr, n);
    // sort and find large
    bubbleSort(arr);
    // remove last k elements from arr
    for (int i = 20 - 1; i >= (20 - k); i--)
        arr[i] = 0;
    // convert back to integer and return
    return toInt(arr);
}

/*
int main(void){
    int n = removekdigits(1, 1);
    printf("%d", n);
    int m = removekdigits(6839581, 2);
    printf("%d", m);
}
*/