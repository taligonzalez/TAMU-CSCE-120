// These headers define some of the classes and functions we need
#include <iostream>
#include <string>
#include <sstream>
#include <limits>

// ONLY MAKE CHANGES WHERE THERE IS A TODO

// These using declarations let us refer to things more simply
// e.g. instead of "std::cin" we can just write "cin"
using std::cin, std::cout, std::endl;
using std::string, std::getline;

// These methods are defined below the main function

// print instructions for inputting grades
void print_instructions();

// pretty print a summary of the grades
void print_results(double exam_average,
                   double hw_average,
                   double lw_average,
                   double reading,
                   double engagement,
                   double weighted_total,
                   char final_letter_grade);

// YOU ARE NOT EXPECTED TO UNDERSTAND THIS ONE... YET
// extract the category and score from the line
// and store the values in the provided variables
// if line := "exam 95", then category := "exam" and score := 95
// if the line is invalid, then category := "ignore"
void get_category_and_score(const string& line,
                            string* category,
                            double* score);

int main() {
    print_instructions();

    // ONLY MAKE CHANGES WHERE THERE IS A TODO

    // TODO(student): declare and initialize variables that you want
    double midterms {0};
    double finalExam {0};
    double homework {0};
    double labs {0};
    double perusall {0};
    double participation {0};

    //counts
    double examsCount {0};
    double finalCount {0};
    double homeworkCount {0};
    double labsCount {0};
    double labsComplete {0};
    double perusallCount {0};
    double perusallComplete {0};
    double participationCount {0};
    double participationComplete {0};

    string line;
    // read one line from standard input (discards the ending newline character)
    getline(cin, line);
    // read lines until an empty line is read
    while (!line.empty()) {
        string category;
        double score;
        get_category_and_score(line, &category, &score);

        // process the grade entry
        if (category == "exam") 
        {
            // TODO(student): process exam score
            midterms += score;
            examsCount += 1;

            //cout << "print exam " << midterms << " " << examsCount << '\n';
        } 

        else if (category == "final-exam") 
        {
            // TODO(student): process final score

            //only one final exam
            if (finalCount < 1){
                finalCount += 1;
            }
            else
            {
                // wrong inputs
                cout << "ignored invalid input" << endl;
                getline(cin, line);
            }
            finalExam += score;

            //cout << "print final " << finalExam << " " << finalCount << '\n';
        } 

        else if (category == "hw") 
        {
            // TODO(student): process hw score
            homework += score;
            homeworkCount += 1;

            //cout << "print hw " << homework << " " << homeworkCount <<'\n';
        } 

        else if (category == "lw") 
        {
            // TODO(student): process lw score

            // complete or incomplete lab grades
            labs = score;
            if (labs >= 50)
            {
                labsComplete += 1;
            }
            labsCount += 1;

            //cout << "print lw " << labs << " "<< labsComplete << " " << labsCount << '\n';
        } 

        else if (category == "reading" && score >= 0 && score <=100) 
        {
            // TODO(student): process reading score

            //convert to 1
            perusall = score;
            if (perusall > 0)
            {
                perusall = 1;
            }

            if (perusall == 0 || perusall == 1) 
            {
                if (perusall == 1)
                {
                perusallComplete += 1;
                //cout << '\t' << "completed: " << perusallComplete << '\n';
                }
                perusallCount += 1;
                //cout << "print reading " << perusall << " " << perusallCount << '\n';
            }
            #if 0
            else
            {
                break;
            }
            #endif
        } 

        else if (category == "engagement" && score >= 0) 
        {
            // TODO(student): process engagement score
            participation = score;
            participationCount += 1;
            if (participation != 0)
            {
                participationComplete += 1;
                //cout << '\t' << "completed: " << participationComplete << '\n';
            }

            //cout << "print engagement " << participation << " " << participationCount << '\n';
        }

        else 
        {
            cout << "ignored invalid input" << endl;
        }

        // get the next line from standard input
        getline(cin, line);
    }

    double exam_average = 0;
    double hw_average = 0;
    double lw_average = 0;
    double reading = 0;
    double engagement = 0;
    // TODO(student): compute component averages and assign to the above variables
    // exam_average = ???; // etc.

    if ((examsCount + finalCount) >= 3)
    {
        //cout << midterms << '\n';
        //cout << examsCount << '\n';
        //cout << finalExam << '\n';
        //cout << finalCount << '\n';

        exam_average = (midterms + finalExam) / (examsCount + finalCount);
    }
    else if ((examsCount + finalCount) < 3 &&  (examsCount + finalCount) != 0)
    {
        exam_average = (midterms + finalExam) / 3;
    }

    //final exam redemption
    if (finalExam > exam_average)
    {
        exam_average = finalExam;
    }

    if (homeworkCount != 0)
    {
        hw_average = homework / homeworkCount;
        if (hw_average > 100)
        {
            hw_average = 100;
        }
    }

    if (labsCount != 0)
    {
        //cout << labsComplete << '\n';
        //cout << labsCount << '\n';
        //cout << labsComplete / labsCount << '\n';
        lw_average = (labsComplete / labsCount) * 100;                      
        //cout << '\t' << lw_average << '\n';
    }

    if (perusallCount != 0)
    {
        reading = ((perusallComplete / perusallCount) * 100) + 15;
        if (reading > 100)
        {
            reading = 100;
        }
        //cout << reading << '\n';
    }
    else
    {
        reading = 15;
    }

    if (participationCount != 0)
    {
        engagement = ((participationComplete / participationCount) * 100) + 15;
        if (engagement > 100)
        {
            engagement = 100;
        }
    }
    else
    {
        engagement = 15;
    }


    // TODO(student): compute weighted total of components
    double weighted_total = (exam_average * 0.4) + (hw_average * 0.4) + (lw_average * 0.1) + (reading * 0.05) + (engagement * 0.05);

    // TODO(student): compute final letter grade
    char final_letter_grade = 'X';

    if (weighted_total > 90)
    {
        final_letter_grade = 'A';
    }
    else if (weighted_total >= 80 && weighted_total < 90)
    {
        final_letter_grade = 'B';
    }
    else if (weighted_total >= 70 && weighted_total < 80)
    {
        final_letter_grade = 'C';
    }
    else if (weighted_total >= 60 && weighted_total < 70)
    {
        final_letter_grade = 'D';
    }
    else if (weighted_total < 60)
    {
        final_letter_grade = 'F';
    }

    // Do not modify print_results since this will not help
    print_results(
        exam_average, hw_average, lw_average, reading, engagement,
        weighted_total, final_letter_grade);
}

// These methods are already implemented for you
// You should not need to modify them
// Even minor changes might cause you to fail test cases for the wrong reasons

void print_instructions() {
    cout << "enter grades as <category> <score>" << endl;
    cout << "  <category> := exam | final-exam | hw | lw | reading | engagement" << endl;
    cout << "     <score> := numeric value" << endl;
    cout << "enter an empty line to end input" << endl;
}

void get_category_and_score(
    const string& line,
    string* category,
    double* score) {
    // turn the string into an input stream
    std::istringstream sin(line);

    // read the category (as string) and score (as double) from the stream
    sin >> *category;
    sin >> *score;

    if (sin.fail()) {
        // the stream is in a fail state (something went wrong)
        // clear the flags
        sin.clear();
        // clear the stream buffer (throw away whatever garbage is in there)
        sin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        // signal that the line was invalid
        *category = "ignore";
    }
}

void print_results(
    double exam_average,
    double hw_average,
    double lw_average,
    double reading,
    double engagement,
    double weighted_total,
    char final_letter_grade) {
    cout << "summary:" << endl;
    cout << "        exam average: " << exam_average << endl;
    cout << "          hw average: " << hw_average << endl;
    cout << "          lw average: " << lw_average << endl;
    cout << "     reading average: " << reading << endl;
    cout << "  engagement average: " << engagement << endl;
    cout << "  -------------------" << endl;

    cout << "      weighted total: " << weighted_total << endl;

    cout << "  final letter grade: " << final_letter_grade << endl;
}
