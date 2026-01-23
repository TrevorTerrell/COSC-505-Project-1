#include <iostream>
#include "third_party/Eigen/Dense"
#include "interface.hpp"
#include "calculators.hpp"

int main(){
    menu_start:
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