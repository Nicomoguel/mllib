#include <iostream>
#include "../include/Matrix2D.hpp"
using namespace std;
int main(){

    double data[9] = {2.0, -1.0, 3.0, 4.0, 6.0, -2.0, 3.0, 1.0, 0.0};
    double data1[4] = {0.0, 2.0, 3.0, 4.0};
    double data2[4] = {1.0, 2.0, 2.0, 4.0};
    double data3[6] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
    double data4[6] = {0.0, 2.0, 3.0, 0.0, 4.0, 7.0};
    double data5[4] = {0.000000000000001, 1.0, 2.0, 3.0};
    Matrix2D<double>matrix12(2,2,data5);
    Matrix2D<double>matrix10 = Matrix2D<double>::zeros(2,2);
    Matrix2D<double>matrix8(2,3,data4);
    Matrix2D<double>matrix6(2,3,data3); 
    Matrix2D<double>matrix4(2,2,data2);
    Matrix2D<double>matrix2(2,2,data1);
    Matrix2D<double> matrix(3,3,data);

    matrix.printMatrix();

    Matrix2D<double> matrix1 = matrix.gaussianElimination();

    matrix1.printMatrix();

    matrix2.printMatrix();

    Matrix2D<double> matrix3 = matrix2.gaussianElimination();

    matrix3.printMatrix();

    matrix4.printMatrix();

    Matrix2D<double>matrix5 = matrix4.gaussianElimination();

    matrix5.printMatrix();

    matrix6.printMatrix();

    Matrix2D<double>matrix7 = matrix6.gaussianElimination();

    matrix7.printMatrix();

    matrix8.printMatrix();

    Matrix2D<double>matrix9 = matrix8.gaussianElimination();

    matrix9.printMatrix();

    matrix10.printMatrix();

    Matrix2D<double>matrix11 = matrix10.gaussianElimination();

    matrix11.printMatrix();

    matrix12.printMatrix();

    Matrix2D<double>matrix13 = matrix12.gaussianElimination();

    matrix13.printMatrix();

    matrix.gaussJordanElimination().printMatrix();

    cout<<"Hello, World\n";

    return 0;
}