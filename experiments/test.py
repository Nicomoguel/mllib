import numpy as np

A = np.array([[1,2,3],
             [4,5,6]])

print(A.reshape(3,2)) # resize the matrix, rows and cols must be compatible
print()
print(A.flatten()) # turn the matrix into a 1D array
print()
A.fill(1)
print(A)
print()
