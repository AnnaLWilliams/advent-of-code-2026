#include <iostream>
#include <fstream>
using namespace std;

int main() {
    ifstream fin("input.txt");
    char input;
    int currentPos = 1;
    int nextPos; 
    __int64_t stepCount = 0;

    while (fin.get(input))
    {
        switch (input)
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
            fin.close();
            cout << to_string(stepCount) + "\n";
            return 0;
        }

        if (nextPos > currentPos)
        {
            cout << nextPos - currentPos << "\n";
            stepCount += nextPos - currentPos;
        }
        else
        {
            cout << (nextPos + 6) - currentPos << "\n";
            stepCount += (nextPos + 6) - currentPos;
        }

        currentPos = nextPos;
    }
}