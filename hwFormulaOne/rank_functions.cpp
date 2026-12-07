#include <iostream>
#include <iomanip>
#include <vector>
#include "rank_functions.h"

using std::cin, std::cout, std::endl, std::vector;

//-------------------------------------------------------
// Name: load_driver_data
// PostCondition: returned vector contains data gotten from standard in and rank initialized to 0
//---------------------------------------------------------
std::vector<driver> load_driver_data() {
	std::vector<driver> loadedVector {};
	std::vector<driver> empty {};

	//cout << "get the driver data : ";
	
	for (unsigned int i = 0; i < 9; i++)
	{
		//read in a new line
		std::string driverData = "";
		std::getline(cin, driverData);
		driverData = trim(driverData);

		//if empty string
		size_t location = driverData.find(" ");
		if (location == std::string::npos)
		{
			return empty;
		}
		//
		//getting the time and data validation
		std::string time_string = "";

		for (size_t i = 0; i < location; i++)
		{
			time_string += driverData.at(0);
			driverData.erase(0, 1);
		}
		//erase the first space before country
		driverData.erase(0, 1);

		double time_double = std::stod(time_string);
		if (time_double <= 0)
		{
			return empty;
		}


		//
		//getting the country and data validation
		location = driverData.find(" ");
		std::string country_string {};

		//if empty
		if (location == std::string::npos)
		{
			return empty;
		}

		for (size_t i = 0; i < location; i++)
		{
			country_string += driverData.at(0);
			if (isupper(country_string.at(i)) == 0)
			{
				//cout << "hello" << empty.size();
				return empty;
			}
			driverData.erase(0, 1);
		}
		//erase the first space before number
		driverData.erase(0, 1);

		if (country_string.length() != 3)
		{
			return empty;
		}


		//
		//getting the number
		location = driverData.find(" ");
		std::string number_string {};

		if (location == std::string::npos)
		{
			return empty;
		}

		for (size_t i = 0; i < location; i++)
		{
			number_string += driverData.at(0);
			driverData.erase(0, 1);
		}
		//erase the first space before lastname
		driverData.erase(0, 1);

		unsigned int converted_num = std::stoul(number_string);

		if (converted_num >= 100)
		{
			return empty;
		}


		//
		//rest of driverData is the lastname

		std::string name_string = driverData;
		//cout << "--" << driverData << "--" << endl;

		#if 1
		if (name_string.length() < 2)
		{
			return empty;
		}
		
		for (unsigned int i = 0; i < name_string.length(); i ++)
		{
			int name_check = ((isalpha(name_string.at(i)) == 0) && (isspace(name_string.at(i)) == 0));
			if (name_check)
			{
				return empty;
			}
		}
		#endif

		//cout << name_string << " " << country_string << " " << converted_num << " " << time_double << endl;

		//add all elements in vector in struct

		driver racer_data {};
		racer_data.lastname = name_string;
		racer_data.country = country_string;
		racer_data.number = converted_num;
		racer_data.time = time_double;
		racer_data.rank = 0;

		//append to vector
		loadedVector.push_back(racer_data);
	}

	return loadedVector;
}


//-------------------------------------------------------
// Name: set_rankings
// PostCondition: after a very inefficient nested loop to determine the placements 
// and places sets the ranks. That updated vector is returned
//---------------------------------------------------------
std::vector<driver> set_rankings(std::vector<driver> v) {
	vector<driver> rankedRacers = v;

	//cout << v.at(0).time << endl;
	//int count = 0;
	double smallestTime = 1000.0;
	int racerIndex = 0;
	double prevTime = 0;

	//goes through all nums ranked at zero, assigns rank, loop
	for (unsigned int i = 1; i <= 9; i++)
	{
		smallestTime = 1000.0;
		for (unsigned int j = 0; j < 9; j++)
		{
			if ((v.at(j).time < smallestTime) && (v.at(j).time > prevTime))
			{
				smallestTime = v.at(j).time;
				racerIndex = j;
				//cout << racerIndex << " " << smallestTime << endl;
			}
		}
		rankedRacers.at(racerIndex).rank = i;
		prevTime = smallestTime;
		//cout << "RANKING!! "<< racerIndex << " " << smallestTime << " " << ranking << endl;
	}
	return rankedRacers;
}



//-------------------------------------------------------
// Name: trim
// PostCondition: returned string has no whitespace at the beginning or end, but keeps any whitespace in the middle
//---------------------------------------------------------
std::string trim(std::string trimmed_string)
{
	//check if alpha
	bool notSpaces = false;
	for (unsigned int i = 0; i < trimmed_string.size(); i++)
	{
		if (isalpha(trimmed_string.at(i)) != 0)
		{
			notSpaces = true;
			break;
		}
	}

	if (notSpaces == false)
	{
		return "";
	}

	//beginning
	#if 1
	while (isspace(trimmed_string.at(0)) != 0)
	{
		trimmed_string.erase(0, 1);
		//cout << "hello" << trimmed_string << endl;
	}

	//end
	size_t endspace = trimmed_string.length() - 1;
	while (isspace(trimmed_string.at(endspace)) != 0)
	{
		//cout << endspace << " " << isspace(trimmed_string.at(endspace)) << " " << trimmed_string << "hello" <<endl;
		trimmed_string.erase(endspace, 1);
		endspace --;
	}
	#endif
	//cout << " ^"<< trimmed_string << "^ " << endl;

	return trimmed_string;
}




//-------------------------------------------------------
// Name: print_results
// PostCondition: after a very inefficient nested loop to determine the ranks
// it then displays then along with a delta in time from the start
//---------------------------------------------------------

void print_results(std::vector<driver> v)
{

	std::cout << "Final results!!";
	std::cout << std::setprecision(2) << std::showpoint << std::fixed << std::endl;
	double best_time = 0.0;
		
	// print the results, based on rank, but measure the time difference_type
	for(unsigned int j = 1; j <= v.size(); j++)
	{
		
		// go thru each array, find who places in "i" spot
		for(unsigned int i = 0; i < v.size(); i++)
		{
			if(v.at(i).rank == 1) // has to be a better way, but need the starting time
			{
				best_time = v.at(i).time;
			}
			
			
			if(v.at(i).rank == j) // then display this person's data
			{
				// this needs precision display
				std::cout << "[" << j << "]  " << v.at(i).time << " " << std::setw(15) << std::left << v.at(i).lastname << "\t" << "(" << v.at(i).country << ")  +" << (v.at(i).time - best_time) << std::endl; 
			}
			
		}
	}	
}
