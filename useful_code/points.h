#include <iostream>
#include <vector>
#include "point.cpp"
#include <fstream>
using namespace std;
#pragma once

class points
{
private:
    vector<point> pointList;
public:
    points();
    ~points();
    void buildPointsFromGrid(string file, char toLookFor);
    vector<point> getPointList();
    void addPoint(point toAdd);
    point getPointAt(int at);
    int searchFor(point search);
};