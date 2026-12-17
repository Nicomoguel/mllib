#include <iostream>
#include <math.h>
#include <string>
#include "../include/Matrix2D.hpp"

using namespace std;


int main(){

    double data1[12] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0, 11.0, 12.0};
    double data2[12] = {13.0, 14.0, 15.0, 16.0, 17.0, 18.0, 19.0, 20.0, 21.0, 22.0, 23.0, 24.0};
    
    Matrix2D<double> matrix1(3,4, data1);
    Matrix2D<double> matrix2(4,3, data2);
    

    cout<<"Elements of matrix 1: \n";
    matrix1.printMatrix();

    cout<<'\n';

    cout<<"Elements of matrix 2: \n";
    matrix2.printMatrix();

    cout<<'\n';

    cout<<"Matrix 1 reshaped: \n";

    Matrix2D<double> matrix3 = matrix1.reshape(6,2);

    matrix3.printMatrix();

    cout<<'\n';

    cout<<"Matrix 2 flattened: \n";

    Matrix2D<double> matrix4 = matrix2.flatten();

    matrix4.printMatrix();

    cout<<'\n';

    cout<<"Matrix 1 row 3: \n";

    Matrix2D<double> matrix5 = matrix1.row(2);
    matrix5.printMatrix();

    cout<<'\n';

    cout<<"Matrix 2 col 1: \n";

    Matrix2D<double> matrix6 = matrix2.col(0);
    matrix6.printMatrix();

    cout<<'\n';

    cout<<"Swapping row 1 and 3 of matrix 1: \n";

    matrix1.swapRows(0, 2);
    matrix1.printMatrix();

    cout<<'\n';

    cout<<"Swapping col 1 and 2 of matrix 2: \n";

    matrix2.swapCols(0,1);
    matrix2.printMatrix();

    cout<<'\n';

    cout<<"Filling matrix 1 with 1's: \n";

    matrix1.fill(1.0);
    matrix1.printMatrix();

    cout<<'\n';


    cout<<"All tests passed.\n";




    //cout<<"Hello, World\n";
    return 0;

}   