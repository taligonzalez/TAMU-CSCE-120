# include "linked_list.h"
# include <iostream>
# include <string>

using std::cout, std::endl, std::string, std::ostream;

void MyList::add(const std::string& name, int score) {
    MyNode* newnode = new MyNode(name, score);
    MyNode* tailnode = _tail;

    if (_head == nullptr && _tail == nullptr)
    {
        _head = newnode;
        _tail = newnode;
        _size++;
        return;
    }

    tailnode->next = newnode;
    _tail = newnode;
    ++_size;
}

void MyList::clear() {
    // TODO
    MyNode* deletenode = nullptr;
    MyNode* current = _head;

    while(current != nullptr)
    {
        deletenode = current;
        current = current->next;
        delete deletenode;
    }
    _head = nullptr;
    _tail = nullptr;
    _size = 0;
}

bool MyList::remove(const std::string& name) {
    // TODO
    MyNode* current = _head;
    MyNode* nextnode = current->next;

    while(current != nullptr)
    {
        // -- current -- nextnode
        if(current->name == name)
        {
            if (current == _head)
            {
                _head = nextnode;
                nextnode->prev = nullptr;
                delete current;
                if (_size == 1) _size = 0;
                else --_size;
                return true;
            }
            else if (current == _tail)
            {
                _tail = current->prev;
                nextnode->prev = nullptr;
                delete current;
                if (_size == 1) _size = 0;
                else --_size;
                return true;
            }
            else
            {
                nextnode->prev = current->prev;
                delete current;
                if (_size == 1) _size = 0;
                else --_size;
                return true;
            }
        }
        // previous = current;
        current = current->next;
        if (nextnode == _tail || nextnode == nullptr) nextnode = nullptr;
        else nextnode = nextnode->next;
    }

    return false;
}

bool MyList::insert(const std::string& name, int score, size_t index) {
    // TODO
    // MyNode* current = 

    return false;
}

MyList::MyList() : _size(0), _head(nullptr), _tail(nullptr) {}

MyList::~MyList() {
    clear();
}

size_t MyList::size() const {
    return _size;
}

bool MyList::empty() const {
    return _head == nullptr;
}

MyNode* MyList::head() const {
    return _head;
}

ostream& operator<<(ostream& os, const MyList& myList) {
    MyNode* _current = myList.head();
    if (_current == nullptr) {
        os << "<empty>" << endl;
        return os;
    }

    os << "[ " << _current->name << ", " << _current->score << " ]";
    _current = _current->next;
    while (_current != nullptr) {
        os << " --> [ " << _current->name << ", " << _current->score << " ]";
        _current = _current->next;
    }
    
    return os;
}

MyNode::MyNode(const std::string& name, int score) : name{name}, score{score}, next{nullptr}, prev{nullptr} {}
