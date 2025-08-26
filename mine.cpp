#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

class mines {
public:
    int bomb;
    int score = 0;
    string board[9] = {"1", "2", "3", "4", "5", "6", "7", "8", "9"};

    mines() {
        srand(time(0));
        bomb = rand() % 9;
    }

    void display_board() {
        cout << endl;
        cout << "|-----------|" << endl;
        cout << "| " << board[0] << " | " << board[1] << " | " << board[2] << " |" << endl;
        cout << "|-----------|" << endl;
        cout << "| " << board[3] << " | " << board[4] << " | " << board[5] << " |" << endl;
        cout << "|-----------|" << endl;
        cout << "| " << board[6] << " | " << board[7] << " | " << board[8] << " |" << endl;
        cout << "|-----------|" << endl;
    }

    void play() {
        int box;
        string mrk;
        cout << "Enter the number of the box: ";
        cin >> box;

        if (box < 1 || box > 9 || board[box - 1] == "M") {
            cout << "Invalid or already marked box. Try again.\n";
            return;
        }

        cout << "Mine or mark: ";
        cin >> mrk;

        if (mrk == "mine") {
            if ((box - 1) == bomb) {
                cout << "You lose, shitty boi" << endl;
                board[bomb] = "💣";
                display_board();
                score = score - 1;
                exit(0);
            } else {
                board[box - 1] = "⛏";
                score = score + 1;
            }
        } else if(mrk == "mark") {
            board[box-1] = "🚩";
        }

        cout << "Score: " << score << endl;
        
        if(score == 8) {
            cout<<"You win."<<endl;
        }
    }
};

int main() {
    mines run;
    while (true) {
        run.display_board();
        run.play();
    }
}
