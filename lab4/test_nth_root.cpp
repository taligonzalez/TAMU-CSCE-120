#include <iostream>
#include <cmath>
#include "./nth_root.h"

int main() {
    {   // MINIMUM REQUIREMENT (for this lab)
        // just call the function with various values of n and x

        
        try{
            nth_root(2, 1); //JLP
            nth_root(0, 0); //A
            nth_root(2, -1); //B
            nth_root(-4, 0); //C
            nth_root(1, 7); //DN
            nth_root(-1, 0.5); //EFO
            nth_root(-7, 27); //G
            nth_root(4, 0); //K
            nth_root(3, -27); //M
            nth_root(-4, 1);
            nth_root(6, 1);
            std:: cout << std::endl; 
        }
        catch(...)
        {
            std::cout << "caught an error";
        }
    }

    {   // TRY HARD
        // report the value
        double actual = nth_root(2, 1);
        std::cout << "nth_root(2, 1) = " << actual << std::endl;
    }

    {   // TRY HARDER
        // compare the actual value to the expected value
        double actual = nth_root(2, 1);
        double expected = 1;
        if (std::fabs(actual - expected) > 0.00005) {
            std::cout << "[FAIL] (n=2, x=1)" << std::endl;
            std::cout << "  expected nth_root(2, 1) to be " << expected << std::endl;
            std::cout << "  got " << actual << std::endl;
        } else {
            std::cout << "[PASS] (n=2, x=1)" << std::endl;
        }
    }
}
