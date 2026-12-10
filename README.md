# Complex-coefficients-system-solver
The purpose of this code is to compute the solutions for a system of **n** equations with complex coefficients. 

Date created: 04.dec.2026

The idea started from my laziness in basis of electronics class when I had to compute the solutions of a system with complex coefficients, thus, this program was born!

Anyone who is as lazy as me when it comes to doing such tedious and complex computations is free to use my contraption.

## Workflow
 - A struct is defined to keep track of the real and imaginary part of the coefficients. The dimension is declared globally so that any function that needs to perform operations on the matrix, knows it's dimension.
 - Because you cannot simply add two objects from a struct several functions are defined such as: addition, multiplication, scalar multiplication.
 - After the dimension of the system is read, the matrix for the coefficients and the vector with the free terms is initialized with the dimension **n** in order to be as memory efficient as possible.
 - After your input, the program asks you if what it got is correct and it gives you the option to change an element if necessary.
 - The extended matrix of the system is built. (This is done in case someone wants to do anything else with the original matrix.)
 - In a for loop it is checked if the element on position i,i can be a pivot and if it can, using elementary operations on rows 0's will be made under the pivot, in the contrary case, the program will terminate.
 - In a second for loop, starting from the pivot of the last row, using the same elementary transformations on rows, 0's will be made on top of the pivot in order to obtain the identity matrix. By doing this, the last column will become the solution of the system.
 - The last step is to display the last column of the matrix, thus showing the solution to the user.

## Limitations
 - Only systems with an unique solution can be computed for now.
 - Due to floating-point arithmetic, the results may not be perfectly accurate because of rounding errors. This is the reason for defining a tolerance value(ERR).
