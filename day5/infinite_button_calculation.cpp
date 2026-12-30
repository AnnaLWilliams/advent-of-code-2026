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
#include <map>

using namespace std;

void RecursiveButtonSearch(int, int, map<int,int>*, vector<string>*, int);
bool CheckForNewNumber(int, int, map<int,int>*);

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
    
    map<int, int> uniqueResults;
    uniqueResults.insert({0,0});

    RecursiveButtonSearch(0, 0, &uniqueResults, &commands, 0);

    int sum = 0;
    for(map<int,int>::iterator resultIter = uniqueResults.begin(); resultIter != uniqueResults.end(); ++resultIter)
    {
        sum += resultIter->first;
    }
    cout << sum << '\n';

    return 0;
}

void RecursiveButtonSearch(int depth, int currentValue, map<int, int>* uniqueResultsPtr, vector<string>* commands, int lastCommand)
{
    if (depth >= 30)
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
            if (newValue < 10000 && CheckForNewNumber(newValue, depth, uniqueResultsPtr))
            {
                RecursiveButtonSearch(depth + 1, newValue, uniqueResultsPtr, commands, commandIndex);
            }
        }
        else if (commands->at(commandIndex).at(0) == '*' && currentValue != 0) //Multiply the current value by A
        {
            newValue = currentValue * (commands->at(commandIndex).at(1) - '0');
            if (newValue < 10000 && CheckForNewNumber(newValue, depth, uniqueResultsPtr))
            {
                RecursiveButtonSearch(depth + 1, newValue, uniqueResultsPtr, commands, commandIndex);
            }
        }
        else if (commands->at(commandIndex).at(0) == '/' && currentValue != 0) //Divide the current value by A
        {
            newValue = floor( currentValue / (commands->at(commandIndex).at(1) - '0'));
            if (newValue < 10000 && CheckForNewNumber(newValue, depth, uniqueResultsPtr))
            {
                RecursiveButtonSearch(depth + 1, newValue, uniqueResultsPtr, commands, commandIndex);
            }
        }
        else if (commands->at(commandIndex).at(1) == '-' && string::npos != to_string(currentValue).find(commands->at(commandIndex).at(0))) //convert all instances of A into B
        {
            string sValue = to_string(currentValue);
            string sPattern(1, commands->at(commandIndex).at(0));
            string sReplace(1, commands->at(commandIndex).at(3));
            regex convertPattern(sPattern);
            sValue = regex_replace(sValue, convertPattern, sReplace);
            newValue = stoi(sValue); 
            if (CheckForNewNumber(newValue, depth, uniqueResultsPtr))
            {
                RecursiveButtonSearch(depth + 1, newValue, uniqueResultsPtr, commands, commandIndex);
            }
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

            if (newValue < 10000 && CheckForNewNumber(newValue, depth, uniqueResultsPtr))
            {
                RecursiveButtonSearch(depth + 1, newValue, uniqueResultsPtr, commands, commandIndex);
            }
        }
        else if (commands->at(commandIndex) == "bksp" && commands->at(lastCommand).length() != 1 && currentValue > 9) //pop the last value off the stack
        {
            newValue = (int)(currentValue / 10);
            if (CheckForNewNumber(newValue, depth, uniqueResultsPtr))
            {
                RecursiveButtonSearch(depth + 1, newValue, uniqueResultsPtr, commands, commandIndex);
            }
        }
        
    }
}

bool CheckForNewNumber(int currentValue, int depth, map<int,int>* uniqueResultsPtr)
{
    if( uniqueResultsPtr->find(currentValue) == uniqueResultsPtr->end())
    {
        uniqueResultsPtr->insert({currentValue, depth});
        return true;
    }
    else if (uniqueResultsPtr->at(currentValue) > depth)
    {
        uniqueResultsPtr->at(currentValue) = depth;
        return true;
    }
    return false;
}