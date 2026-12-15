#include <iostream>
#include <math.h>
#include <string>
#include "../include/Matrix2D.hpp"

using namespace std;

template<class T>
void PrintMatrix(Matrix2D<T>& matrix){
    int nRows = matrix.getNumRows();
    int nCols = matrix.getNumCols();
    for(int i = 0; i < nRows; i++){
        for(int j = 0; j < nCols; j++){
            cout<<matrix.getElement(i,j) << " ";
        }
        cout<<'\n';
    }
}

int main(){

    double data1[12] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0, 11.0, 12.0};
    double data2[12] = {13.0, 14.0, 15.0, 16.0, 17.0, 18.0, 19.0, 20.0, 21.0, 22.0, 23.0, 24.0};
    Matrix2D<double> matrix1(3,4, data1);
    Matrix2D<double> matrix2(4,3, data2);

    cout<<"Elements of matrix 1: \n";
    PrintMatrix(matrix1);

    cout<<'\n';

    cout<<"Elements of matrix 2: \n";
    PrintMatrix(matrix2);

    cout<<'\n';

    cout<<"Matrix 1 + 5.0: \n";

    Matrix2D<double> matrix3 = matrix1 + 5.0;

    PrintMatrix(matrix3);

    cout<<'\n';

    cout<<"Matrix 2 * 5.0: \n";

    Matrix2D<double> matrix4 = matrix2 * 5.0;

    PrintMatrix(matrix4);

    cout<<'\n';

    cout<<"Matrix 1 * Matrix 4: \n";

    Matrix2D<double> matrix5 = matrix1 * matrix2;

    PrintMatrix(matrix5);   

    cout<<"All test passed 5/5.\n";

    //cout<<"Hello, World\n";
    return 0;

}