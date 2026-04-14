#include <iostream>
#include <cstdlib>
#include <ctime> // for random function

int generateSecretNumber(){
    return (rand() % 100) + 1; // Generates a random number between 1 and 100
}

int askUserInput(){
    int guess{};
    std::cout << "Guess the secret number! Enter your guess: " << "\n";
    std::cin >> guess;
    return guess;
}

// Evaluate number functions; evaluates if it is a multiple, a factor, or the number
bool isAnswer(int guess, int answer){
    return guess == answer;
}

bool isFactor(int guess, int answer){
    return answer % guess == 0;
}

bool isMultiple(int guess, int answer){
    return guess % answer == 0;
}

// Could possibly split this function up
bool evaluateGuess(int guess, int answer){
    if(isAnswer(guess, answer)){
        std::cout << "Congratulations! You guessed the number! It was: " << answer << "\n";
        return true;
    } else if (isFactor(guess,answer)){
        std::cout << "Not quite! But " << guess << " is a factor of the answer!\n";
        return false;
    } else if (isMultiple(guess,answer)){
        std::cout << "Not quite! But " << guess << " is a multiple of the answer!\n";
        return false;
    } else { // May technically not need this else statement
        std::cout << "Wrong! " << guess << " is neither a multiple nor a factor of the answer!\n";
        return false;
    }
}


void runWinLoss(bool hasWon, bool hasLost, int answer){
    if(!hasWon && !hasLost) std::cout << "Guess again!\n";
    else if(hasWon) std::cout << "You win! Thanks for playing :)" << std::endl;
    else if(hasLost) {
    std::cout << "You lose! The answer was: " << answer << ". Better luck next time :(" 
        << std::endl;
    }
}

bool checkLoss(int guessNum, int maxGuesses){
    return guessNum > maxGuesses;
}

int main(){
    // Seed the random function
    std::srand(static_cast<unsigned>(std::time(0)));

    // Default to 5 attempts to get the number
    const int kGuessMax{10};
    
    // Boolean to test if user wins or continue playing
    bool hasWon{false};
    bool hasLost{false};
    
    // int to keep track of guess number
    int guessNum{};
    
    int secretNum{generateSecretNumber()};
    
    // TEST 
    //std::cout << secretNum << "\n";
    
    while(!hasWon && !hasLost){
        hasWon = evaluateGuess(askUserInput(),secretNum);
        guessNum += 1;
        hasLost = checkLoss(guessNum,kGuessMax);
        runWinLoss(hasWon,hasLost,secretNum);
    }

}
