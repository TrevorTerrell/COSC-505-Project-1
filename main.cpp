#include <iostream>
#include "third_party/Eigen/Dense"
#include "interface.hpp"
#include "calculators.hpp"

int main(){
    //Using goto jumps to prevent the need for while loops. The use of a goto
    //does not necessarily simplify the logic (its jut as easy to follow imo)
    //but I try to limit the depth of nested functions for readability.
    menu_start:
    //PresentMenu() returns a char representing the option chosen. switch-case
    //statement is used to run the desired sub-program.
    char mode = PresentMenu();

    switch (mode) {
        case ('q'):
            goto end;
            break;
        case ('1'):
            CartesianDistance();
            goto menu_start;        
            break;
        case ('2'):
            VectorTimesMatrix();
            goto menu_start;
            break;
        case ('3'):
            Normalize();
            goto menu_start;
            break;
        default:
            goto menu_start;
            break;
    }

    end:
    return 0;
}