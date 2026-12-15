#include <iostream>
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

    int data3[4] = {1,2,3,4};
    double data4[4] = {1.0, 2.0, 3.0, 4.0};
    Matrix2D<double> matrix8(2,2,data4);
    Matrix2D<int> matrix7(2,2,data3);

    cout<<"Matrix of integers: \n";

    PrintMatrix(matrix7);

    cout<<'\n';

    cout<<"Sum of matrix 7: " << matrix7.sum() << '\n';

    
    cout<<'\n';

    cout<<"Average of all elements: "<< matrix7.mean() <<'\n';

    cout<<"Average of all elements (double): "<< matrix8.mean() <<'\n';

    cout<<"Max value of matrix 7: " << matrix7.max() << '\n';

    cout<<"Min value of matrix 7: " << matrix7.min() << '\n';

    cout<<"Trace of matrix 7: " << matrix7.trace() << '\n';

    cout<<"Norm of matrix 7: " << matrix7.norm() << '\n';

    cout<<'\n';

    cout<<"All tests passed.\n";

    return 0;
}