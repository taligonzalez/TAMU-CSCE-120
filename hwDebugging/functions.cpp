#include <stdexcept>
#include <climits>

bool SumIsEven(int a, int b) 
{
  if(((a + b) % 2 == 1) || ((a + b) % 2 == -1)){
    return false;
  }
  else
  {
    return true;
  }

}

int Largest(int a, int b, int c) 
{
  int d = a;
  if (a > d) 
  {
    d = a;
  }
  if (b > d) 
  {
    d = b;
  }
  if (c > d)
  {
    d = c;
  }
  return d;
}

unsigned int BoxesNeeded(int apples) 
{
  if (apples <= 0)
  {
    return 0;
  }

  if (apples % 20 == 0)
  {
    return apples / 20;
  }
  return 1 + apples / 20;
}

bool SmarterSection(int A_correct, int A_total, int B_correct, int B_total) 
{
  //need to throw exception
  #if 1
  if ((A_correct > A_total) || (B_correct > B_total))
  {
    throw std::invalid_argument ("Invalid Arguments");
  }
  else if ((A_correct < 0) || (B_correct < 0))
  {
    throw std::invalid_argument ("Negative Arguments");
  }
  else if ((A_total <= 0) || (B_total <= 0))
  {
    throw std::invalid_argument ("Divide by Zero");
  }
  #endif
  else
  {
    double aCorrect = A_correct;
    double aTotal = A_total;
    double bCorrect = B_correct;
    double bTotal = B_total;

    return (aCorrect / aTotal) > (bCorrect / bTotal);
  }
  //reassign type to actually divide
}

bool GoodDinner(int pizzas, bool is_weekend) 
{
  if (pizzas >= 10 && pizzas <= 20) 
  {
    return true;
  }
  else if (is_weekend && pizzas >= 10) 
  {
    return true;
  }
  else
  {
    return false;
  }
}

long long SumBetween(long long low, long long high) 
{
  //bounds
  if (low > high)
  {
    throw std::invalid_argument ("bounds wrong");
  }

  //number line canceling
  //ex. -2 and 4
  //ex. -4 and 2
  //ex. -2 and 2
  if((low < 0) && (high > 0))
  {
    long long difference = low + high;

    //-4 + 2 = -2
    //-4 -3 -2 -1 0 1 2
    if(difference < 0){
      high = -high - 1 ; //-(2) -1
      ////-4 -3 high -3
    }

    //-2 + 4 = 2
    //-2 -1 0 1 2 3 4
    else if (difference > 0)
    {
      low = -low + 1; //-(-2) + 1
      //3 4
    }
    else // -2 + 2 = 0
    {
      return 0;
    }
  }

  // low = 5 high = 5 return 5 not 10
  if(low == high){
    return low;
  }

  long long value = 0;
  for (long long n = low; n <= high; n++) {
    if(low >= 0 && high > 0){
      if (value > LLONG_MAX - n)
      {
        throw std::overflow_error("pos overflow");
      }
    }
    if(low < 0 && high <= 0){
      if (value < LLONG_MIN - n)
      {
        throw std::overflow_error("neg overflow");
      }
    }
    value += n;
  }

  return value;
}

long long Product(long long a, long long b) 
{
  //int overflow
  //a = 2 b = 1 lmax = 1 
  if((a > 0) && (b > 0) && (a > (LLONG_MAX / b))){
    throw std::overflow_error("pos num overflow");
  }
  //a = -1 b = -2 lmax = 1
  if (a < 0 && b< 0 && (a < LLONG_MAX / b)){
   throw  std::overflow_error("neg num overflow");
  }
  //a = -2 b = 1 lmin = -1
  if (a < 0 && b> 0 && (a < LLONG_MIN / b)){
    throw std::overflow_error("a overflow");
  }
  //a = 1 b = -2 lmin = -1 
  if (a > 0 && b < 0 && (b < LLONG_MIN / a)){
    throw std::overflow_error("b overflow");
  }


  return a * b;
}