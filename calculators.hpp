#include <iostream>
#include <string>
#include <vector>
#include <cmath>

///Backend (things used by the calculators)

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

// /**
//  * @brief Converts "(x,y)" into a 'point_2d'.
//  * 
//  * @param text Must be in the form "(x,y)".
//  */
// point_2d PointFromText(std::string text){
//     point_2d point;

//     //Removes the () from the point.
//     text.erase(text.end() - 1);
//     text.erase(text.begin());

//     std::vector<std::string> values = SplitString(text, ',');
//     point.x = std::stod(values[0]);
//     point.y = std::stod(values[1]);

//     return point;
// }

/**
 * @brief Converts a string into a double after removing non-numerals.
 * 
 * @param text The string from which a double will be created. The string must
 * only contain one double.
 * @return numerical value as a double or NaN if no numerals were found in the
 * string.
 */
double CleanSToD(std::string text){
    while (!std::isdigit(text.back()) && !text.empty())
        text.erase(text.end() - 1);

    while (!std::isdigit(text.front()) && !text.empty())
        text.erase(text.begin());
    
    if (text.size() <= 0)
        return double(NAN);
    else
        return std::stod(text);

}

///Actual Calculator Functions

/**
 * @brief Takes 2 points from the user and calculates the distance between
 * them.
 */
void CartesianDistance(){
    std::string input;
    double pos[4];
    double value;

    restart:

    ClearScreen();
    std::cout << "Enter the coordinates for the two points as \'(x1, y1) (x2, y2)\':\n";
   
    //Getting point values
    for (uint_fast8_t i = 0; i < 4; i++){
        std::cin >> input;
        value = CleanSToD(input);
        if (std::isnan(value)){
            std::cout << "SYNTAX ERROR\n";
            PauseScreen();
            goto restart;
        }
        pos[i] = value;
    }
    
    //Distance formula; reusing value
    value = sqrt(pow(pos[0] - pos[2], 2) + pow(pos[1] - pos[3], 2));
    std::cout << "The distance between points (" << pos[0] << "," << pos[1] << ") and (" << pos[2] << "," << pos[3] << ") is " << value << ".\n";

    PauseScreen();
}

/**
 * @brief Takes a row vector and a row-major matrix from the user and
 * calculates their product.
 */
void VectorTimesMatrix(){
    Eigen::Matrix<double, 1, 3> vec;
    Eigen::Matrix<double, 3, 3> mat;
    std::string input;

    restart:

    ClearScreen();
    std::cout << "Enter the values for the vector of length 3 and for the matrix of size 3x3 as follows:\n";
    std::cout << "[v1, v2, v3] [m11, m12, m13; m21, m22, m23; m31, m32, m33]\n";

    //Geting vector inputs
    for (uint_fast8_t i = 0; i < 3; i++){
        std::cin >> input;
        vec(0,i) = CleanSToD(input);
        if (std::isnan(vec(0,i))){
            std::cout << "SYNTAX ERROR\n";
            PauseScreen();
            goto restart;
        }
    }

    //Getting matrix inputs
    for (uint_fast8_t i = 0; i < 3; i++){
        for (uint_fast8_t j = 0; j < 3; j++){
            std::cin >> input;
            mat(i,j) = CleanSToD(input);
            if (std::isnan(mat(i,0))){
                std::cout << "SYNTAX ERROR\n";
                PauseScreen();
                goto restart;
            }
        }
    }

    //Printing Inputs to screen for verification
    std::cout << "vector:\n" << "\t[" << vec(0,0) << ", " << vec(0,1) << ", " << vec(0,2) << "]\n";
    std::cout << "matrix:\n" << "\t[" << mat(0,0) << ", " << mat(0,1) << ", " << mat(0,2) << ";\n" <<
                                "\t " << mat(1,0) << ", " << mat(1,1) << ", " << mat(1,2) << ";\n" <<
                                "\t " << mat(2,0) << ", " << mat(2,1) << ", " << mat(2,2) << "]\n";

    //Solve
    Eigen::Matrix<double, 1, 3> result_vec = vec * mat;
    std::cout << "vector * matrix =" << "\t[" << result_vec(0,0) << ", " << result_vec(0,1) << ", " << result_vec(0,2) << "]\n";
    
    PauseScreen();
}

