#include "points.h"

points::points(){}
points::~points(){}

void points::buildPointsFromGrid(string file, char toLookFor)
{
    ifstream fin(file);
    char input;
    int xIndex = 0;
    int yIndex = 0;    

    while(fin.get(input))
    {
        if(input == toLookFor)
        {
            points::pointList.push_back(point(xIndex, yIndex));
        }
        else if (input == '\n')
        {
            yIndex += 1;
            xIndex = -1;
        }

        xIndex += 1;
    }
    
    fin.close();
}

vector<point> points::getPointList()
{
    return points::pointList;
}

void points::addPoint(point toAdd)
{
    points::pointList.push_back(toAdd);
}

point points::getPointAt(int at)
{
    return points::pointList[at];
}

int points::searchFor(point search)
{
    for (int pointIndex = 0; pointIndex < points::pointList.size(); pointIndex++)
    {
        if (points::pointList[pointIndex].getX() == search.getX() && points::pointList[pointIndex].getY() == search.getY())
        {
            return pointIndex;
        }
    }

    return -1;
}