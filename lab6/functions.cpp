#include <iostream>
#include "functions.h"
using namespace std;

void function_one(int i, int& j) {
	i += 2;
    j += 1;
}

void function_two(example& ex) {
    ex.value += 1;
}

void function_three(int* k, int& l) {
    *k += 1;
    l += 1;
}

void function_four(int arr[],  unsigned int sizearr, int& low, int& high) {
    low = arr[0] + 2;
    high = arr[0] + 2;

    for (unsigned int i = 0; i < sizearr; i++)
    {
        arr[i] += 2;
        if (arr[i] < low)
        {
            low = arr[i];
        }
        if (arr[i] > high)
        {
            high = arr[i];
        }
    }
}