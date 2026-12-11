#include "color.h"
#include <string>
using namespace std;

ColorComparison::ColorComparison(string color1, string color2, char type){
	Color1 = "#FFFFFF";
	Color2 = "#FFFFFF";
	ColorblindnessType = type;

	SetColors(color1, color2);
}

ColorComparison::ColorComparison(){
	Color1 = "#FFFFFF";
	Color2 = "#FFFFFF";
	ColorblindnessType = 'p';
}

void ColorComparison::SetColors(string color1, string color2){
	Color1 = color1;
	Color2 = color2;

	Red1 = std::stoi(Color1.substr(0, 2), nullptr, 16);
	Green1 = std::stoi(Color1.substr(2, 2), nullptr, 16);
	Blue1 = std::stoi(Color1.substr(4, 2), nullptr, 16);

	Red2 = std::stoi(Color2.substr(0, 2), nullptr, 16);
	Green2 = std::stoi(Color2.substr(2, 2), nullptr, 16);
	Blue2 = std::stoi(Color2.substr(4, 2), nullptr, 16);

	//do color math. pasted from main.cpp
	switch(ColorblindnessType){
    //if the user doesnt specify they get protanopia
    default:
    case('p'):
		//protanopia halves the red     
		Red1 = Red1 / 2;
		Red2 = Red2 / 2;

		//protanopia merges reds and greens
		Red1 = (Red1 + Green1) / 2;
		Red2 = (Red2 + Green2) / 2;
		Green1 = Red1;
		Green2 = Red2;
    break;
    case('d'):
		//protanopia and deutronopia look the exact fucking same
		Red1 = Red1 / 2;
		Red2 = Red2 / 2;

		//deutronopia merges reds and greens
		Red1 = (Red1 + Green1) / 2;
		Red2 = (Red2 + Green2) / 2;
		Green1 = Red1;
		Green2 = Red2;
    break;
    case('t'):
		Blue1 = Blue1 / 2;
		Blue2 = Blue2 / 2;

		//tritanopia merges blues and greens
		Blue1 = (Blue1 + Green1) / 2;
		Blue2 = (Blue2 + Green2) / 2;
		Green1 = Blue1;
		Green2 = Blue2;
    break;
  }
}

void ColorComparison::SetColorblindnessType(char type){
	ColorblindnessType = type;
}

int ColorComparison::GetDifference(){
	//calculate the difference here
	int col1 = Red1+Blue1+Green1;
	int col2 = Red2+Blue2+Green2;

  int redDiff = Red1 - Red2;
  int blueDiff = Blue1 - Blue2;
  int greenDiff = Green1 - Green2;

  //ensure all values are positive
  if(redDiff < 0){ redDiff = redDiff * -1; }
  if(blueDiff < 0){ blueDiff = blueDiff * -1; }
  if(greenDiff < 0){ greenDiff = greenDiff * -1; }

  //add the difference together
  int totalDiff = redDiff + blueDiff + greenDiff;

	return totalDiff;
}

string ColorComparison::GetColor1(){
	return Color1;
}

string ColorComparison::GetColor2(){
	return Color2;
}

string ColorComparison::GetRGBValues(){
	string ret = to_string(Red1) + "-";
	ret += to_string(Blue1) + "-";
	ret += to_string(Green1) + ", ";
	ret += to_string(Red2) + "-";
	ret += to_string(Blue2) + "-";
	ret += to_string(Green2);

	return ret;
}

char ColorComparison::GetColorblindnessType(){
	return ColorblindnessType;
}

string ColorComparison::GetSuggestion(){
	return "Hire an actual artist";//lol dont submit this
}

/*
string GetSuggestion();//returns the suggested changes*/