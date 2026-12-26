//button combos that can be skipped
//  - *,/,bksp can be skipped if the current value is 0
//  - -> can be skipped if the first number is not in the current value
//  - Oct can be skipped if the current value is less than 8
//  - backspace can be skipped if the last instruction was a push

#include <iostream>
#include <fstream>
#include <string>
#include <regex>
#include <vector>
#include <math.h>

using namespace std;

void RecursiveButtonSearch(int, int, vector<int>*, vector<string>*, int);
void CheckForNewNumber(int, vector<int>*);

int main()
{
    //Get and process input
    regex pattern("\\[(.{1,4})\\]");
    smatch match;
    ifstream fin("input.txt");
    string fInput;
    getline(fin, fInput);
    fin.close();
    vector<string> commands;
    sregex_token_iterator iterator{fInput.begin(), fInput.end(), pattern, 1};
    sregex_token_iterator end;

    while (iterator != end)
    {
        commands.push_back(*iterator);
        ++iterator;
    }
    
    vector<int> uniqueResults;

    RecursiveButtonSearch(0, 0, &uniqueResults, &commands, 0);

    int sum = 0;
    for(int sumIndex = 0; sumIndex < uniqueResults.size(); sumIndex++)
    {
        sum += uniqueResults[sumIndex];
    }
    cout << sum;

    return 0;
}

void RecursiveButtonSearch(int depth, int currentValue, vector<int>* uniqueResultsPtr, vector<string>* commands, int lastCommand)
{
    if (depth >= 3 )
    {
        return;
    }

    int newValue;

    for (int commandIndex = 0; commandIndex < commands->size(); commandIndex++)
    {
        //Find out what command this is
        if(commands->at(commandIndex).length() == 1) //push an integer A onto the stack
        {
            newValue = (currentValue * 10) + stoi( commands->at(commandIndex));
            CheckForNewNumber(newValue, uniqueResultsPtr);
            RecursiveButtonSearch(depth + 1, newValue, uniqueResultsPtr, commands, commandIndex);
        }
        else if (commands->at(commandIndex).at(0) == '*' && currentValue != 0) //Multiply the current value by A
        {
            newValue = currentValue * (commands->at(commandIndex).at(1) - '0');
            CheckForNewNumber(newValue, uniqueResultsPtr);
            RecursiveButtonSearch(depth + 1, newValue, uniqueResultsPtr, commands, commandIndex);
        }
        else if (commands->at(commandIndex).at(0) == '/' && currentValue != 0) //Divide the current value by A
        {
            newValue = floor( currentValue / (commands->at(commandIndex).at(1) - '0'));
            CheckForNewNumber(newValue, uniqueResultsPtr);
            RecursiveButtonSearch(depth + 1, newValue, uniqueResultsPtr, commands, commandIndex);
        }
        else if (commands->at(commandIndex).at(1) == '-' && string::npos != to_string(currentValue).find(commands->at(commandIndex).at(0))) //convert all instances of A into B
        {
            string sValue = to_string(currentValue);
            string sPattern(1, commands->at(commandIndex).at(0));
            string sReplace(1, commands->at(commandIndex).at(3));
            regex convertPattern(sPattern);
            sValue = regex_replace(sValue, convertPattern, sReplace);

            CheckForNewNumber(stoi(sValue), uniqueResultsPtr);
            RecursiveButtonSearch(depth + 1, newValue, uniqueResultsPtr, commands, commandIndex);
        }
        else if (commands->at(commandIndex) == "oct" && currentValue >= 8) //convert the current value to its octal representation
        {
            newValue = 0;
            int nvIndex = 1;
            int convertToOct =  currentValue;
            while (convertToOct > 0)
            {
                newValue = newValue + ((convertToOct % 8) * nvIndex);
                nvIndex *= 10;
                convertToOct /= 8;
            }

            CheckForNewNumber(newValue, uniqueResultsPtr);
            RecursiveButtonSearch(depth + 1, newValue, uniqueResultsPtr, commands, commandIndex);
        }
        else if (commands->at(commandIndex) == "bksp" && commands->at(lastCommand).length() != 1) //pop the last value off the stack
        {
            if (currentValue != 0)
            {
                newValue = (int)(currentValue / 10);
                CheckForNewNumber(newValue, uniqueResultsPtr);
                RecursiveButtonSearch(depth + 1, newValue, uniqueResultsPtr, commands, commandIndex);
            }
        }
        
    }
}

void CheckForNewNumber(int currentValue, vector<int>* uniqueResultsPtr)
{
    if( find(uniqueResultsPtr->begin(), uniqueResultsPtr->end(), currentValue) == uniqueResultsPtr->end())
    {
        uniqueResultsPtr->push_back(currentValue);
    }
    return;
}