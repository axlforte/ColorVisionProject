#include <iostream>
#include <vector>
#include <fstream>
using namespace std;
#include <string> 

#include "color.h"
#include "color.h" // check for header guardds

bool writeToFile;

//global array of colors, so you can reference them later
vector<ColorComparison> colors;

int main();

//writes the result to a file that the user can reference later
void writeResultsToFile(string name, string something){
  ofstream colorFile;
  colorFile.open("colorComparison_" + name + ".txt");
  if (!colorFile.is_open()){
    cout << "The file could not be opened!" << endl;
    return;
  }
  colorFile << name << ": " << something << "\n";
  colorFile.close();
}

//gives a generalized rating for the colorblind friendliness of the color.
string colorBlindnessRating(int val){
  //compare the colors
  if(val < 80){//this color is visually easy to confuse
    return "Too close to use!";
  } else if(val < 140){//these colors are close but you can use them if its your only option
    return "A little too similar...";
  } else  if(val < 200){//these colors are still close, but they arent indistinguishable
    return "Decently seperated. ";
  } else {//the color is clearly seperated in the colorblind's context
    return "Colorblind friendly";
  }
}

//takes two hex codes, turns them into RGB for math purposes, does math
int getDiff(string colorOne, string colorTwo, char blindnessType, string name = "color"){
  //put the results into a colorcomparison object
  ColorComparison comparison(colorOne, colorTwo, blindnessType);

  //add the difference together
  int totalDiff = comparison.GetDifference();

  //write stuff to file
  if (writeToFile){
    string tomp = "HEX: " + comparison.GetColor1() + ", " + comparison.GetColor2() + "\n";
    tomp += "RGB: " + comparison.GetRGBValues() + "\n";
    tomp += ", difference-" + to_string(totalDiff) + "\n";
    tomp += ", rating-" + colorBlindnessRating(totalDiff) + "\n";
    writeResultsToFile(name, tomp);
  }

  colors.push_back(comparison);

  return totalDiff;
}

//gets two colors and compares them
int twoColorsPalette(char blindnessType)
{
  //some strings for holding info
  string colorOne, colorTwo;
  //get the first hex code
  std::cout << "Enter a hex color value (EX FF00FF): ";
  std::cin >> colorOne; 

  //get the second value
  std::cout << "Enter a second hex color value: ";
  std::cin >> colorTwo;

  std::cout << std::endl;

  int totalDiff = getDiff(colorOne, colorTwo, blindnessType);

  std::cout << std::endl;

  //give an evaluation of the total difference between the colors
  std::cout << colorBlindnessRating(totalDiff);

  //show the colorblind version of the difference
  std::cout << "\nThe difference value is: " << totalDiff << std::endl;

  return 0;
}

int variableColorsPalette(char blindnessType){
  vector<string> colors;
  string input = "0";

  while(input != "quit"){
    std::cout << endl << "Please input a color (or 'quit' to finish): ";
    std::cin >> input;

    if(input != "quit"){
      colors.push_back(input);
    }
  }

  int arrayLength = colors.size();

  for(int in = 0; in < arrayLength - 1; in++){
    for(int out = in + 1; out < arrayLength; out++){
      if(in == out)
        continue;

      std::cout << colors[in] << " " << colors[out] << endl;
      //get the difference between the colors currently selected by the double loops
      int val = getDiff(colors[in], colors[out], blindnessType, "Color #" + std::to_string(in + 1) + " to #" + std::to_string(out + 1));

      //get the difference between the two listed values
      std::cout << "The difference value for color #" << in + 1 << " and #" << out + 1 << " is: " << val << ". ";

      std::cout << colorBlindnessRating(val);
      std::cout << std::endl;
    }
  }

  return 0;
}

//gets an array of colors, then compares all of the colors to eachother
int multiColorsPalette(char blindnessType){
  int arrayLength = 0;// need to remember what the array length is for 2 seconds
  string trueLength;

  std::cout << endl << "How large is your palette (put na if you dont know): ";
  std::cin >> trueLength;

  if(trueLength == "na"){
    variableColorsPalette(blindnessType);
    return 0;
  } else {
    arrayLength = stoi(trueLength);
  }

  //initialize the array with the length specified before
  string* colors = new string[arrayLength];

  std::cout << endl << "When you insert your hex value, please do not include the pound symbol (#)" << endl;
  for(int l = 0; l < arrayLength; l++){
    std::cout << "Please enter hex value #" << l + 1 << ": ";
    std::cin >> colors[l];
  }

  std::cout << std::endl;

  for(int in = 0; in < arrayLength - 1; in++){
    for(int out = in + 1; out < arrayLength; out++){
      if(in == out)
        continue;

      std::cout << colors[in] << " " << colors[out] << endl;
      //get the difference between the colors currently selected by the double loops
      int val = getDiff(colors[in], colors[out], blindnessType, "Color #" + std::to_string(in + 1) + " to #" + std::to_string(out + 1));

      //get the difference between the two listed values
      std::cout << "The difference value for color #" << in + 1 << " and #" << out + 1 << " is: " << val << ". ";

      std::cout << colorBlindnessRating(val);
      std::cout << std::endl;
    }
  }

    delete[] colors;

  return 0;
}

int reviewColors(){
  for(int g = 0; g < colors.size(); g++){
    std::cout << endl << "Review " << to_string(g) << ":" << endl;
    std::cout << colors[g].GetColor1() << " ";//show the first color
    std::cout << colors[g].GetColor2() << endl;//show the second color
    std::cout << colors[g].GetRGBValues() << " ";//show the rgb values?
    std::cout << colors[g].GetColorblindnessType() << endl;//
  }

  return main();
}

int compare(){
  char blindnessType;
  char isLargerThanTwo;
  char retry;

  //for testing. Im compiling an executable on my local machine (which i didnt know i could do!)
  std::cout << "\nWould you like to write the results to a file? (Y or N)";
  std::cin >> retry;

  if(retry == 'y'){
    writeToFile = true;
  } else {
    writeToFile = false;
  }

  //get the colorblindness type
  std::cout << "Will your palette contain more than 2 entries? (y or n) ";
  std::cin >> isLargerThanTwo;

  //get the colorblindness type (protanopia and deuteranopia are copies because they look the same)
  std::cout << "\nWhat colorblindness? (protonopia = p, deuteranopia = d, tritanopia = t): ";
  std::cin >> blindnessType;

  if(isLargerThanTwo == 'y'){
    multiColorsPalette(blindnessType);
  } else {
    twoColorsPalette(blindnessType);
  }

  return main();
}

int main(){
  char retry;

  //std::cout << "\nWould you like to restart? (Y or N)";
  std::cout << "\nWhat would you like to do? r = review colors; q = quit; c = compare colors" << endl;
  std::cin >> retry;

  if(retry == 'c'){
    return compare();
  } else if(retry == 'r'){
    return reviewColors();
  } else {
    return 0;
  }
}

/*

//some strings for holding info
    int valueOneRed, valueOneGreen, valueOneBlue, valueTwoRed, valueTwoGreen, valueTwoBlue;

    //get the first rgb value
    std::cout << "Please enter the first red value (0 - 255): ";
    std::cin >> valueOneRed;
    std::cout << "Please enter the first green value (0 - 255): ";
    std::cin >> valueOneGreen;
    std::cout << "Please enter the first blue value (0 - 255): ";
    std::cin >> valueOneBlue;

    std::cout << "Please enter the second red value (0 - 255): ";
    std::cin >> valueTwoRed;
    std::cout << "Please enter the second green value (0 - 255): ";
    std::cin >> valueTwoGreen;
    std::cout << "Please enter the second blue value (0 - 255): ";
    std::cin >> valueTwoBlue;

    //another seperation
    std::cout << std::endl;

    int totalDiff = getDiffRGB(valueOneRed, valueOneGreen, valueOneBlue, valueTwoRed, valueTwoGreen, valueTwoBlue, blindnessType);

    //more fancy line seperation
    std::cout << std::endl;

    //give an evaluation of the total difference between the colors
    colorBlindnessRating(totalDiff);

    //show the colorblind version of the difference
    std::cout << "\nThe difference value is: " << totalDiff << std::endl;

fuck i need sources

this told me the math behind protanopia. 
everything I use here is based off of this source, 
and extrapolation from the information in this source
https://rgblind.com/blog/protanopia-explained

a clearer showcase of the protanopia math
https://www.color-blindness.com/protanopia-red-green-color-blindness/

deutranopia source. There is a difference between deutranopia and protanopia
but for the purposes of a silly little tool I couldnt see enough of a difference 
from protanopia. 
https://www.color-blindness.com/deuteranopia-red-green-color-blindness/

tritanopia source (has a color bar, thats how i brained out the math)
https://www.color-blindness.com/tritanopia-blue-yellow-color-blindness/

c++'s std::stoi
https://cplusplus.com/reference/string/stoi/

c++ arrays
https://www.geeksforgeeks.org/cpp/why-variable-length-array-were-removed-in-cpp/


*/
