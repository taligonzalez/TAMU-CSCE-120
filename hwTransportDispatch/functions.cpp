#include <iostream>
#include <sstream>
#include <limits>
#include "functions.h"

using std::cout, std::cin, std::endl, std::exception, std::invalid_argument; 
using std::getline, std::string;

int mapping (string loc) {
            int num = 0;
            if (loc == "Boston") num = 1;
            else if (loc == "Hartford") num = 2;
            else if (loc == "NewYork") num = 3;
            else if (loc == "Philadelphia") num = 4;
            else if (loc == "Baltimore") num = 5;
            else if (loc == "WashingtonDC") num = 6;
            else if (loc == "Pittsburgh") num = 7;
            else if (loc == "Cleveland") num = 8;
            else if (loc == "Detroit") num = 9;
            else if (loc == "Chicago") num = 10;
            else if (loc == "Indianapolis") num = 11;
            else if (loc == "Nashville") num = 12;
            else if (loc == "Atlanta") num = 13;
            else if (loc == "Houston") num = 14;
            else if (loc == "Austin") num = 15;
            else if (loc == "Dallas") num = 16;
            else if (loc == "Denver") num = 17;
            else if (loc == "Albuquerque") num = 18;
            else if (loc == "Phoenix") num = 19;
            else if (loc == "Sacramento") num = 20;
            else {
                try { throw invalid_argument("Undefined location"); } 
                catch (std::invalid_argument const& e) { cout << e.what() << endl; } 
            }
            return num;
}

string rev_mapping (int num) {
            string loc;
            switch (num)
            {
            case 1: { loc = "Boston"; break; }
            case 2: { loc = "Hartford"; break; }
            case 3: { loc = "NewYork"; break; }
            case 4: { loc = "Philadelphia"; break; } 
            case 5: { loc = "Baltimore"; break; }
            case 6: { loc = "WashingtonDC"; break; }
            case 7: { loc = "Pittsburgh"; break; }
            case 8: { loc = "Cleveland"; break ; }
            case 9: { loc = "Detroit"; break; }
            case 10: { loc = "Chicago"; break; }
            case 11: { loc = "Indianapolis"; break; }
            case 12: { loc = "Nashville"; break; }
            case 13: { loc = "Atlanta"; break; }
            case 14: { loc = "Houston"; break; }
            case 15: { loc = "Austin"; break; }
            case 16: { loc = "Dallas"; break; }
            case 17: { loc = "Denver"; break; }
            case 18: { loc = "Albuquerque"; break; }
            case 19: { loc = "Phoenix"; break; }
            case 20: { loc = "Sacramento"; break; }
            default: { loc = "undefined"; break;}
            }            
            if (loc == "undefined") {
                try { throw invalid_argument("Undefined location"); } 
                catch (std::invalid_argument const& e) { cout << e.what() << endl; } 
            }
            return loc;
}

void get_op(const string& line, string* operation) {
    std::istringstream sin(line);
    sin >> *operation;
    if (sin.fail()) {
        sin.clear();
        sin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        *operation = "ignore";
    }
}

void get_loc(const string& line, string* location) {
    std::istringstream sin(line);
    sin >> *location;
    if (sin.fail()) {
        sin.clear();
        sin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

void print_inst_1() {
    cout << "*** enter operation: push <location> | insert <location> | delete <location> | pop | clear | print | locations | quit" << endl;
    cout << "*** enter location from above list on next line" << endl;
    cout << "*** enter an empty line to end input" << endl;
    cout << "***" << endl;
    cout << "*** WARNING: push operation pushes location in push order without any location ordering" << endl;
    cout << "***" << endl;
}

void print_inst_2() {
    cout << "*** Locations: Boston | Hartford | NewYork | Philadelphia | Baltimore | WashingtonDC | Pittsburgh | Cleveland | Detroit | Chicago | " << endl;
    cout << "*** Indianapolis | Nashville | Atlanta | Houston | Dallas | Austin | Denver | Albuquerque | Phoenix | Sacramento" << endl;
    cout << "*** .... you can repeat this list anytime at prompt by typing locations ...." << endl;
    cout << "***" << endl;   
}

void print_inst_3() {
    cout << endl;
    cout << "next" << endl;
}

node::node (int arg_val, node *ptr = nullptr) {
            this->value = arg_val;
            this->ptr = ptr;    
}

// HOMEWORK
int node::getvalue () { return this->value; }
node *node::getptr () { return this->ptr; }

// HOMEWORK
void node::setptr (node *ptr) { this->ptr = ptr; }
void node::setvalue (int value) { this->value = value; }

//LinkedList constructor
LinkedList::LinkedList () : headptr(nullptr) {
            this->headptr = nullptr;
}

// HOMEWORK
LinkedList::~LinkedList () {
    // MAKE DELETE NODE
    node* deletenode = nullptr;

    // TRAVERSE
    node* traverse = headptr;

    while(traverse != nullptr)
    {
        deletenode = traverse;
        traverse = traverse->getptr();
        delete deletenode;
    } 
    headptr = nullptr;
}

// HOMEWORK
LinkedList::LinkedList (const LinkedList& object)
: headptr(nullptr){
    if (object.headptr == nullptr)
    {
        headptr = nullptr;
    }
    else
    {
        node* objtraverse = object.headptr;
        int objvalue = object.headptr->getvalue();

        node* copynode = new node(objvalue, nullptr);
        headptr = copynode;


        while(objtraverse->getptr() != nullptr)
        {
            objtraverse = objtraverse->getptr();
            objvalue = objtraverse->getvalue();

            node* nextnode = new node(objvalue, nullptr);
            copynode->setptr(nextnode);
            copynode = copynode->getptr();
        }

    }
}

// HOMEWORK
LinkedList& LinkedList::operator=(const LinkedList &object) {
    if (this != &object)
    {
        //delete
        node* deletenode = nullptr;
        node* current = headptr;

        while(current != nullptr)
        {
            deletenode = current;
            current = current->getptr();
            delete deletenode;
        }
        headptr = nullptr;

        //reallocate memory
        if (object.headptr == nullptr)
        {
            headptr = nullptr;
        }
        else
        {
            node* objtraverse = object.headptr;
            int objvalue = object.headptr->getvalue();

            node* copynode = new node(objvalue, nullptr);
            headptr = copynode;


            while(objtraverse->getptr() != nullptr)
            {
                objtraverse = objtraverse->getptr();
                objvalue = objtraverse->getvalue();

                node* nextnode = new node(objvalue, nullptr);
                copynode->setptr(nextnode);
                copynode = copynode->getptr();
            }
        }
    }

    return *this;
}

// HOMEWORK
void LinkedList::push (int value) {
    // **newnode -- headptr --
    node* newnode = new node(value, headptr);
    headptr = newnode;
}

// HOMEWORK
int LinkedList::pop () {
    // MAKE POP NODE
    int value_to_remove;
    node* popnode = headptr;

    // IF HEADPTR == NULLPTR THEN ITS AN EMPTY LIST
    if (headptr == nullptr) 
    {
        cout << "Cannot remove elements from empty link list" << endl;
        return -1;
    }

    // UPDATE POINTERS
    // previous **popnode -- nextnode
    value_to_remove = popnode->getvalue();
    headptr = popnode->getptr();

    // DELETE NODE
    delete popnode;

    return value_to_remove;
}

// helper function: print linked list
void LinkedList::printLinkedList () {
    node *curNode = headptr;
    int i=0;
    int reference;
        while (curNode != nullptr) {
            reference = curNode->getvalue();
            cout << rev_mapping(reference) << " -> ";
            curNode = curNode->getptr();
            // this piece of code prevents printing of endless nodes if you have an infinite loop
            // you can delete this if so desired, it doesn't affect functionality
            i++;
            if (i>20) {
                    cout << "Warning: broken linked list possible." << endl;    
                    break;
            }
        }
    cout << endl;
}

// HOMEWORK
int LinkedList::find_closest_less_than(int value) {
    // MAKE TRAVERSAL NODE
    node* traverse = headptr;
    int minval = value;
    int smallestdist = value;
    bool lessthan = false;

    // TRAVERSE
    while (traverse != nullptr)
    {
        if (traverse->getvalue() < value)
        {
            if ((value - traverse->getvalue()) < smallestdist) 
            {
                lessthan = true;
                smallestdist = value - traverse->getvalue();
                minval = traverse->getvalue();
            }
        }
        traverse = traverse->getptr();
    }
    if (!lessthan) minval = 0; // head

    return minval;
}

// HOMEWORK
void LinkedList::insertNode(int value, int reference_value) {
    // MAKE CURRENT NODE
    node* current = headptr;
    // cout << "hello" << endl;
    // TRAVERSE
    while (current != nullptr && current->getvalue() != reference_value)
    {
        current = current->getptr();
    }
    if (current == nullptr || current->getvalue() != reference_value)
    {
        cout << "Trying to add a node at a location that does not exist" << endl;
        return;
    }
    // cout << value << " " << reference_value << endl;

    // INSERT NEW NODE
    node* newnode = new node(value);

    // UPDATE VALUES
    // current -- newnode -- nextnode
    if (current->getptr() == nullptr) newnode->setptr(nullptr);
    else newnode->setptr(current->getptr());
    current->setptr(newnode);
}

// HOMEWORK
void LinkedList::deleteNode(int reference_value) {
   // MAKE PREVIOUS AND CURRENT NODE
   node* previous = nullptr;
   node* current = headptr;

   // check nullptr
   if (current == nullptr)
   {
        cout << "Trying to delete a node that does not exist" << endl;
        return;
   }

   int value = current->getvalue();
   // does not exist and only element
   if (value != reference_value && current->getptr() == nullptr)
   {
        cout << "Trying to delete a node that does not exist" << endl;
        return;
   }

   // TRAVERSE
   while(current != nullptr)
   {
        if (current->getvalue() == reference_value)
        {
            // DELETE CURRENT
            // prevnode -- current -- nextnode
            if (current == headptr) headptr = current->getptr(); // current head
            else if (current->getptr() == nullptr) previous->setptr(nullptr); // current tail
            else previous->setptr(current->getptr());

            delete current;
            return;
        }
        previous = current;
        current = current->getptr();
        // value = previous->getptr()->getvalue();
   }

   cout << "Trying to delete a node that does not exist" << endl;
   return;
}

// helper function: Is the link list empty?
bool LinkedList::link_list_empty() {
    if (this->headptr == nullptr) {return true;}
        else {return false;}
}

// function for unit test, do not change
int LinkedList::obtain_value_head () {
    node *curNode = headptr;
    return curNode->getvalue();
}

// function for unit test, do not change
int LinkedList::obtain_value_node (int steps) {
    node *curNode = headptr;
    for (int i = 0; i < steps; i++) {
        curNode = curNode->getptr();
    }
    return curNode->getvalue();
}
// end of public methods for LinkedList