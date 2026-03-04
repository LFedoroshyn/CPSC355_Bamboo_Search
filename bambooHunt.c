#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//Generates a random number between 0 and 9 to represent a type of bamboo
int generateRandomBamboo(){
    return rand() % 10;
}

//Fills the forest array with random bamboo types
void fillForest(int *forest, int width){
    for (int i = 0; i < width; i++){
        for (int j = 0; j < width; j++){
            *(forest + i*width + j) = generateRandomBamboo();
        }
    }
}

//Prints the forest array to the console
void printForest(int *forest, int width, FILE *logFile){
    for (int i = 0; i < width; i++){
        for (int j = 0; j < width; j++){
            printf("%d ", *(forest + i*width + j));
            fprintf(logFile, "%d ", *(forest + i*width + j));
        }
        printf("\n");
        fprintf(logFile, "\n");
    }
}

//Searches the forest for the specified bamboo types and prints the results
void findBamboo(int *forest, int width, int bambooType1, int bambooType2, FILE *logFile){
    //search and print at coordinates
    int found = 0;
    for (int i = 0; i < width; i++){
        for (int j = 0; j < width; j++){
            if (*(forest + i*width + j) == bambooType1){
                printf("Bamboo type %d found at (%d, %d)\n", bambooType1, i, j);
                fprintf(logFile, "Bamboo type %d found at (%d, %d)\n", bambooType1, i, j);
                found += 1;
            } else if (*(forest + i*width + j) == bambooType2 && bambooType2 != bambooType1){
                printf("Bamboo type %d found at (%d, %d)\n", bambooType2, i, j);
                fprintf(logFile, "Bamboo type %d found at (%d, %d)\n", bambooType2, i, j);
                found += 1;
            }
        }
    }
    //print amount found and percent of forest results
    if (bambooType1 == bambooType2){ //if there was only 1 type of bamboo given
        //these if else statements are only for minor grammar changes requried when 1 or 2 bamboos are given.
        float percentageOfForest = (found * 100.0f) / (width * width);
        if (found == 0){
            printf("Mochi is very sad because he could not find any bamboo type %d in the forest.\n", bambooType1);
            fprintf(logFile, "Mochi is very sad because he could not find any bamboo type %d in the forest.\n", bambooType1);
        }
        else {
            printf("Total of %d instances of bamboo type %d found in the forest.\n", found, bambooType1);
            fprintf(logFile, "Total of %d instances of bamboo type %d found in the forest.\n", found, bambooType1);
            printf("This is %f%% of the forest.\n", percentageOfForest);
            fprintf(logFile, "This is %f%% of the forest.\n\n", percentageOfForest);
        }
        return;
    } else { //if there were 2 types of bamboo given
        float percentageOfForest = (found * 100.0f) / (width * width);
        if (found == 0){
            printf("Mochi is extremely devastated because he found neither bamboo type %d nor bamboo type %d in the forest.\n", bambooType1, bambooType2);
            fprintf(logFile, "Mochi is extremely devastated because he found neither bamboo type %d nor bamboo type %d in the forest.\n", bambooType1, bambooType2);
        }
        else {
            printf("Total of %d instances of bamboo types %d and %d found in the forest.\n", found, bambooType1, bambooType2);
            fprintf(logFile, "Total of %d instances of bamboo types %d and %d found in the forest.\n", found, bambooType1, bambooType2);
            printf("This is %f%% of the forest.\n", percentageOfForest);
            fprintf(logFile, "This is %f%% of the forest.\n\n", percentageOfForest);
        }
        return;
   
    }
}


int main(int argc, char *argv[])
{   
    srand(time(NULL)); //seed the random numer generator

    //opens or creates the log file to write to
    FILE *logFile;
    logFile = fopen("bambooHuntLog.txt", "a");
    if (!logFile) {
        printf("Error opening log file!\n");
        return 1;
    }

    //checks if the user provided exactly two arguments
    if (argc != 2) {
        printf("Please provide exactly one positive integer argument; The side length of the square forest.\n");
        return 1;
    }

    //checks the provided argument is a positive integer
    if (atoi(argv[1]) <= 0) {
        printf("Arguments must be positive integers.\n");
        return 1;
    }

    //gets integer values from the command line arguments
    int width = atoi(argv[1]);

    //creates a 2D array to represent the forest
    printf("Mochi is in a %dx%d forest\n", width, width);
    fprintf(logFile, "Mochi is in a %dx%d forest\n", width, width);

    int forest[width][width]; //declares array

    //fills the forest with random 'bamboo' (numbers 0-9) and prints it
    fillForest((int *)forest, width);
    printForest((int *)forest, width, logFile);

    char continuing;
    

    //Main loop to allow multiple searches
    do{
        int mochiPickynessLevel;
        char inputBuffer[100];
        fprintf(logFile, "\nNEW SEARCH:\n\n");
        
        //checks if the user wants 1 or 2 types of bamboo and verifys input
        printf("How many types of bamboo does Mochi want? (1 or 2):\n");
        while(fgets(inputBuffer, sizeof(inputBuffer),stdin)){ //input verification
            if (sscanf(inputBuffer, "%d", &mochiPickynessLevel) == 1){
                if (mochiPickynessLevel == 1 || mochiPickynessLevel == 2){
                    break;
                } else {
                    printf("Invalid Input, Enter the number 1 or 2:\n");
                }
            } else {
                printf("Invalid Input, Enter the number 1 or 2:\n");
            }
        }

        int selectedBamboo1;
        
        
        if(mochiPickynessLevel == 2){//for slight grammar change depending on user choice
            printf("Enter the first type of bamboo Mochi wants (0-9):\n");
        } else {
            printf("Enter the type of bamboo Mochi wants (0-9):\n");
        }

        //gets the type of bamboo the user wants and verifys input
        while(fgets(inputBuffer, sizeof(inputBuffer),stdin)){
            if (sscanf(inputBuffer, "%d", &selectedBamboo1) == 1){
                if (selectedBamboo1 >= 0 && selectedBamboo1 <= 9){
                    break;
                } else {
                    printf("Invalid Input, Enter a number from 0-9:\n");
                }
            } else {
                printf("Invalid Input, Enter a number from 0-9:\n");
            }
        }
        fprintf(logFile, "Mochi is searching for bamboo type %d\n", selectedBamboo1);

        int selectedBamboo2;
        
        //if the user wants 2 types of bamboo, get the second type and verifys input
        if(mochiPickynessLevel == 2){
            printf("Enter the second type of bamboo Mochi wants (0-9):\n");
        
            while(fgets(inputBuffer, sizeof(inputBuffer),stdin)){
                if (sscanf(inputBuffer, "%d", &selectedBamboo2) == 1){
                    if (selectedBamboo2 >= 0 && selectedBamboo2 <= 9){
                        break;
                    } else {
                        printf("Invalid Input, Enter a number from 0-9:\n");
                    }
                } else {
                    printf("Invalid Input, Enter a number from 0-9:\n");
                }
            }
            fprintf(logFile, "Mochi is also searching for bamboo type %d\n", selectedBamboo2);
        } else {
            //if only 1 type of bamboo is wanted, set the second type to be the same as the first
            selectedBamboo2 = selectedBamboo1;
        }
        
        //main search function call
        findBamboo((int *)forest, width, selectedBamboo1, selectedBamboo2, logFile);
        
        //continue?
        printf("Would you like Mochi to search for more bamboo? (y/n)\n");
        fgets(inputBuffer, sizeof(inputBuffer), stdin);
        sscanf(inputBuffer, " %c", &continuing);

    } while (continuing == 'y' || continuing == 'Y');
    
    //end of porgram
    fprintf(logFile,"Mochi is tired and found enough bamboo for today.\n\n\n");
    fclose(logFile);
    return 0;
}




