#ifndef COLOR_H
#define COLOR_H

#include <string>
using namespace std;

class ColorComparison{
	private:
		//variables
		string Color1, Color2;
		int Red1, Red2, Green1, Green2, Blue1, Blue2;
		char ColorblindnessType;

	public:
		//functions
		ColorComparison();//defaults to pure white and pure white
		ColorComparison(string color1, string color2, char type);//sets the two hex values and the type of blindness

		void SetColors(string color1, string color2);//updates the color
		void SetColorblindnessType(char type);

		int GetDifference();//returns the difference between the applied colors
		string GetColor1();//gets color1
		string GetColor2();//gets color2
		string GetRGBValues();//gets the two RGB values as one long string
		char GetColorblindnessType();//returns the type of colorblindness used
		string GetSuggestion();//returns the suggested changes
};

#endif