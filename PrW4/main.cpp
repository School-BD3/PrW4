#include <iostream>
#include <limits>
#include <vector>
#include <random>
#include <string>

using namespace std;

int getMenuChoice() {
    int value;
    while (true) {
        cout << "Select option: ";
        cin >> value;
        if (cin.fail() || value < 0 || value > 3) {
            cout << "Invalid input. Enter number between 0 and 3.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

int getPositiveInt(const string& prompt, int minVal = 1, int maxVal = 1000000) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < minVal || value > maxVal) {
            cout << "Invalid input. Enter an integer between " << minVal << " and " << maxVal << ".\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

int getDieValue(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < 1 || value > 6) {
            cout << "Invalid input. Enter a number from 1 to 6.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

int getSimChoice() {
    int value;
    while (true) {
        cout << "Select simulation mode: ";
        cin >> value;
        if (cin.fail() || value < 0 || value > 2) {
            cout << "Invalid input. Enter 0, 1 or 2.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
    }
}

int rollDie(mt19937& gen) {
    uniform_int_distribution<> dist(1, 6);
    return dist(gen);
}

int main() {

    mt19937 gen(random_device{}());

    while (true) {

        cout << "\n==== Dice Probability Calculator ====\n";
        cout << "1. Probability for a specific combination\n";
        cout << "2. Probability that all dice show the same number\n";
        cout << "3. Simulation mode\n";
        cout << "0. Exit\n";

        int choice = getMenuChoice();

        if (choice == 0) {
            cout << "Program exited.\n";
            break;
        }

        if (choice == 1) {

            int diceCount = getPositiveInt("Enter number of dice: ", 1, 100);

            vector<int> dice(diceCount);

            for (int i = 0; i < diceCount; i++) {
                dice[i] = getDieValue("Enter value for die " + to_string(i + 1) + " (1-6): ");
            }

            double probability = 1.0;
            for (int i = 0; i < diceCount; i++) probability /= 6.0;

            cout << "Dice values: ";
            for (int v : dice) cout << v << " ";
            cout << "\nProbability of this exact outcome: " << probability << "\n";
        }

        if (choice == 2) {

            int diceCount = getPositiveInt("Enter number of dice: ", 1, 100);

            double probability = 1.0;
            for (int i = 0; i < diceCount - 1; i++) probability /= 6.0;

            cout << "Probability that all dice show the same number: " << probability << "\n";
        }

        if (choice == 3) {

            cout << "\nSimulation modes:\n";
            cout << "1. Simulate exact combination\n";
            cout << "2. Simulate all dice equal\n";
            cout << "0. Back\n";

            int simChoice = getSimChoice();
            if (simChoice == 0) continue;

            int diceCount = getPositiveInt("Enter number of dice: ", 1, 100);
            int trials = getPositiveInt("Enter number of simulations: ", 1, 100000000);

            int success = 0;

            if (simChoice == 1) {

                vector<int> target(diceCount);

                for (int i = 0; i < diceCount; i++) {
                    target[i] = getDieValue("Enter target value for die " + to_string(i + 1) + " (1-6): ");
                }

                for (int t = 0; t < trials; t++) {

                    bool match = true;

                    for (int i = 0; i < diceCount; i++) {
                        if (rollDie(gen) != target[i]) {
                            match = false;
                            break;
                        }
                    }

                    if (match) success++;
                }
            }

            if (simChoice == 2) {

                for (int t = 0; t < trials; t++) {

                    int first = rollDie(gen);
                    bool equal = true;

                    for (int i = 1; i < diceCount; i++) {
                        if (rollDie(gen) != first) {
                            equal = false;
                            break;
                        }
                    }

                    if (equal) success++;
                }
            }

            double probability = (double)success / trials;

            cout << "Successful events: " << success << "\n";
            cout << "Estimated probability: " << probability << "\n";
        }
    }

    return 0;
}