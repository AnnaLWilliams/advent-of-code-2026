#include "point.h"

point::point(int x, int y, string data)
{
    point::x = x;
    point::y = y;
    point::data = data;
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
    return point::data;
}

bool point::isPointEqual(point compare)
{
    return point::x == compare.getX() && point::y == compare.getY();
}