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
      iss >> donation;
      if (donation > maxdonation)
      {
        maxdonation = donation;
        topuin = uin;
        //cout <<"Top donation: " << donation << " " << uin << endl;
      }
      //cout << "\t" << donation << endl;
    }
    //reset
    donation = 0.0;
  }

  if ((maxdonation == 0) && (topuin == 0))
  {
    cout << "Highest single donation: No donations" << endl;
  }
  else
  {
    cout << "Highest single donation: " << maxdonation << endl;
    cout << "-- collected by id: " << topuin << endl;
  }
}
