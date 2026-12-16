#include <iostream>
using namespace std;
#pragma once

class point
{
private:
    int x;
    int y;
    string data;
public:
    point(int x, int y, string data = "");
    ~point();
    int getX();
    int getY();
    string getSData();
    bool isPointEqual(point compare);
};