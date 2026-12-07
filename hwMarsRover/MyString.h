// TODO: Implement this header file
#ifndef MYSTRING
#define MYSTRING

#include <iostream>
#include <limits>

class MyString 
{
    char* mystring;
    size_t _size;
    size_t _capacity;
    // char terminator = '\0'; do i need this

public:
    // CONSTRUCTORS
    MyString();
    MyString(const MyString& str); // copy
    MyString(const char* str); // c-string  //how do i set the size and cap

    // DESTRUCTOR
    ~MyString();

    // RESIZE
    void resize(size_t len);

    // GETTERS
    size_t capacity() const noexcept { return _capacity; }
    size_t size() const noexcept { return _size; }
    size_t length() const noexcept { return _size;} //no clue if this is right
    size_t find (const MyString& str, size_t pos = 0) const noexcept;
    bool empty() const noexcept { return _size == 0; }
    const char* data() const noexcept { return mystring; }
    const char& front() const;
    const char& at (size_t pos) const;

    // STRING OPS
    void clear() noexcept { resize(0);}
    MyString& operator= (const MyString& str);
    MyString& operator+= (const MyString& str);
    bool operator== (const MyString& rhs) noexcept;
    MyString operator+ (const MyString& rhs);
};

std::ostream& operator<< (std::ostream& os, const MyString& str);

#endif