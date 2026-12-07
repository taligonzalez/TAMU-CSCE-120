
// TODO: Implement this source file
#include "MyString.h"
#include <iostream>
using std::cout, std::endl;

// CONSTRUCTORS
MyString::MyString()
:mystring(new char[1]), _size(0), _capacity(1) {}

MyString::MyString(const MyString& str)
: mystring(new char[str._capacity]), _size(str._size), _capacity(str._capacity)
{
    for (unsigned int i = 0; i < _capacity; i++)
    {
        mystring[i] = str.mystring[i];
    }
}

MyString::MyString(const char* str)
:mystring(nullptr), _size(0), _capacity(1) 
{
    int i = 0;
    while (str[i] != '\0')
    {
        i++;
    }
    i++; //null terminator

    mystring = new char[i];
    _size = i - 1;
    _capacity = i;

    for (unsigned int j = 0; j < _capacity; j++)
    {
        mystring[j] = str[j];
    }
}


// DESTRUCTOR
MyString::~MyString()
{
    delete[] mystring;
}


// RESIZE
void MyString::resize(size_t len)
{
    if (len == 0)
    {
        delete[] mystring;

        mystring = new char[1];
        mystring[0] = '\0';
        _size = 0;
        _capacity = 1;
    }
    else
    {
        // allocate new memory
        char* temp = new char[len+1];

         // copy values
        if (len > _size)
        {
            for (unsigned int i = 0; i < _size; i++)
            {
                temp[i] = mystring[i];
            }
            temp[len] = '\0';
        }
        else
        {
            for (unsigned int i = 0; i < len; i++)
            {
                temp[i] = mystring[i];
            }
            temp[len] = '\0';
        }

        // delete old memory
        delete[] mystring;

        // update values
        mystring = temp;
        _capacity = len+1;
    }
}


// GETTERS
const char& MyString::front() const
{
    if (_size == 0)
    {
        std::invalid_argument(".front : empty string");
    }
    return mystring[0];
}

const char& MyString::at (size_t pos) const
{
    if (pos >= _size)
    {
        throw std::out_of_range("BOUNDS CHECK: INDEX >= SIZE");
    }
    return mystring[pos];
}
 
size_t MyString::find (const MyString& str, size_t pos) const noexcept
{
    size_t index = -1;
    size_t count = 0;
    unsigned int new_i = 0;

    for (unsigned int i = pos; i < _capacity; i++)
    {
        new_i = i;
        if (mystring[i] == str.mystring[0])
        {
            for(unsigned int j = 0; j < str._size; j++)
            {
                if(str.mystring[j] != mystring[new_i])
                {
                    break;
                }
                count++;
                ++new_i;
            }
            if (count != str._size) break;
            else
            {
                return i;
            }
        }
    }
    return index;
}


// STRING OPS
MyString& MyString::operator= (const MyString& str)
{
    // check self assignment
    if(this != &str){
        this->_size = str._size;
        this->_capacity = str._capacity;

        // clear out old string and make a new one
        delete[] mystring;
        this->mystring = new char[str._capacity];

        for (unsigned int i = 0; i < str._capacity; i++)
        {
            this->mystring[i] = str.mystring[i];
        }
    }

    return *this;
}

MyString& MyString::operator+= (const MyString& str)
{
    size_t total_size = str._size + _size;
    size_t total_capacity = str._size + _size + 1;

    resize(total_capacity);
    size_t j = 0;
    for(unsigned int i = _size; i < total_capacity; i++)
    {
        this->mystring[i] = str.mystring[j];
        j++;
    }
    this->_size = total_size;
    this->_capacity = total_capacity;
    return *this;
}

std::ostream& operator<< (std::ostream& os, const MyString& str)
{
    for (unsigned int i = 0; i < str.size(); i++)
    {
        os << str.data()[i];
    }
    return os;
}

bool MyString::operator== (const MyString& rhs) noexcept
{
    bool checkequal = false;

    if (_size != rhs._size) return checkequal;

    for (unsigned int i = 0; i < _size; i++)
    {
        if (mystring[i] != rhs.mystring[i]) return checkequal;
    }

    checkequal = true;
    return checkequal;
}


MyString MyString::operator+ (const MyString& rhs) // NOT WORKING
{
    size_t total_size = rhs._size + _size;
    size_t total_capacity = rhs._size + _size + 1;

    resize(total_capacity);
    size_t j = 0;
    for(unsigned int i = _size; i < total_capacity; i++)
    {
        this->mystring[i] = rhs.mystring[j];
        j++;
    }
    this->_size = total_size;
    this->_capacity = total_capacity;
    return *this;
}
