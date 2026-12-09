#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

const string VALID_CHARS = "rvbgyo";

int main() {
    ifstream fin("input.txt");
    char input;
    int characterCount = 0;
    string charactersFound = "";
    //Assuming there is one of each letter in the input file this means every character in the list is a step of 6
    //  Except for the step where the program moves from one letter to another.  This would account for 5 steps from the total
    //  Those 5 steps would be r -> v(5) -> b(10) -> g(15) -> y(20) -> o (25)
    //  So the formula is (x - (z-1)) * y + w
    //  where x is the number of valid input characters, y is the max number of unique characters, z is the total number of unique characters
    //  and w is the number of steps between colors
    //
    //There might be another issue with the formula where it assumes there has to be at least one r in the instructions
    //  But this isnt an issue with my input so it will be ignored for now
    
    while (fin.get(input))
    {
        //if the input is a valid character
        if (VALID_CHARS.find(input) != std::string::npos)
        {
            characterCount += 1;

            //if the input character is not already in the charactersFound string
            if (charactersFound.find(input) == std::string::npos)
            {
                charactersFound += input;
            }
        }
    }

    //Calculate w
    int distanceBetweenColors = 0;
    int currentPos = 1;
    int nextPos;
    
    for (int index = 1; index < VALID_CHARS.length(); index++)
    {
        if (charactersFound.find(VALID_CHARS[index]) != std::string::npos)
        {
            switch (VALID_CHARS[index])
            {
            case 'r':
                nextPos = 1;
                break;
            case 'o':
                nextPos = 2;
                break;
            case 'y':
                nextPos = 3;
                break;
            case 'g':
                nextPos = 4;
                break;
            case 'b':
                nextPos = 5;
                break;
            case 'v':
                nextPos = 6;
                break;
            default:
                break;
            }
            if (nextPos > currentPos)
            {
                distanceBetweenColors += nextPos - currentPos;
            }
            else
            {
                distanceBetweenColors += (nextPos + VALID_CHARS.length()) - currentPos;
            }

            currentPos = nextPos;
        }
    }



    cout << (characterCount - (charactersFound.length() - 1)) * VALID_CHARS.length() + distanceBetweenColors <<'\n';
}