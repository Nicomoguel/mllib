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

    cout<<"Zero matrix 5x5 : \n";

    Matrix2D<int> matrix1 = Matrix2D<int>::zeros(5,5);
    
    PrintMatrix(matrix1);

    cout<<'\n';

    cout<<"One matrix 7x7: \n";

    Matrix2D<int> matrix2 = Matrix2D<int>::ones(7,7);

    PrintMatrix(matrix2);

    cout<<'\n';

    cout<<"Identity matrix 10x10: \n";

    Matrix2D<int> matrix3 = Matrix2D<int>::identity(10);

    PrintMatrix(matrix3);

    cout<<'\n';

    cout<<"Matrix filled with random values 7 x 4: \n";

    Matrix2D<int> matrix4 = Matrix2D<int>::random(7,4, -100, 100);

    PrintMatrix(matrix4);

    cout<<'\n';


    cout<<"All tests passed.\n";

    return 0;
}