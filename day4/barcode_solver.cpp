#include <iostream>
#include <fstream>

using namespace std;

int main()
{
    fstream fin("input.txt");

    //For each line in the input
    //   For each possible substring from length 1 to the length of the input
    //       Get all possible substrings from the input with the understanding that the substring can continue before and after the string
    //       Example ?yo could be
    //       - 1 ?|y|o
    //       - 2 *?|yo, ?y|o*
    //       - 3 **?|yo*, *?y|o**, ?yo
    //           For each set compare each substring to ensure there is no mismatched letters in the substrings
    //           Example ??bg?v??
    //           - ??b|g?v\??* is invalid because the b and the v overlap
    //           - ??bg|?v?? is valid because there is no overlap creating ?vbg
    //               If there is no overlap then add the length of the substring to a sum of all instructions

    int sum = 0;
    string barcode;
    while (getline(fin, barcode))
    {
        cout << barcode << '\n';
    }

    fin.close();
}