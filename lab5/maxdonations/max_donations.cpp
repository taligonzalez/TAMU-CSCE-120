#include <iostream>
#include <sstream>
#include <fstream>
using std::cin, std::cout, std::endl, std::string, std::getline,
      std::ifstream, std::istringstream;

int main() {
  string filename;
  cout << "Enter donation filename: ";
  cin >> filename;
  ifstream ifs(filename);
  if (!ifs.is_open()) {
    cout << "Failed to open file " << filename << "." << endl;
    return 1;
  }

//read data

  string line;
  int uin = 0;
  double donation = 0.0;
  double donationtotal = 0.0;
  int donationcount = 0.0;

  double maxdonation = 0.0;
  int topuin = 0;

  while (!ifs.eof())
  {
    getline(ifs, line);
    istringstream iss(line);
    //cout << line << endl;
    iss >> uin;
    //cout << "uin: "<< uin << endl;

    while (!iss.eof())
    {
      donationcount++;
      iss >> donation;
      donationtotal += donation;
      //cout << "\t" << donation << endl;
    }

    if ((donationcount > 1) && (donationtotal > maxdonation))
      {
        maxdonation = donationtotal;
        topuin = uin;
        //cout <<"Top donor: " << donationcount << " " << donationtotal << endl;
      }

    //reset
    donationcount = 0;
    donationtotal = 0.0;
    donation = 0.0;
  }

  if ((maxdonation == 0) && (topuin == 0))
  {
    cout << "Highest donation total: No donations" << endl;
  }
  else
  {
    cout << "Highest donation total: " << maxdonation << endl;
    cout << "-- collected by id: " << topuin << endl;
  }
}
