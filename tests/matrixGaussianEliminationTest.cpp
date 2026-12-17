#include <iostream>
#include "../include/Matrix2D.hpp"
using namespace std;
int main(){

    double data[9] = {2.0, -1.0, 3.0, 4.0, 6.0, -2.0, 3.0, 1.0, 0.0};
    Matrix2D<double> matrix(3,3,data);

    matrix.printMatrix();

    Matrix2D<double> matrix1 = matrix.gaussianElimination();

    matrix1.printMatrix();

    cout<<"Hello, World\n";

    return 0;
}