#include <iostream>
#include <string>
#include "linked_list.h"

using std::cout, std::endl, std::string;

int main()
{
    cout << "delete Hazel" << endl;
    MyList list;
    list.add("Peri", 23);
    list.add("Dale", 42);
    list.add("Dev", 10);
    list.add("Hazel", 10);

    cout << list << endl;

    cout << list.remove("Hazel") << endl;

    cout << list << endl;
}