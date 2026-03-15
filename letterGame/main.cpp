#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>
using namespace std;

int randomNumberGenerator(int difficulty) { // Random letter generator
    int easy, normal, hard, randomLetter;

    random_device rd; // Random number generator
    mt19937 generator(rd());

    uniform_int_distribution<int> limitEasy(2, 3);
    uniform_int_distribution<int> limitNormal(4, 6);
    uniform_int_distribution<int> limitHard(7, 9);

    easy = limitEasy(generator);
    normal = limitNormal(generator);
    hard = limitHard(generator);

    switch(difficulty) {
        case 1 : randomLetter = easy; break;
        case 2 : randomLetter = normal; break;
        default : randomLetter = hard; break;
    }

    return randomLetter;
}

int difficultyFunction() { // Function to ask the difficulty
    int difficulty;

    cout << "Enter the difficulty(1, 2, 3): ";
    cin >> difficulty;

    while (cin.fail() || difficulty > 3 || difficulty < 1) {
        cout << "Invalid input. Please input a number from 1 to 3: ";
        cin.clear();
        cin.ignore(10000000, '\n');
        cin >> difficulty;
    }

    return difficulty;
}

void manual() { // To print the manual for the game
    string sentences;

    ifstream file("manual.txt");

    while (getline(file, sentences)) {
        cout << sentences << endl;
    }

    file.close();

    cout << endl;
}

int main () {
    int difficulty, randomLetter; // Declarations

    manual(); // Call the function to print the manual

    difficulty = difficultyFunction(); // Gets the difficulty

    randomLetter = randomNumberGenerator(difficulty); // Gets the total letters

    char playAgain;
    string userAnswer, words;
    
    vector<string> usedAnswer;

    do {
        bool wordFound = false;

        cout << "\nThe number of letter/s is " << randomLetter << endl; // Prints the total numbers
        cout << "Enter your answer: ";

        cin >> userAnswer;

        for (int i = 0; i < usedAnswer.size(); i++) { // Makes sure to not accept words that was answered before
            if (userAnswer == usedAnswer[i]) {
                cout << "Don't use words that you already answered! Please try again: ";
                cin.clear();
                cin.ignore(10000000, '\n');
                cin >> userAnswer;
            }
        }

        if (userAnswer.length() == randomLetter) { // Finds the word in the txt file if it exists
            ifstream file2("words.txt");

            while (file2 >> words) {
                if (userAnswer == words) {
                    cout << "Correct! There is a word like that." << endl;
                    wordFound = true;
                }
            }

            file2.close();
        }

        if (userAnswer.length() != randomLetter || wordFound == false) { // Game over if the answer is wrong
            cout << "No such word exists. Please try again." << endl;
        }

        cout << "Would you like to play again(y or n)? "; // Asks if the user wants to play again
        cin >> playAgain;

        cout << "\n----------------------------------" << endl;

        while (playAgain != 'Y' && playAgain != 'y' && playAgain != 'N' && playAgain != 'n') { // Error handling
            cout << "Invalid answer. Please try again: ";
            cin.clear();
            cin.ignore(1000000, '\n');
            cin >> playAgain;
        }

        if (playAgain == 'N' || playAgain == 'n') {
            cout << "\nThanks for playing. Hope you had fun!" << endl;
            break;
        }

        else {
            randomLetter = randomNumberGenerator(difficulty);
        }

        usedAnswer.push_back(userAnswer);

    } while (playAgain == 'Y' || playAgain == 'y');
}