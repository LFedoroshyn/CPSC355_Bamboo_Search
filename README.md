# Bamboo Hunt

This is a program that allows users to search an NxN array filled with random numbers 0-9, for whatever number 0-9 they chose.
It is flavoured as a forest Bamboo hunt, where Mochi the panda is interested in finding different kinds of Bamboo.

## Author Information

Made by Logan Fedoroshyn
Programed with C using VSCode
Based on the project description by Joyeeta Barai for CPSC 355 Assignment 1

## Search Algorithm Explaination

I used a simple linear search, that iterated through every element of the forest array. 
Every time it found an element that matched the desired element, it would print the i and j indices of the array, representing where the element was found. 
In addition, with every hit, the 'found' variable was incremented by 1, which would help with the percent found calculation. 

The search function that I created also had functionality to compare each array elements with two desired numbers.
A simple if else-if statement checked if either element matched, OR if only one element was being searched for, the else-if would never run. 

### Example

In this example, the user entered 8 in the command line argument, creating an 8x8 array that was filled with random numbers from 0-9.

    Mochi is in a 8x8 forest
    5 9 4 7 9 4 9 8 
    1 4 8 0 9 3 4 2 
    6 5 1 0 1 7 7 4 
    8 2 1 3 8 2 0 3 
    8 8 0 7 0 0 3 6 
    9 7 4 4 3 2 7 4 
    9 6 4 8 5 8 4 1 
    9 6 5 0 4 9 1 4

If mochi searched for ONLY elements of type 8 AKA the elements revealed in the forest below:

    . . . . . . . 8 
    . . 8 . . . . .
    . . . . . . . .
    8 . . . 8 . . . 
    8 8 . . . . . .
    . . . . . . . .
    . . . 8 . 8 . .
    . . . . . . . . (this array filled with "." is never created!! it is for visual purposes only)

_
    
    Mochi is searching for bamboo type 8

The array would iterate through each element, row by row and column by column.
Starting with 5, then 9, then 4..7..9..4..9..8. As soon as the search hit 8, the program would print: 

    Bamboo type 8 found at (0, 7)

then the search would continue. 
The program would continue to display:

    Bamboo type 8 found at (1, 2)
    Bamboo type 8 found at (3, 0)
    Bamboo type 8 found at (3, 4)
    Bamboo type 8 found at (4, 0)
    Bamboo type 8 found at (4, 1)
    Bamboo type 8 found at (6, 3)
    Bamboo type 8 found at (6, 5)
    Total of 8 instances of bamboo type 8 found in the forest.

Accuratly finding all 8 "8's" in the array. 

The program then calculates the percent of the array filled with 8's using this formula:

(found\*100.0%)/(area of array) = (8\*100.0%)/(8*8) = (800.0%/64) = 12.5%

    This is 12.500000% of the forest.

Once the user is done searching the current array, they can end the loop.

    Mochi is tired and found enough bamboo for today.

