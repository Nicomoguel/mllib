#include <iostream>
#include <math.h>
#include <string>
#include "../include/Matrix2D.hpp"

using namespace std;



int main(){

    cout<<"Zero matrix 5x5 : \n";

    Matrix2D<int> matrix1 = Matrix2D<int>::zeros(5,5);
    
    matrix1.printMatrix();

    cout<<'\n';

    cout<<"One matrix 7x7: \n";

    Matrix2D<int> matrix2 = Matrix2D<int>::ones(7,7);

    matrix2.printMatrix();

    cout<<'\n';

    cout<<"Identity matrix 10x10: \n";

    Matrix2D<int> matrix3 = Matrix2D<int>::identity(10);

    matrix3.printMatrix();

    cout<<'\n';

    cout<<"Matrix filled with random values 7 x 4: \n";

    Matrix2D<int> matrix4 = Matrix2D<int>::random(7,4, -100, 100);

    matrix4.printMatrix();

    cout<<'\n';


    cout<<"All tests passed.\n";

    return 0;
}