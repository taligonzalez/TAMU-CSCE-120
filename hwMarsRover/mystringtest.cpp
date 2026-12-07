#include <iostream>
#include "MyString.h"
using std::cout, std::endl;


int main()
{
    MyString word("hello");
    MyString other("_peri!");
    MyString together = word + other;
    
    cout << together << endl;
    cout << together.size() << " " << together.capacity() << endl;
}