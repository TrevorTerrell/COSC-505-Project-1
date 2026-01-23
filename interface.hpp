#include <iostream>
//interface.hpp contains the functions for all UI stuff except for the
//individual calculators. 


/**
 * @brief Clears the terminal.
 * 
 * This function clears the terminal using the appropriate command depending
 * on the system. 
 * 
 * This function was created with the help of Google's AI Overview on 1/21/26.
 */
void ClearScreen(){
    #ifdef _WIN32
        //Windows systems
        std::system("cls");
    #else
        //Unix systems
        std::system("clear")
    #endif
}
/**
 * @brief Clears the input stream.
 */
void ClearStream(){
    std::cin.clear();
    std::cin.ignore(UINT32_MAX, '\n');
}

/**
 * @brief Pauses the program until a key is pressed.
 */
void PauseScreen(){
    ClearStream();
    std::cout << "Press Enter to continue...";
    std::cin.get();
}

/**
 * @brief Prints the calculator options to the terminal.
 */
char PresentMenu(){
    char input;

    ClearScreen();
    std::cout << "Calculator Modes:\n";
    std::cout << "\t1) Cartesian Distance\n";
    std::cout << "\t2) Vector * Matrix\n";
    std::cout << "\t3) Normalize\n";
    std::cout << "Enter mode or 'q' to quit:\n";
    std::cin >> input;

    //io stream needs to be cleared incase multiple characters were typed
    ClearStream();

    return input;
}