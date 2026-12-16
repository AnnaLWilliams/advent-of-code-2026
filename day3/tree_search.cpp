#include <iostream>
#include <fstream>
#include <vector>
#include "../useful_code/point.cpp"

using namespace std;

int main()
{
    ifstream fin("input.txt");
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

    
    //find all instances where 4 '#' icons on the grid form a square
    int count = 0;
    //For each # from the grid
    for (int treeIndex = 0; treeIndex < points.size(); treeIndex++)
    {
        //for each # after the search index on the same y row as the current treeIndex
        for (int searchIndex = treeIndex + 1; searchIndex < points.size() && points[treeIndex].getY() == points[searchIndex].getY(); searchIndex++)
        {
            int bottomCornerCount = 0;
            //find a pair of # on the grid that have the same y row as each other but each one has a matching X to the search and tree indexs
            for (int bottomIndex = searchIndex + 1; bottomIndex < points.size() 
                || points[searchIndex].getX() - points[treeIndex].getX() < points[bottomIndex].getY() - points[treeIndex].getY(); bottomIndex++)
            {
                if (points[searchIndex].getX() - points[treeIndex].getX() == points[bottomIndex].getY() - points[treeIndex].getY()
                && (points[bottomIndex].getX() == points[treeIndex].getX() || points[bottomIndex].getX() == points[searchIndex].getX()))
                {
                    bottomCornerCount += 1;
                }
            }

            if (bottomCornerCount == 2)
            {
                count += 1;
            }
        }
    }

    cout << count;

    return 0;
}
