#include "point.h"

point::point(int x, int y, string sData, int iData)
{
    point::x = x;
    point::y = y;
    point::sData = sData;
    point::iData = iData;
}

point::~point()
{
}

int point::getX()
{
    return point::x;
}

int point::getY()
{
    return point::y;
}

string point::getSData()
{
    return point::sData;
}

int point::getIData()
{
    return point::iData;
}