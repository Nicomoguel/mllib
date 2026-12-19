#ifndef MATRIX2D_H
#define MATRIX2D_H
#include <utility>
#include <math.h>
#include <algorithm>
#include <iterator>
#include <random>
#include <limits>
template<class T>
class Matrix2D{

    public:
    // define constructors
    Matrix2D(); // no args constructor
    Matrix2D(int nRows, int nCols); // row and col constructor
    Matrix2D(int nRows, int nCols, const T* data); // row, col, and data constructor
    Matrix2D(const Matrix2D<T>& inputMatrix); // copy constructor

    // destructor
    ~Matrix2D();

    // print matrix

    void printMatrix() const;

    // configuration
    bool resize(int nRows, int nCols);

    // element access
    T getElement(int row, int col) const;
    bool setElement(int row, int col, T element);
    int getNumRows();
    int getNumCols();
    

    // overload == operator
    bool operator== (const Matrix2D<T>& ref);

    // overload +, - and * operators

    // matrix + matrix
    template <class U> friend Matrix2D<U> operator+ (const Matrix2D<U>& lRef, const Matrix2D<U>& rRef);

    // matrix + scalar
    template <class U> friend Matrix2D<U> operator+ (const Matrix2D<U>& ref, const U& refElem);

    // scalar + matrix
    template <class U> friend Matrix2D<U> operator+ (const U& refElem, const Matrix2D<U>& ref);


    // matrix - matrix
    template <class U> friend Matrix2D<U> operator- (const Matrix2D<U>& lRef, const Matrix2D<U>& rRef);

    // matrix - scalar
    template <class U> friend Matrix2D<U> operator- (const Matrix2D<U>& ref, const U& refElem);

    // scalar - matrix
    template <class U> friend Matrix2D<U> operator- (const U& refElem, const Matrix2D<U>& ref);


    // matrix * matrix
    template <class U> friend Matrix2D<U> operator* (const Matrix2D<U>& lRef, const Matrix2D<U>& rRef);

    // scalar * matrix
    template <class U> friend Matrix2D<U> operator* (const U& scalar, const Matrix2D<U>& ref);

    // matrix * scalar
    template <class U> friend Matrix2D<U> operator* (const Matrix2D<U>& ref, const U& scalar);

    // matrix / scalar
    template<class U> friend Matrix2D<U> operator/ (const Matrix2D<U>& ref, const U& scalar);

    // hadamard product
    Matrix2D<T> hadamard(const Matrix2D<T>& ref);

    // a*e b*f c*g d*h   e f g h

    Matrix2D<T> transpose() const;

    // matrix manipulation functions

    Matrix2D<T> reshape(int newRows, int newCols) const;

    Matrix2D<T> flatten() const;

    Matrix2D<T> row(int rowIndex) const;

    Matrix2D<T> col(int colIndex) const;

    void swapRows(int index1, int index2);

    void swapCols(int index1, int index2);

    void fill(const T& value);

    // matrix reduction functions

    T sum() const;

    T mean() const;

    T max() const;

    T min() const;

    T trace() const;

    double norm() const; // sqrt of the sum of all the squared elements

    // matrix construction methods

    static Matrix2D<T>zeros(int rows, int cols);

    static Matrix2D<T>ones(int rows, int cols);

    static Matrix2D<T>identity(int size);

    static Matrix2D<T>random(int rows, int cols, const T& minimum, const T& maximum);

    // elemental operations
    
    void scaleRow(int index, const T& scalar);

    void addScaledRow(int indexSource, const T& scalar, int indexDest);

    // gaussian elimination

    Matrix2D<T> gaussianElimination() const;

    Matrix2D<T> gaussJordanElimination() const;






    private: 
    int Sub2Ind(int row, int col) const; // convert indexes to linear index

    private:
    T* matrixData;
    int nRows, nCols, nElements;


};

// ===========================================
// CONSTRUCTOR AND DESTRUCTOR FUNCTIONS
// ===========================================

template<class T> // no args constructor
Matrix2D<T>::Matrix2D(){
    nRows = 1;
    nCols = 1;
    nElements = 1;
    matrixData = new T[nElements];
    matrixData[0] = 0.0;
}

template<class T>
Matrix2D<T>::Matrix2D(int nRows, int nCols){
    this->nRows = nRows;
    this->nCols = nCols;
    nElements = nRows * nCols;
    matrixData = new T[nElements];
    for(int i = 0; i < nElements; i++){
        matrixData[i] = 0.0;
    }
}

template<class T>
Matrix2D<T>::Matrix2D(int nRows, int nCols, const T* data){
    this->nRows = nRows;
    this->nCols = nCols;
    nElements = nRows * nCols;
    matrixData = new T[nElements];
    for(int i = 0; i < nElements; i++){
        matrixData[i] = data[i];
    }
}

template<class T>
Matrix2D<T>::Matrix2D(const Matrix2D<T>& inputMatrix){
    nRows = inputMatrix.nRows;
    nCols = inputMatrix.nCols;
    nElements = inputMatrix.nElements;
    matrixData = new T[nElements];
    for(int i = 0; i < nElements; i++){
        matrixData[i] = inputMatrix.matrixData[i];
    }
}

// ===========================================
// DESTRUCTOR FUNCTION
// ===========================================

template<class T>
Matrix2D<T>::~Matrix2D(){
    if(matrixData != nullptr){
        delete[] matrixData;
    }
}

// ===========================================
// PRINT MATRIX
// ===========================================

template<class T>
void Matrix2D<T>::printMatrix() const{
    std::cout<<'\n';
    for(int i = 0; i < nRows; i++){
        for(int j = 0; j < nCols; j++){
            T element = getElement(i, j);
            if(element == T{}) std::cout<<"0 ";
            else std::cout<<element<<' ';
        }
        std::cout<<'\n';
    }
    std::cout<<'\n';
}


// ===========================================
// CONFIGURATION FUNCTION
// ===========================================

template<class T>
bool Matrix2D<T>::resize(int nRows, int nCols){
    this->nRows = nRows;
    this->nCols = nCols;
    nElements = nRows * nCols; // define the new size
    delete[] matrixData; // delete the current matrix
    matrixData = new T[nElements]; // define the new matrix
    if(matrixData != nullptr){
        for(int i = 0; i < nElements; i++){
            matrixData[i] = 0.0; // set the values of the new matrix in zero
        }
        return true;
    }
    else{
        return false;
    }
}

// ===========================================
// ELEMENT ACCESS FUNCTIONS
// ===========================================


template<class T>
T Matrix2D<T>::getElement(int row, int col) const{
    int linearIndex = Sub2Ind(row, col);
    if(linearIndex >= 0) return matrixData[linearIndex];
     return 0.0;
}

template<class T>
bool Matrix2D<T>::setElement(int row, int col, T element){
    int linearIndex = Sub2Ind(row, col);
    if(linearIndex >= 0){
        matrixData[linearIndex] = element;
        return true;
    }
    return false;
}

template<class T>
int Matrix2D<T>::getNumRows(){
    return nRows;
}

template<class T>
int Matrix2D<T>::getNumCols(){
    return nCols;
}

// ===========================================
// OVERLOAD OPERATOR == FUNCTION
// ===========================================

template<class T>
bool Matrix2D<T>::operator==(const Matrix2D<T>& ref){
    if(nRows != ref.nRows || nCols != ref.nCols) return false;
    for(int i = 0; i < nElements; i++){
        if(matrixData[i] != ref.matrixData[i]) return false;
    }
    return true;
}

// ===========================================
// PRIVATE FUNCTION
// ===========================================

template<class T>
int Matrix2D<T>::Sub2Ind(int row, int col) const{
    if(row < nRows && col < nCols){
        return (row * nCols) + col;
    }
    return -1;
}

// ===========================================
// ARITHMETIC OPERATIONS
// ===========================================

// ===========================================
// ADDITION
// ===========================================

template<class T>
Matrix2D<T> operator+(const Matrix2D<T>& lRef, const Matrix2D<T>& rRef){
    int nRows = lRef.nRows;
    int nCols = lRef.nCols;
    int nElements = nRows * nCols;
    T* temp = new T[nElements];
    for(int i = 0; i < nElements; i++){
        temp[i] = lRef.matrixData[i] + rRef.matrixData[i];
    }
    Matrix2D<T> result(nRows, nCols, temp);
    delete[] temp;
    return result;
}

template<class T>
Matrix2D<T> operator+(const Matrix2D<T>& ref, const T& refElem){
    int nRows = ref.nRows;
    int nCols = ref.nCols;
    int nElements = nRows * nCols;
    T* temp = new T[nElements];
    for(int i = 0; i < nElements; i++){
        temp[i] = ref.matrixData[i] + refElem;
    }
    Matrix2D<T> result(nRows, nCols, temp);
    delete[] temp;
    return result;
}

template<class T>
Matrix2D<T> operator+(const T& refElem, const Matrix2D<T>& ref){
    int nRows = ref.nRows;
    int nCols = ref.nCols;
    int nElements = nRows * nCols;
    T* temp = new T[nElements];
    for(int i = 0; i < nElements; i++){
        temp[i] = refElem + ref.matrixData[i];
    }
    Matrix2D<T> result(nRows, nCols, temp);
    delete[] temp;
    return result;
}

// ===========================================
// SUBTRACTION
// ===========================================

template<class T>
Matrix2D<T> operator-(const Matrix2D<T>& lRef, const Matrix2D<T>& rRef){
    int nRows = lRef.nRows;
    int nCols = lRef.nCols;
    int nElements = nRows * nCols;
    T* temp = new T[nElements];
    for(int i = 0; i < nElements; i++){
        temp[i] = lRef.matrixData[i] - rRef.matrixData[i];
    }
    Matrix2D<T> result(nRows, nCols, temp);
    delete[] temp;
    return result;
}

template<class T>
Matrix2D<T> operator-(const Matrix2D<T>& ref, const T& refElem){
    int nRows = ref.nRows;
    int nCols = ref.nCols;
    int nElements = nRows * nCols;
    T* temp = new T[nElements];
    for(int i = 0; i < nElements; i++){
        temp[i] = ref.matrixData[i] - refElem;
    }
    Matrix2D<T> result(nRows, nCols, temp);
    delete[] temp;
    return result;
}

template<class T>
Matrix2D<T> operator-(const T& refElem, const Matrix2D<T>& ref){
    int nRows = ref.nRows;
    int nCols = ref.nCols;
    int nElements = nRows * nCols;
    T* temp = new T[nElements];
    for(int i = 0; i < nElements; i++){
        temp[i] = refElem - ref.matrixData[i];
    }
    Matrix2D<T> result(nRows, nCols, temp);
    delete[] temp;
    return result;
}

// ===========================================
// MULTIPLICATION
// ===========================================

template<class T>
Matrix2D<T> operator*(const Matrix2D<T>& lRef, const Matrix2D<T>& rRef){

    if(lRef.nCols == rRef.nRows){
        T* temp = new T[lRef.nRows * rRef.nCols];

        // loop through each row of the lRef
        for(int i = 0; i < lRef.nRows; i++){
            // loop through each column on the rRef
            for(int j = 0; j < rRef.nCols; j++){

                T element = 0.0;

                // loop through each element of this lRef row
                for(int k = 0; k < lRef.nCols; k++){
                    int lRefLinearIndex = (i * lRef.nCols) + k; // lRef[i][k]
                    int rRefLinearIndex = (k * rRef.nCols) + j; // rRef[k][j]
                    element += (lRef.matrixData[lRefLinearIndex] * rRef.matrixData[rRefLinearIndex]); // element[i][j] += lRef[i][k] * rRef[k][j]
                }

                int elemLinearIndex = (i * rRef.nCols) + j; // calculate linear [i][j]
                temp[elemLinearIndex] = element;

            }
        }

        Matrix2D result(lRef.nRows, rRef.nCols, temp);
        return result;

    }
    else{
        Matrix2D<T> result(1,1);
        return result;
    }

}

template<class T>
Matrix2D<T> operator*(const T& scalar, const Matrix2D<T>& ref){
    int nRows = ref.nRows;
    int nCols = ref.nCols;
    int nElements = nRows * nCols;
    T* temp = new T[nElements];
    for(int i = 0; i < nElements; i++){
        temp[i] = ref.matrixData[i] * scalar;
    }
    Matrix2D result(nRows, nCols, temp);
    delete[] temp;
    return result;
}

template<class T>
Matrix2D<T> operator*(const Matrix2D<T>& ref, const T& scalar){
    int nRows = ref.nRows;
    int nCols = ref.nCols;
    int nElements = nRows * nCols;
    T* temp = new T[nElements];
    for(int i = 0; i < nElements; i++){
        temp[i] = scalar * ref.matrixData[i];
    }
    Matrix2D result(nRows, nCols, temp);
    delete[] temp;
    return result;
}

// ===========================================
// DIVISION BY SCALAR
// ===========================================

template<class T>
Matrix2D<T> operator/ (const Matrix2D<T>& ref, const T& scalar){
    int nRows = ref.nRows;
    int nCols = ref.nCols;
    int nElements = nRows * nCols;
    T* temp = new T[nElements];
    for(int i = 0; i < nElements; i++){
        temp[i] = ref.matrixData[i] / scalar;
    }
    Matrix2D<T> result(nRows, nCols, temp);
    delete[] temp;
    return result;
}

// ===========================================
// HADAMARD PRODUCT
// ===========================================

template<class T>
Matrix2D<T> Matrix2D<T>::hadamard(const Matrix2D<T>& ref){
    if(nCols != ref.nCols || nRows != ref.nRows){
        Matrix2D<T> result(1,1);
        return result;
    }
    int nCols = this->nCols;
    int nRows = this->nRows;
    int nElements = this->nElements;
    T* temp = new T[nElements];
    for(int i = 0; i < nElements; i++){
        temp[i] = this->matrixData[i] * ref.matrixData[i];
    }
    Matrix2D<T> result(nRows, nCols, temp);
    delete[] temp;
    return result;
}

// ===========================================
// TRANSPOSE MATRIX
// ===========================================

template<class T>
Matrix2D<T> Matrix2D<T>::transpose() const{
    int nCols = this->nRows;
    int nRows = this->nCols;
    int nElements = nCols * nRows;

    T* temp = new T[nElements];

    for(int i = 0; i < this->nRows; i++){
        for(int j = 0; j < this->nCols; j++){
            temp[j * nCols + i] = matrixData[i * nRows + j]; 
        }
    }

    Matrix2D<T> result(nRows, nCols, temp);
    delete[] temp;
    return result;

}

// ===========================================
// MATRIX MANIPULATION FUNCTIONS
// ===========================================

// ===========================================
// RESHAPE MATRIX
// ===========================================
template<class T>
Matrix2D<T> Matrix2D<T>::reshape(int newRows, int newCols) const{
    if(newRows * newCols != this->nElements){
        Matrix2D<T> result(1,1);
        return result;
    }
    int nRows = newRows;
    int nCols = newCols;
    int nElements = nRows * nCols;
    T* temp = new T[nElements];
    int index = 0;
    for(int i = 0; i < nElements; i++){
        temp[i] = matrixData[i];
    }
    Matrix2D<T> result(nRows, nCols, temp);
    delete[] temp;
    return result;
}

// ===========================================
// FLATTEN MATRIX
// ===========================================
template<class T>
Matrix2D<T> Matrix2D<T>::flatten() const{
    T* temp = new T[nElements];
    for(int i = 0; i < nElements; i++){
        temp[i] = matrixData[i];
    }
    Matrix2D<T> result(1,nElements, temp);
    delete[] temp;
    return result;
}

// ===========================================
// GET ROW OR COLUMN OPERATIONS
// ===========================================

template<class T>
Matrix2D<T> Matrix2D<T>::row(int rowIndex) const{
    if(rowIndex < 0 || rowIndex >= nRows){
        Matrix2D<T> result(1,1);
        return result;
    }

    T* temp = new T[nCols];
    for(int i = 0; i < nCols; i++){
        T elem = getElement(rowIndex, i);
        temp[i] = elem;
    }
    Matrix2D<T>result(1, nCols, temp);
    delete[] temp;
    return result;
    
}

template<class T>
Matrix2D<T> Matrix2D<T>::col(int colIndex) const{
    if(colIndex < 0 || colIndex >= nCols){
        Matrix2D<T> result(1,1);
        return result;
    }

    T* temp = new T[nRows];
    for(int i = 0; i < nRows; i++){
        T elem = getElement(i, colIndex);
        temp[i] = elem;
    }
    Matrix2D<T>result(nRows, 1, temp);
    delete[] temp;
    return result; 

}

// ===========================================
// SWAP ROWS AND COLUMNS OPERATIONS
// ===========================================

template<class T>
void Matrix2D<T>::swapRows(int index1, int index2){

    if(index1 < 0 || index1 >= nRows || index2 < 0 || index2 >= nRows){
        return;
    }

    for(int i = 0; i < nCols; i++){
        int linearIndex1 = Sub2Ind(index1, i);
        int linearIndex2 = Sub2Ind(index2, i);
        std::swap(matrixData[linearIndex1], matrixData[linearIndex2]);
    }
}

template<class T>
void Matrix2D<T>::swapCols(int index1, int index2){
    if(index1 < 0 || index1 >= nCols || index2 < 0 || index2 >= nCols){
        return;
    }

    for(int i = 0; i < nRows; i++){
        int linearIndex1 = Sub2Ind(i, index1);
        int linearIndex2 = Sub2Ind(i, index2);
        std::swap(matrixData[linearIndex1], matrixData[linearIndex2]);
    }

}

// ===========================================
// FILL A MATRIX WITH A VALUE
// ===========================================

template<class T>
void Matrix2D<T>::fill(const T& value){
    for(int i = 0; i < nElements; i++){
        matrixData[i] = value;
    }
}

// ===========================================
// SUM OF ALL THE COEFICIENTS OF THE MATRIX
// ===========================================

template<class T>
T Matrix2D<T>::sum() const{
    T elem = 0.0;
    for(int i = 0; i < nElements; i++){
        elem += matrixData[i];
    }
    return elem;
}

// ===========================================
// AVERAGE OF ALL ELEMENTS IN A MATRIX
// ===========================================

template<class T>
T Matrix2D<T>::mean() const{
    T sumOfElements = sum();
    if(nElements == 0) return 0.0;
    return sumOfElements/nElements;
}

// ===========================================
// MAXIMUM AND MINIMUM VALUE IN A MATRIX
// ===========================================

template<class T>
T Matrix2D<T>::max() const{
    T maxElem = matrixData[0];
    for(int i = 1; i < nElements; i++){
        maxElem = std::max(maxElem, matrixData[i]);
    }
    return maxElem;
}

template<class T>
T Matrix2D<T>::min() const{
    T minElem = matrixData[0];
    for(int i = 1; i < nElements; i++){
        minElem = std::min(minElem, matrixData[i]);
    }
    return minElem;
}

// ===========================================
// TRACE OF MATRIX
// ===========================================

template<class T>
T Matrix2D<T>::trace() const{
    T sum = 0.0;
    for(int i = 0; i < nRows; i++){
        for(int j = 0; j < nCols; j++){
            if(i == j){
                int linearIndex = Sub2Ind(i,j);
                sum += matrixData[linearIndex];
            }
        }
    }
    return sum;
}

// ===========================================
// NORM OF MATRIX (FORBENIUS NORM)
// ===========================================

template<class T>
double Matrix2D<T>::norm() const{
    T sum = 0.0;
    for(int i = 0; i < nElements; i++){
        sum += matrixData[i] * matrixData[i];
    }
    return sqrt(sum);
}

// ===========================================
// MATRIX CONSTRUCTION FUNCTIONS
// ===========================================
template<class T>
Matrix2D<T> Matrix2D<T>::zeros(int rows, int cols){
    Matrix2D<T> result(rows, cols);
    return result;
}

template<class T>
Matrix2D<T> Matrix2D<T>::ones(int rows, int cols){
    int nElements = rows * cols;
    T* temp = new T[nElements];
    //std::fill(std::begin(temp), std::end(temp), 1.0);
    std::fill(temp, temp + nElements, T{1});
    Matrix2D<T>result(rows, cols, temp);
    delete[] temp;
    return result;
}

template<class T>
Matrix2D<T> Matrix2D<T>::identity(int size){
    int nElements = size*size;
    T* temp = new T[nElements];
    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
            int linearIndex = i*size + j;
            if(i == j) temp[linearIndex] = 1;
            else temp[linearIndex] = 0;
        }
    }
    Matrix2D<T>result(size, size, temp);
    delete[] temp;
    return result;
}

template<class T>
Matrix2D<T> Matrix2D<T>::random(int rows, int cols, const T& minimum, const T& maximum){
    std::random_device rd;
    std::mt19937 gen(rd());
    int nElements = rows * cols;
    T* temp = new T[nElements];
    if constexpr(std::is_integral_v<T>){ // constexpr 
        // int or long
        std::uniform_int_distribution<> dist(minimum, maximum);
        for(int i = 0; i < nElements; i++){
            T randomVal = dist(gen);
            temp[i] = randomVal;
        }  
    }
    else{
        // float or double std::is_floating_point<T>
        std::uniform_real_distribution<> dist(minimum, maximum);
        for(int i = 0; i < nElements; i++){
            T randomVal = dist(gen);
            temp[i] = randomVal;
        }
    }

    Matrix2D<T> answer(rows, cols, temp);
    delete[] temp;
    return answer;
}

// ===========================================
// ELEMENTAL OPERATIONS
// ===========================================

template<class T>
void Matrix2D<T>::scaleRow(int index, const T& scalar){
    for(int i = 0; i < nCols; i++){
        int linearIndex = Sub2Ind(index, i);
        matrixData[linearIndex] *= scalar;
    }
}

template<class T>
void Matrix2D<T>::addScaledRow(int indexSource, const T& scalar, int indexDest){
    
    for(int i = 0; i < nCols; i++){
        int sourceLinearIndex = Sub2Ind(indexSource, i);
        int destLinearIndex = Sub2Ind(indexDest, i);
        matrixData[destLinearIndex] += (matrixData[sourceLinearIndex] * scalar);
    }

}

// ===========================================
// GAUSSIAN ELIMINATION (ROW ECHELON FORM)
// ===========================================

template<class T>
Matrix2D<T> Matrix2D<T>::gaussianElimination() const{

    static_assert(std::is_floating_point_v<T>, "Please use float or double for gaussian elimination");

    Matrix2D<T> result(*this); // *this represents the actual object
    int rows = nRows;
    int cols = nCols;
    int pivotRow = 0;

    /*
    lo que la IA quiere hacer es buscar el valor con mayor magnitud
    de toda la matriz y con eso calcular la tolerancia
    tol = epsilon * max(rows, cols) * scale
    */

    T scale = T{};

    for(int row = 0; row < rows; row++){
        for(int col = 0; col < cols; col++){
            T value = std::abs(getElement(row, col));
            if(value > scale) scale = value;
        }
    }

    T tol = std::numeric_limits<T>::epsilon() * static_cast<T>(std::max(rows, cols)) * scale;



    for(int col = 0; col < cols && pivotRow < rows; col++){
        int candidate = pivotRow;

        int maxPivot = candidate;

        T maxAbs = T{};

        while(candidate < rows){
            T currElement = result.getElement(candidate, col);
            T currAbs = std::abs(currElement);
            if(currAbs > maxAbs){
                maxAbs = currAbs;
                maxPivot = candidate;
            }
            candidate++;
        }

        if(maxAbs <= tol) continue; // no hay pivote significativo

        result.swapRows(pivotRow, maxPivot);
        T pivot = result.getElement(pivotRow, col);
        
        for(int row = pivotRow + 1; row < rows; row++){
            T factor = result.getElement(row, col) / pivot;
            result.addScaledRow(pivotRow, -factor, row);
            result.setElement(row, col, T{});
        }
        pivotRow++;
    }
    return result;
}

// ===========================================
// GAUSS JORDAN ELIMINATION (REDUCED ROW ECHELON FORM)
// ===========================================

template<class T>
Matrix2D<T> Matrix2D<T>::gaussJordanElimination() const{

    static_assert(std::is_floating_point_v<T>, "Please use float or double for gaussian elimination");

    // row echelon form
    Matrix2D<T> result = (*this).gaussianElimination();

    // reduced row echelon form

    int rows = nRows;
    int cols = nCols;

    // primero, tengo que buscar los pivotes
    // despues, hacer 0 toda la parte superior de esa columna
    //int pivotCol = 0;

    T scale = T{};

    for(int row = 0; row < rows; row++){
        for(int col = 0; col < cols; col++){
            T value = std::abs(getElement(row, col));
            if(value > scale) scale = value;
        }
    }

    T tol = std::numeric_limits<T>::epsilon() * static_cast<T>(std::max(rows, cols)) * scale;

    

    for(int row = rows-1; row >= 0; row--){
        int candidate = 0;
        while(candidate < cols && std::abs(result.getElement(row, candidate)) <= tol){
            result.setElement(row, candidate, T{}); // elemento muy insignificante, lo paso a 0
            candidate++; // es 0 o sea no es un pivote
        }
        if(candidate == cols) continue; // fila de 0's, no hay pivote
        // despues, hacer el pivote 1
        T pivot = result.getElement(row, candidate);
        result.scaleRow(row, T{1} / pivot); // lo multiplicamos por su inverso multiplicativo
        result.setElement(row, candidate, T{1});
        // despues, hacer todos los que estan arriba de el 0
        for(int tempRow = row - 1; tempRow >= 0; tempRow--){
            T factor = result.getElement(tempRow, candidate);
            result.addScaledRow(row, -factor, tempRow);
            result.setElement(tempRow, candidate, T{});
        }
    }
    return result;

}

#endif