#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include "tr-functions.h"
#include <cmath>
#include <climits>

using std::vector, std::string, std::min;
using std::cout, std::cin, std::endl;
using std::stringstream, std::ifstream, std::ofstream;

// Part 1 Functions


void getUserInput(std::string& filename, unsigned int& rows, unsigned int& cols) {
    // update to guarantee filename is not an empty string and rows and cols are values from 1 to 4000
    filename = "";
    rows = 0;
    cols = 0;
    while ((filename == ""))
    {
        cout << "Enter filename: ";
        cin >> filename;
    }

    while(((rows == 0) || (rows > 4000)))
    {
        cout << "Enter number of rows (1 - 4000): ";
        cin >> rows;
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            rows = 0;
            continue;
        }
    }

    while(((cols == 0) || (cols > 4000)))
    {
        cout << "Enter number of columns (1 - 4000): ";
        cin >> cols;
        if(cin.fail())
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cols = 0;
            continue;
        }
    }
}


vector<vector<unsigned int>> loadElevations(string filename, unsigned int rows, unsigned int cols) {
    vector<vector<unsigned int>> totaldata = {};
    vector<unsigned int> linedata = {};

    //opening file
    ifstream openedfile(filename);

    if (!openedfile.is_open())
    {
        string errormessage = "loadElevations: Failed to open " + filename;
        throw std::invalid_argument(errormessage);
    }

    //reading the line of data
    for (unsigned int i = 0; i < rows; i++)
    { 
        unsigned int num;

        for (unsigned int j = 0; j < (cols); j++)
        {
            openedfile >> num;
            if (openedfile.eof())
            {
                throw std::runtime_error("loadElevations: Not enough values");
            }
            if (openedfile.fail())
            {
                throw std::runtime_error("loadElevations: Invalid elevation value");
            }
            linedata.push_back(num);
        }
        totaldata.push_back(linedata);
        linedata = {}; //clear the vector of line data
    }

    int extranum = -1;
    openedfile >> extranum;

    if (extranum != -1)
    {
        throw std::runtime_error("loadElevations: Too many values");
    }

    return totaldata;
}


void findMinMax(const vector<vector<unsigned int>>& elevations, unsigned int& min, unsigned int& max) {
    if (elevations.size() == 0)
    {
        cout << "no rows" << endl;
        throw std::invalid_argument("findMinMax: Invalid elevations vector");
    }
    
    if (elevations.at(0).size() == 0)
    {
        cout << "no row 0" << endl;
        throw std::invalid_argument("findMinMax: Invalid elevations vector");
    }
    else
    {
        min = elevations.at(0).at(0);
        max = elevations.at(0).at(0);
    }

    for(size_t i = 0; i < elevations.size(); i++)
    {
        if (elevations.at(i).size() == 0)
        {
            cout << "no row " << elevations.at(i).size() << endl;
            throw std::invalid_argument("findMinMax: Invalid elevations vector");
        }
        for(size_t j = 0; j < elevations.at(i).size(); j++)
        {
            //cout << elevations.at(i).at(j) << std::endl;
            if (elevations.at(i).at(j) < min)
            {
                min = elevations.at(i).at(j);
            }
            
            if (elevations.at(i).at(j) > max)
            {
                max = elevations.at(i).at(j);
            }
        }
    }
}

unsigned short scaleValue(unsigned int value, unsigned int min, unsigned int max) {
    if (min >= max)
    {
        throw std::out_of_range("scaleValue: min must be less than max");
    }
    
    if ((value < min) || (value > max))
    {
        throw std::out_of_range("scaleValue: value must be in the range min <= value <= max");
    }

    double numer = static_cast<double>(value - min);
    double denom = static_cast<double>(max - min);
    value = std::round((numer / denom) * 255);

    return value;
}


vector<vector<Pixel>> createImage(const vector<vector<unsigned int>>& elevations) {
    if (elevations.size() == 0)
    {
        throw std::invalid_argument("createImage: Invalid elevations vector");
    }

    //checks empty rows to throw exception
    for (size_t i = 0; i < elevations.size(); i++)
    {
        //cout << elevations.at(i).size();
        if (elevations.at(i).size() == 0)
            {
                throw std::invalid_argument("createImage: Invalid elevations vector");
            }
    }
    size_t rows = elevations.size();
    size_t cols = elevations.at(0).size();

    //pixel vector creation
    Pixel pixelvalues = {};
    vector<Pixel> pixelvector = {};
    vector<vector<Pixel>> imagevector = {};
    unsigned int min = 0;
    unsigned int max = 0;
    findMinMax(elevations, min, max);

    for (size_t i = 0; i < cols; i++)
    {
        for(size_t j = 0; j < rows; j++)
        {
            
            pixelvalues.r = scaleValue(elevations.at(j).at(i), min, max);
            pixelvalues.g = scaleValue(elevations.at(j).at(i), min, max);
            pixelvalues.b = scaleValue(elevations.at(j).at(i), min, max);
            
            pixelvector.push_back(pixelvalues);
        }

        imagevector.push_back(pixelvector);
        pixelvector = {}; //empty row
    }

    return imagevector;
}

void saveImage(string filename, const vector<vector<Pixel>>& image) {
    string outfile = filename + ".ppm";
    
    ofstream output(outfile);

    if (!output.is_open())
    {
        string errormessage = "saveImage: Failed to open " + outfile;
        throw std::invalid_argument(errormessage);
    }

    if (image.size() == 0)
    {
        throw std::invalid_argument("saveImage: Invalid image vector");
    }

    for (size_t i = 0; i < image.size(); i++)
    {
        if (image.at(i).size() == 0)
        {
            throw std::invalid_argument("saveImage: Invalid image vector");
        }
    }

    output << "P3" << '\n';
    output <<  static_cast<unsigned int>(image.at(0).size()) << " " << static_cast<unsigned int>(image.size()) << '\n';
    output << 255 << '\n';

    size_t rows = image.size();
    size_t cols = image.at(0).size();

    //cout << cols << " " << rows;

    // rows = 5
    // cols = 10


    #if 1
    for (size_t i = 0; i < cols; i++)
    {
        for (size_t j = 0; j < rows; j++)
        {
            output << image.at(j).at(i).r << " ";
            output << image.at(j).at(i).g << " ";
            output << image.at(j).at(i).b << '\n';
        }
    }
    #endif
}

// uncomment the following for part 2

void processRoutes(std::vector<std::vector<Pixel>>& image, const std::vector<std::vector<unsigned int>>& elevations, Pixel colorAll, Pixel colorMin)
{
    if (elevations.size() == 0)
    {
        throw std::invalid_argument("processRoutes: Invalid elevations vector");
    }

    for (size_t i = 0; i < elevations.size(); i++)
    {
        if (elevations.at(i).size() == 0)
        {
            throw std::invalid_argument("processRoutes: Invalid elevations vector");
        }
    }


    if (image.size() == 0)
    {
        throw std::invalid_argument("processRoutes: Invalid image vector");
    }

    for (size_t i = 0; i < image.size(); i++)
    {
        if (image.at(i).size() == 0)
        {
            throw std::invalid_argument("processRoutes: Invalid image vector");
        }
    }

    
    if ((colorAll.r > 255) || (colorMin.r > 255))
    {
        throw std::invalid_argument("processRoutes: Invalid Pixel");
    }
    if ((colorAll.g > 255) || (colorMin.g > 255))
    {
        throw std::invalid_argument("processRoutes: Invalid Pixel");
    }
    if ((colorAll.b > 255) || (colorMin.b > 255))
    {
        throw std::invalid_argument("processRoutes: Invalid Pixel");
    }
    
    unsigned int mindist = INT_MAX;
    unsigned int currentdist = 0;
    size_t minstart = 0;


    for (unsigned int i = 0; i < elevations.size(); i++)
    {
        currentdist = colorRoute(image, elevations, colorAll, i);

        if (currentdist < mindist)
        {
            mindist = currentdist;
            minstart = i;
        }
    }

    colorRoute(image, elevations, colorMin, minstart);
}


int colorRoute(std::vector<std::vector<Pixel>>& image, const std::vector<std::vector<unsigned int>>& elevations, Pixel color, size_t startRow) {
    if (elevations.size() == 0)
    {
        throw std::invalid_argument("colorRoute: Invalid elevations vector");
    }

    for (size_t i = 0; i < elevations.size(); i++)
    {
        if (elevations.at(i).size() == 0)
        {
            throw std::invalid_argument("colorRoute: Invalid elevations vector");
        }
    }


    if (image.size() == 0)
    {
        throw std::invalid_argument("colorRoute: Invalid image vector");
    }

    for (size_t i = 0; i < image.size(); i++)
    {
        if (image.at(i).size() == 0)
        {
            throw std::invalid_argument("colorRoute: Invalid image vector");
        }
    }

    
    if (color.r > 255)
    {
        throw std::invalid_argument("colorRoute: Invalid Pixel");
    }
    if (color.g > 255)
    {
        throw std::invalid_argument("colorRoute: Invalid Pixel");
    }
    if (color.b > 255)
    {
        throw std::invalid_argument("colorRoute: Invalid Pixel");
    }
    



    unsigned int totaldist = 0;
    size_t rownum = startRow;
    unsigned int columns = image.size();
    //cout << columns << endl << endl;

    //first pixel
    image.at(0).at(rownum) = color;
    unsigned int prev = elevations.at(rownum).at(0);
    //cout << startRow << " " << rownum << " " << prev << endl;

    #if 1
    for (unsigned int i = 1; i < columns; i++)
    {
        //cout << prev << " " << rownum << endl;

        unsigned int forward = INT_MAX;
        unsigned int up = INT_MAX;
        unsigned int down = INT_MAX;

        if (rownum > 0)
        {
            up = elevations.at(rownum - 1).at(i);
        }
        if (rownum + 1 < elevations.size())
        {
            down = elevations.at(rownum + 1).at(i);
        }
        forward = elevations.at(rownum).at(i);

        //cout << down << " " << forward << " " << up << endl;

        //unsigned int distforward = abs(prev - forward);
        unsigned int distup = abs(prev - up);
        unsigned int distdown = abs(prev - down);
        unsigned int distforward = abs(prev - forward);

        unsigned int distmin = min(min(distdown, distup), distforward);
        //cout << '\t' << distup << " " <<distforward << " " << distdown << endl;
        //cout << '\t' << distmin << endl;
        totaldist += distmin;

        if (distmin == distdown)
        {
            ++rownum;
        }
        else if (distmin == distup && (distmin != distforward))
        {
            --rownum;
        }

        image.at(i).at(rownum) = color;
        prev = elevations.at(rownum).at(i);
    }
    #endif
    //cout << totaldist << endl;

    return totaldist;
}