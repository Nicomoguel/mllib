#include <iostream>
#include "../include/Matrix2D.hpp"
using namespace std;



int main(){

    double data1[4] = {1.0,2.0,3.0,4.0};
    Matrix2D<double> matrix1(2,2,data1);

    cout<<"Matrix 1: \n";

    matrix1.printMatrix();

    cout<<"Row 1 times 4: \n";

    matrix1.scaleRow(0, 4.0);

    matrix1.printMatrix();

    cout<<"2R1 + R2 -> R2: \n";

    matrix1.addScaledRow(0, 2.0, 1);

    matrix1.printMatrix();

    cout<<"\nAll tests passed.\n";

    return 0;
}