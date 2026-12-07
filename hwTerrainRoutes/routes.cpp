#include <iostream>
#include <vector>
#include "tr-functions.h"

using std::cin, std::cout, std::endl;
using std::vector, std::string, std::exception;

int main() {
    string filename;
    unsigned int numRows, numCols;
    numRows = 0;
    numCols = 0;
    
    try {
        #if 1
        getUserInput(filename, numRows, numCols);

        vector<vector<unsigned int>> elevations = loadElevations(filename, numRows, numCols);

        vector<vector<Pixel>> image = createImage(elevations);

        #endif

        // Uncomment below for part 2
        #if 0
        Pixel pathColor = {201, 121, 167};
        Pixel shortestColor = {0, 158, 115};

        vector<vector<unsigned int>> elevations = loadElevations("data-100X100.dat", 100, 100);
        vector<vector<Pixel>> image = createImage(elevations);
        //size_t start = 36;

        //processRoutes(image, elevations, pathColor, shortestColor);
        //saveImage("before_colorroute", image);
        //colorRoute(image, elevations, pathColor, start);
        //saveImage("bigsquare", image);
        #endif

        #if 1
        //Pixel pathColor = {201, 121, 167};
        Pixel shortestColor = {0, 158, 115};
        colorRoute(image, elevations, shortestColor, 10);
        //processRoutes(image, elevations, pathColor, shortestColor);
        #endif

        #if 1
        saveImage("filename", image);
        #endif
    }
    catch (exception& e) {
        cout << e.what() << endl;
		return 1; // exit with an error
    }
}