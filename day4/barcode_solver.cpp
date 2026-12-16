#include <iostream>
#include <fstream>
#include <vector>
#include <string>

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

    //For each line in the input
    while (getline(fin, barcode))
    {
        //This is the original length of the barcode before editing
        int barcodeLength = barcode.length();

        //For each possible substring length
        for (int subLength = 1; subLength <= barcode.length(); subLength++)
        {
            bool isValidInstruction;
            //for each position that substring can take
            for(int subPos = 0; subPos < subLength; subPos++)
            {
                //Get all the substrings
                vector<string> substrings;

                isValidInstruction = true;

                //for each valid substring starting at the subpos index
                for(int stringCollecting = subPos; stringCollecting + subLength <= barcode.length(); stringCollecting += subLength)
                {
                    substrings.push_back(barcode.substr(stringCollecting, subLength));
                }

                //Check that no substrings have a mismatched non "?" character in the same position 
                for(int substringIndex = 0; substringIndex < subLength && isValidInstruction; substringIndex++)
                {
                    char firstCharacterFound = '*';
                    for (int subVectorIndex = 0; subVectorIndex < substrings.size() && isValidInstruction; subVectorIndex++)
                    {
                        if(substrings.at(subVectorIndex).at(substringIndex) != '?')
                        {
                            if (firstCharacterFound == '*')
                            {
                                firstCharacterFound = substrings.at(subVectorIndex).at(substringIndex);
                            }
                            else if (substrings.at(subVectorIndex).at(substringIndex) != firstCharacterFound)
                            {
                                isValidInstruction = false;
                                break;
                            }
                        }
                    }
                }

                if(isValidInstruction)
                {
                    sum += subLength;
                    break;
                }
            }

            if(isValidInstruction)
            {
                break;
            }
            
            //Edit the string to add a '?' to each side of the barcode 
            barcode = "?" + barcode + "?";

        } 
    }

    fin.close();

    return 0;
}