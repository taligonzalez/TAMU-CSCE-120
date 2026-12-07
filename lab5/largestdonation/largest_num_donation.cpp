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
  int donationcount = 0.0;

  int topcount = 0;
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
      iss >> donation;
      if (donation > 0)
      {
        ++donationcount;
      }
      //cout << "\t" << donation << endl;
    }

    if (donationcount > topcount)
    {
    topcount = donationcount;
    topuin = uin;
    }

    //reset
    donationcount = 0;
    donation = 0.0;
  }

  if ((topcount == 0) && (topuin == 0))
  {
    cout << "Most unique donations: No donations" << endl;
  }
  else
  {
    cout << "Most unique donations: " << topcount << endl;
    cout << "-- collected by id: " << topuin << endl;
  }
}
