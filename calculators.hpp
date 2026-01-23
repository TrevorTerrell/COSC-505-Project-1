#include <iostream>
#include <string>
#include <vector>
#include <cmath>

//calculators.hpp contains functions specific to the calculators.
//Here I use several for loops while obtaining user inputs. I use unsigned ints
//because I know that I'll never go into the negatives.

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
    std::string split;
    int start = 0, width = 0;

    //pre-computing string size to minimize operations
    const size_t size = str.size();
    for (uint32_t i = 0; i <= size; ++i){
        if (str[i] == separator || i == size){
            split ="";

            width = i - start;
            split.append(str, start, width);
            split_string.push_back(split);
            start += width + 1;
        }
    }

    return split_string;
}

/**
 * @brief Converts a string into a double after removing non-numerals.
 * 
 * @param text The string from which a double will be created. The string must
 * only contain one double.
 * @return numerical value as a double or NaN if no numerals were found in the
 * string.
 */
double CleanSToD(std::string text){
    //Remove non-numerals from the back
    while (!std::isdigit(text.back()) && !text.empty())
        text.erase(text.end() - 1);

    //Remove non-numerals from the front
    while (!std::isdigit(text.front()) && !text.empty())
        text.erase(text.begin());
    
    //Return NaN if no numerals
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
    std::cout << "Enter the coordinates for the two points as:";
    std::cout << "(x1, y1) (x2, y2)\n";
   
    //Getting point values
    for (uint_fast8_t i = 0; i < 4; ++i){
        std::cin >> input;
        value = CleanSToD(input);
        //No numbers input checking
        if (std::isnan(value)){
            std::cout << "SYNTAX ERROR\n";
            PauseScreen();
            goto restart;
        }
        pos[i] = value;
    }
    
    //Distance formula; reusing value
    value = sqrt(pow(pos[0] - pos[2], 2) + pow(pos[1] - pos[3], 2));
    std::cout << "Point 1:\n" << "\t(" << pos[0] << ", " << pos[1] << ")\n";
    std::cout << "Point 2:\n" << "\t(" << pos[2] << ", " << pos[3] << ")\n";
    std::cout << "Distance:\n" << "\t" << value << "\n";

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
    std::cout << "Enter the values for the vector of length 3 and for the matrix of size 3x3 as:\n";
    std::cout << "[v1, v2, v3] [m11, m12, m13; m21, m22, m23; m31, m32, m33]\n";

    //Geting vector inputs
    for (uint_fast8_t i = 0; i < 3; ++i){
        std::cin >> input;
        vec(0,i) = CleanSToD(input);
        if (std::isnan(vec(0,i))){
            std::cout << "SYNTAX ERROR\n";
            PauseScreen();
            goto restart;
        }
    }

    //Getting matrix inputs
    for (uint_fast8_t i = 0; i < 3; ++i){
        for (uint_fast8_t j = 0; j < 3; ++j){
            std::cin >> input;
            mat(i,j) = CleanSToD(input);
            if (std::isnan(mat(i,j))){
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

    ///Solve
    //Library method
    Eigen::Matrix<double, 1, 3> lib_vec = vec * mat;

    //Loop method
    const size_t i_max = vec.rows(), j_max = mat.cols(), k_max = vec.cols();
    Eigen::Matrix<double, i_max, j_max> scratch_vec;
    for (uint_fast8_t i = 0; i < i_max; ++i)
        for (uint_fast8_t j = 0; j < j_max; ++j)
            for (uint_fast8_t k = 0; k < k_max; ++k)
                scratch_vec(i, j) += vec(i, k) * mat(k, j);

    std::cout << "vector * matrix (found using the Eigen library):\n" << "\t[" << lib_vec(0,0) << ", " << lib_vec(0,1) << ", " << lib_vec(0,2) << "]\n";
    std::cout << "vector * matrix (found using dot product):\n" << "\t[" << scratch_vec(0,0) << ", " << scratch_vec(0,1) << ", " << scratch_vec(0,2) << "]\n";
    
    PauseScreen();
}

void Normalize(){
    Eigen::Matrix<double, 1, 3> vec;
    std::string input;

    restart:

    ClearScreen();
    std::cout << "Enter the values for the vector of length 3:\n";
    std::cout << "[v1, v2, v3]\n";

    //Geting vector inputs
    for (uint_fast8_t i = 0; i < 3; ++i){
        std::cin >> input;
        vec(0,i) = CleanSToD(input);
        if (std::isnan(vec(0,i))){
            std::cout << "SYNTAX ERROR\n";
            PauseScreen();
            goto restart;
        }
    }

    //Printing Inputs to screen for verification
    std::cout << "vector:\n" << "\t[" << vec(0,0) << ", " << vec(0,1) << ", " << vec(0,2) << "]\n";

    //Solve
    vec.normalize();
    std::cout << "Normalized vector:\n" << "\t[" << vec(0,0) << ", " << vec(0,1) << ", " << vec(0,2) << "]\n";

    PauseScreen();
}
