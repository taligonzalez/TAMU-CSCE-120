# include "functions.h"
// add any includes

using std::cout, std::cin, std::endl, std::string;

void deobfuscate() {
    string sentence = "";
    string details = "";
    string withspaces = "";

    int marker = 0;
    int convertToNum = 0;
    int nextspace = 0;

    cout << "Please enter obfuscated sentence: ";
    cin >> sentence;

    cout << "Please enter deobfuscation details: ";
    cin >> details;

    for (unsigned int i = marker; i < details.length(); i++)
    {
        //cout << details.at(i) << '\n';
        convertToNum = details.at(i) - 48;
        nextspace += convertToNum;

        //cout << nextspace << '\n';

        sentence.insert(nextspace, " ");
        nextspace += 1;
    }

    cout << "Deobfuscated sentence: " << sentence << endl;

    #if 0
    for (unsigned int i = 0; i < (details.at(marker) - 48); i++)
    {
        cout << sentence.at(i);
    }
    cout << " ";
    #endif
}

void wordFilter() {
    string sentence = ""; 
    string filter = "";

    cout << "Please enter the sentence: ";
    std::getline(cin >> std::ws, sentence);

    cout << "Please enter the filter word: ";
    cin >> filter;

    size_t location = sentence.find(filter);
    //cout << location << '\n';

    while (location < sentence.length())
    {
        sentence.replace(location, filter.length(), filter.length(), '#');
        location = sentence.find(filter);
        //cout << location << '\n';
    }

    cout << "Filtered sentence: " << sentence << '\n';

    #if 0
    for (unsigned int i = 0; i < sentence.length(); i++)
    {
        if (sentence.at(i) != filter.at(0))
        {
            cout << sentence.at(i);
        }
        else
        {
            cout << "!";
        }
        //sentence (replacement)
    }
    #endif

}

void passwordConverter() {
    string password = "";
    
    cout << "Please enter your text input: ";
    cin >> password;

    string oldpassword = password;
    string reversed = "";

    for (unsigned int i = 0; i < password.length(); i ++)
    {
        switch (password.at(i))
        {
        case 'a':
            password.replace(i, 1, 1, '@');
            break;
        case 'e':
            password.replace(i, 1, 1, '3');
            break;
        case 'i':
            password.replace(i, 1, 1, '!');
            break;
        case 'o':
            password.replace(i, 1, 1, '0');
            break;
        case 'u':
            password.replace(i, 1, 1, '^');
            break;
        }
    }

    for (unsigned int i = password.length() - 1; i < password.length(); i--)
    {
        reversed += password.at(i);
    }

    //cout << reversed << '\n';

    cout << "input: " << oldpassword << endl;
    cout << "output: " << password << reversed << endl;
}

void wordCalculator() {

    //string equation = "five times two plus four divides seven equals";

    cout << "Please enter word equation (type 'equals' at the end): )";

    string word;
    string eq = "";

    while (word != "equals")
    {
        cin >> word;

        if (word == "zero")
        {
            eq += "0";
        }
        if (word == "one")
        {
            eq += "1";
        }
        if (word == "two")
        {
            eq += "2";
        }
        if (word == "three")
        {
            eq += "3";
        }
        if (word == "four")
        {
            eq += "4";
        }
        if (word == "five")
        {
            eq += "5";
        }
        if (word == "six")
        {
            eq += "6";
        }
        if (word == "seven")
        {
            eq += "7";
        }
        if (word == "eight")
        {
            eq += "8";
        }
        if (word == "nine")
        {
            eq += "9";
        }
        if (word == "times")
        {
            eq += "*";
        }
        if (word == "plus")
        {
            eq += "+";
        }
        if (word == "minus")
        {
            eq += "-";
        }
        if (word == "divides")
        {
            eq += "/";
        }
        
        eq += " ";
    }

    //erase whitespace
    for(size_t i = 0; i < eq.length(); i++)
    {
        if (eq.at(i) == ' ')
        {
            eq.erase(i, 1);
        }
    }
}

void palindromeCounter() {
    // TODO
}