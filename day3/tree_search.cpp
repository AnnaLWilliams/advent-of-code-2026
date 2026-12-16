#include <iostream>
#include <fstream>
#include <vector>
#include "../useful_code/point.cpp"

using namespace std;

int main()
{
    ifstream fin("input2.txt");
    char input;
    int xIndex = 0;
    int yIndex = 0;    
    vector<point> points;

    while(fin.get(input))
    {
        if(input == '#')
        {
            points.push_back(point(xIndex, yIndex));
        }
        else if (input == '\n')
        {
            yIndex += 1;
            xIndex = -1;
        }

        xIndex += 1;
    }

    fin.close();

    for (int index = 0; index < points.size(); index++)
    {
        cout << points[index].getX() << " " << points[index].getY() << "\n";
    }

    return 0;
}
