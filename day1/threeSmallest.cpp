#include <iostream>
#include <fstream>
#include <map>
#include <tuple>
using namespace std;

int main() {
    ifstream fin("input.txt");
    map<int,int> count;
    string input;
    int inputValue;
    
    while (getline (fin, input))
    {
       inputValue = stoi(input);
       
        if(count.count(inputValue))
        {
            count[inputValue] += 1;
        }
        else
        {
            count[inputValue] = 1;
        }
    }

    fin.close();

    tuple<int,int> topThree[4] = {{0,1000000},{0,1000000},{0,1000000},{0,1000000}};

    map<int,int>::iterator mapIndex;
    int topIndex;
    int swap = 0;
    for (mapIndex = count.begin(); mapIndex != count.end(); mapIndex++)
    {
        get<0>(topThree[0]) = mapIndex->first;
        get<1>(topThree[0]) = mapIndex->second;
        //Bubble the value up
        for(topIndex = 1; topIndex < 4; topIndex++)
        {
            if(get<1>(topThree[topIndex - 1]) < get<1>(topThree[topIndex]))
            {
                swap = get<0>(topThree[topIndex]);
                get<0>(topThree[topIndex]) = get<0>(topThree[topIndex - 1]);
                get<0>(topThree[topIndex - 1]) = swap;
                swap = get<1>(topThree[topIndex]);
                get<1>(topThree[topIndex]) = get<1>(topThree[topIndex - 1]);
                get<1>(topThree[topIndex - 1]) = swap;
            }
            else
            {
                break;
            }
        }
    }

    cout << to_string( get<0>(topThree[1]) * get<0>(topThree[2]) * get<0>(topThree[3])) << "\n";
    
}
