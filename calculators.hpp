#include <iostream>
#include <string>
#include <vector>
#include <cmath>

struct point_2d{
    double x;
    double y;
};

/**
 * @brief Splits a string according to a delimiter.
 * 
 * Takes a string and converts it into a vector of strings split at the
 * separator. The separators are removed. 
 * 
 * @param str The string to split.
 * @param separator The character to separate the string at.
 * @return std::vector<std::string>
 */
std::vector<std::string> SplitString(std::string str, char separator){
    std::vector<std::string> split_string;
    int start = 0, width = 0;

    for (uint32_t i = 0; i <= str.size(); i++){
        if (str[i] == separator || i == str.size()){
            std::string split;

            width = i - start;
            split.append(str, start, width);
            split_string.push_back(split);
            start += width + 1;
        }
    }

    return split_string;
}

/**
 * @brief Converts "(x,y)" into a 'point_2d'.
 * 
 * @param text Must be in the form "(x,y)".
 */
point_2d PointFromText(std::string text){
    point_2d point;

    //Removes the () from the point.
    text.erase(text.end() - 1);
    text.erase(text.begin());

    std::vector<std::string> values = SplitString(text, ',');
    point.x = std::stod(values[0]);
    point.y = std::stod(values[1]);

    return point;
}

/**
 * @brief Takes 2 points from the user and calculates the distance between
 * them.
 */
void CartesianDistance(){
    std::string point1;
    std::string point2;
    point_2d start;
    point_2d end;
    double distance;

    ClearScreen();
    std::cout << "Enter the coordinates for the two points as \'(x1,y1) (x2,y2)\':\n";
    std::cin >> point1 >> point2;

    start = PointFromText(point1);
    end = PointFromText(point2);
    distance = sqrt(pow(start.x - end.x, 2) + pow(start.y - end.y, 2));

    std::cout << "The distance between points " << point1 << " and " << point2
        << " is " << distance << ".\n";

    PauseScreen();
}