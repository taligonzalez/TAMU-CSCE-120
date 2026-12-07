#include <iostream>
#include "functions.h"

using std::cout, std::endl;

// this function checks if the range is valid
bool is_valid_range(long long a, long long b) {
	long long num1 = 1000;
	long long num2 = 1000000000000;
	// TODO complete the code for this function to ensure that a and b are within valid range
	// TODO update the return value accoordingly

	#if 1
	if ((a >= num1) && (b >= a) && (b < num2))
	{
		//cout << "true" << '\n';
		return true;
	}
	else if (a == 0)
	{
		return true;
	}
	else
	{
		//cout << "false" << '\n';
		return false;
	}
	#endif
}

// classify_geo_type operates on a number, slices it and detects if it is plateau, basin or none
// it is called recursively by count_valid_pb_numbers
char classify_geo_type(long long number) {

	// TODO Initialize local variables
	//int count = 0;
	long long workingnum = number;
	char returnchar = 'n';
	// TODO find number of digits

	// Note: It is possible to have a single loop to detect plateau or basin, but it can get complicated
	// It is easier to create code that iterates twice, once to check if it is a plateau, 
	// second time if it is a basin

	// TODO Initialize local variables
	int workingNumModulo {};
	int numDigits {};
	int throughLoop {};
	long long prevPlateau {workingnum % 10};
	bool plateauPart {false};
	//need to pass through all three loops in order for it to be a plateau
	int allThree {};
	int plateauNum {};



	//to start it off on the first digit 
	//(probably could've used a do while loop  ¯\_(ツ)_/¯)
	workingnum = workingnum / 10;

	// TODO Use a while loop to number slice and detect a plateau: this is the key loop
	#if 1
	while (workingnum != 0)
	{
		workingNumModulo = workingnum % 10;
		workingnum = workingnum / 10;
		numDigits += 1;

		//cout << prevPlateau << " " << workingNumModulo << " " << plateauPart << " " << plateauNum << '\n';
		//cout << '\t' << plateauPart << " " << numDigits << " " << throughLoop << ' ';
		//cout << '\t' << allThree << '\n';

		//increase and plateu hasnt happened
		if ((prevPlateau < workingNumModulo) && (plateauPart == false))
		{
			prevPlateau = workingNumModulo;
			throughLoop += 1;
			if (allThree < 1)
			{
				allThree = 1;
			}
			continue;
		}
		//plateau part happened HELP!! Cant handle a plateau more than two digits

		//plateauNum = workingNumModulo
		//how can i assign the variable and not have it change afterwards
		else if (workingNumModulo == prevPlateau)
		{
			if (plateauPart == false)
			{
				plateauPart = true;
				plateauNum = workingNumModulo;
				//cout << "the plateau number"<< plateauNum << '\n';
				throughLoop += 1;
				if (allThree == 1)
				{
					allThree = 2;
				}
				continue;
			}
			if ((prevPlateau < plateauNum))
			{
				plateauPart = false;
				//cout << '\t' << "goes through here\n";
				continue;
			}
			//cout << prevPlateau << " " << plateauNum;
			throughLoop += 1;
			continue;
		}
		//decrease and plateau happened already
		else if ((prevPlateau > workingNumModulo) && (plateauPart == true))
		{
			prevPlateau = workingNumModulo;
			throughLoop += 1;
			if (allThree == 2)
			{
				allThree = 3;
			}
			continue;
		}
		else
		{
			//cout << "why?!?\n";
			break;
		}

	}

	//cout << numDigits << " "<< throughLoop << " " << plateauPart << " " << allThree << '\n';

	if ((numDigits == throughLoop) && (plateauPart == 1) && (allThree == 3))
		{
			//count += 1;
			returnchar = 'p';
			//cout << number << " " <<returnchar<< '\n';
			return returnchar;
		}
	

	#endif
	//cout << numDigits<< " " << throughLoop << '\n';

	#if 1
	// TODO (Re)Initialize local variables
	long long workingnum2 {number};
	workingNumModulo = 0;
	numDigits = 0;
	throughLoop = 0;
	long long prevBasin {workingnum2 % 10};
	bool basinPart {false};

	allThree = 0;
	int basinNum {};

	//need to pass through all three loops in order for it to be a plateau

	// TODO Use a while loop to number slice and detect a basin: if you get the logic for plateau right, 
	// minor tweaks can create the code for basins.

	//start the loop
	
	workingnum2 = workingnum2 /10;

	while (workingnum2 != 0)
	{
		workingNumModulo = workingnum2 % 10;
		workingnum2 = workingnum2 / 10;
		numDigits += 1;

		//cout << prevBasin << " " << workingNumModulo << " " << workingnum2;
		//cout << '\t' << basinPart << " " << numDigits << " " << throughLoop << '\n';

		//decrease and basin hasnt happened
		if ((prevBasin > workingNumModulo) && (basinPart == false))
		{
			prevBasin = workingNumModulo;
			throughLoop += 1;
			if (allThree < 1)
			{
				allThree = 1;
			}
			continue;
		}
		//basin part happened
		else if (workingNumModulo == prevBasin)
		{
			if (basinPart == false)
			{
				basinPart = true;
				basinNum = workingNumModulo;
				throughLoop += 1;
				if (allThree == 1)
				{
					allThree = 2;
				}
				continue;
			}
			if ((prevBasin > basinNum))
			{
				basinPart = false;
				//cout << '\t' << "goes through here\n";
				continue;
			}
			throughLoop += 1;
			continue;
		}
		//increase and basin happened already
		else if ((prevBasin < workingNumModulo) && (basinPart == true))
		{
			prevBasin = workingNumModulo;
			throughLoop += 1;
			if (allThree == 2)
			{
				allThree = 3;
			}
			continue;
		}
		else
		{
			//cout << "why?!?\n";
			break;
		}

	}

	if ((numDigits == throughLoop) && (basinPart == 1) && (allThree == 3))
		{
			//count += 1;
			returnchar = 'b';
			//cout << number << " " <<returnchar<< '\n';
			return returnchar;
		}

	#endif
	
	
	// return the appropriate char, p for plateau, b for basin, n for neither, e for error
	//char returnchar = 'n';
	return returnchar; 
}

void count_valid_pb_numbers(long long a, long long b) {
	long long int distance = b-a;
	int plat_count = 0;
	int bas_count = 0;
	//char x;

	//cout << classify_geo_type(a) << '\n';

	// TODO for loop to iterate from 0 to distance
	// recursively call classify_geo_type
	// count plateaus and basins based on char returned

	#if 1
	for(unsigned int i = 0; i < (distance + 1); i++)
	{
		if ((classify_geo_type(a + i)) == 'p') 
		{
			plat_count += 1;
			continue;
		}
		else if ((classify_geo_type(a + i)) == 'b')
		{
			bas_count += 1;
			continue;
		}
		else
		{
			continue;
		}
		
	}
	#endif

	cout << "There are ";
	cout << plat_count;
	cout << " plateaus and ";
	cout << bas_count;
	cout << " basins between ";
	cout << a;
	cout << " and ";
	cout << b;
	cout <<'.' << endl;
}