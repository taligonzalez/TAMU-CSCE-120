#include "functions.h"
using std::cin, std::cout, std::endl, std::ostream, std::string;

#define INFO(X)  cout << "[INFO] ("<<__FUNCTION__<<":"<<__LINE__<<") " << #X << " = " << X << endl;
#define INFO_STRUCT(X) cout << "[INFO] ("<<__FUNCTION__<<":"<<__LINE__<<") " << #X << " count = " << X.count << endl;

/**
 * ----- REQUIRED -----
 * Pushes number to top of stack. If stack is full, then resize stack's array.
 * @param   stack   Target stack.
 * @param   number  Number to push to stack.
 */

 void resize(Stack& stack)
 {
  int newcapacity = stack.capacity * 2;
  if (stack.capacity == 0)
  {
    newcapacity = 1;
  }

  int* temp = new int[newcapacity]; 

  for (int i = 0; i < stack.count; i++)
  {
    temp[i] = stack.numbers[i];
  }

  delete[] stack.numbers;

  stack.numbers = temp;
  stack.capacity = newcapacity;
  temp = nullptr;
 }

void push(Stack& stack, int number) {
  // TODO: implement push function for stack
  INFO_STRUCT(stack);
  INFO(number);
  if (stack.count == stack.capacity)
  {
  resize(stack);
  }

  stack.numbers[stack.count] = number;
  stack.count++;
}

/**
 * ----- REQUIRED -----
 * Pops number from top of stack. If stack is empty, return INT32_MAX.
 * @param   stack   Target stack.
 * @return          Value of popped number.
 */
int pop(Stack& stack) {
  // TODO: implement pop function for stack
  INFO_STRUCT(stack);
  if (stack.count == 0)
  {
    return __INT32_MAX__;
  }

  int lastnum = stack.numbers[stack.count-1];
  stack.count--;
  return lastnum;
}

/**
 * ----- REQUIRED -----
 * Returns the number at top of stack without popping it. If stack is empty, return INT32_MAX.
 * @param   stack   Target statck.
 * @return          Number at top of stack.
 */
int peek(const Stack& stack) {
  // TODO: implement peek function for stack
  INFO_STRUCT(stack);
  if (stack.capacity == 0)
  {
    return __INT32_MAX__;
  }

  int lastnum = stack.numbers[stack.count-1];
  return lastnum;
}
