#include <iostream>
using namespace std;
#pragma once

class point
{
private:
    int x;
    int y;
    string sData;
    int iData;
public:
    point(int x, int y, string sData = "", int iData = -1);
    ~point();
    int getX();
    int getY();
    string getSData();
    int getIData();
};