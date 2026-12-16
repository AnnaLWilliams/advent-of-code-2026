#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include "../useful_code/points.cpp"
#include <math.h>
using namespace std;

int main()
{
    points trees;

    trees.buildPointsFromGrid("input.txt", '#');

    vector<string> squaresFound;
    int count = 0;
    for (int firstCorner = 0; firstCorner < trees.getPointList().size(); firstCorner++)
    {
        for(int secondCorner = firstCorner + 1; secondCorner < trees.getPointList().size(); secondCorner++)
        {
            //Given these two points calculate where the third and forth points should be

            float xc = (trees.getPointAt(firstCorner).getX() + trees.getPointAt(secondCorner).getX())/2.0; // Center point 
            float yc = (trees.getPointAt(firstCorner).getY() + trees.getPointAt(secondCorner).getY())/2.0; 

            float xd = (trees.getPointAt(firstCorner).getX() - trees.getPointAt(secondCorner).getX())/2.0; // Half-diagonal
            float yd = (trees.getPointAt(firstCorner).getY() - trees.getPointAt(secondCorner).getY())/2.0;    

            //Check that the x and y for each corner is a whole number
            if(floor(xc - yd) != xc - yd || floor(yc + xd) != yc + xd || floor(xc + yd) != xc + yd || floor(yc - xd) != yc - xd)
            {
                continue;
            }

            point thirdCorner(xc - yd, yc + xd);
            point forthCorner(xc + yd, yc - xd);

            if (trees.searchFor(thirdCorner) != -1 && trees.searchFor(forthCorner) != -1)
            {
                //check that this square hasn't been found before
                if (
                    find(
                        squaresFound.begin(), 
                        squaresFound.end(), 
                        to_string(thirdCorner.getX()) + to_string(thirdCorner.getY()) + to_string(forthCorner.getX()) + to_string(forthCorner.getY())
                    )
                    == squaresFound.end()
                    &&
                    find(
                        squaresFound.begin(), 
                        squaresFound.end(), 
                        to_string(forthCorner.getX()) + to_string(forthCorner.getY()) + to_string(thirdCorner.getX()) + to_string(thirdCorner.getY())
                    )
                    == squaresFound.end()
                )
                {
                    squaresFound.push_back(to_string(trees.getPointAt(firstCorner).getX()) + to_string(trees.getPointAt(firstCorner).getY()) + to_string(trees.getPointAt(secondCorner).getX()) + to_string(trees.getPointAt(secondCorner).getY()));
                    count += 1;      
                }

            }
        }
    }
    
    cout << count << '\n';

    return 0;
}
