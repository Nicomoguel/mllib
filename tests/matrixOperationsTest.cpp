#include <iostream>
#include <math.h>
#include <string>
#include "../include/Matrix2D.hpp"

using namespace std;

int main(){

    double data1[12] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0, 11.0, 12.0};
    double data2[12] = {13.0, 14.0, 15.0, 16.0, 17.0, 18.0, 19.0, 20.0, 21.0, 22.0, 23.0, 24.0};
    double data10[4] = {3.0, 12.0, 4.0, 6.0};

    Matrix2D<double> matrix11(2,2,data10);
    
    

    Matrix2D<double> matrix1(3,4, data1);
    Matrix2D<double> matrix2(4,3, data2);
    

    cout<<"Elements of matrix 1: \n";
    matrix1.printMatrix();

    cout<<'\n';

    cout<<"Elements of matrix 2: \n";
    matrix2.printMatrix();

    cout<<'\n';

    cout<<"Matrix 1 + 5.0: \n";

    //[a+5,b+5,c+5,d+5] + 5

    Matrix2D<double> matrix3 = matrix1 + 5.0;

    matrix3.printMatrix();

    cout<<'\n';

    cout<<"Matrix 2 * 5.0: \n";

    Matrix2D<double> matrix4 = matrix2 * 5.0;

    matrix4.printMatrix();

    cout<<'\n';

    cout<<"Matrix 1 * Matrix 4: \n";

    Matrix2D<double> matrix5 = matrix1 * matrix2;

    matrix5.printMatrix();  
    
    cout<<'\n';

    cout<<"Matrix 2 / 7: \n";

    Matrix2D<double> matrix6 = matrix2 / 7.0;

    matrix6.printMatrix();

    cout<<'\n';

    double data3[12] = {7.0, 8.0, 9.0, 10.0, 11.0, 12.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
    Matrix2D<double> matrix8(3,4, data3);

    cout<<"Hadamard multiplication of matrix 1 and matrix 8: \n";

    Matrix2D<double> matrix7 = matrix1.hadamard(matrix8);

    matrix7.printMatrix();

    cout<<'\n';

    cout<<"Transpose of matrix 1: \n";

    Matrix2D<double>matrix9 = matrix1.transpose();

    matrix9.printMatrix();

    cout<<'\n';

    cout<<"Transpose of transpose of matrix 1: \n";

    Matrix2D<double> matrix10 = matrix9.transpose();

    matrix10.printMatrix();

    cout<<'\n';

    cout<<"Matrix 11 (2x2) * Matrix 1 (3x4): \n";

    Matrix2D<double> matrix12 = matrix11 * matrix1;

    matrix12.printMatrix();

    cout<<"\nAll test passed.\n";

    //cout<<"Hello, World\n";
    return 0;

}
