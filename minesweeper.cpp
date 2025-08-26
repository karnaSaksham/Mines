#include<iostream>
#include<vector>
#include<set>
#include<ctime>
#include<iomanip>

using namespace std;

class running {
    public :
    int plot;
    int level;
    vector<string> board;
    set<int> bomb_pos;
    bool out= false;

    int getlevel() {
        cout<<"1.Level 1 \n2.level 2 \n3.level 3" <<endl;
        cin>>level;
        if(level > 3) {
            return 3;
        }
        return level;
    }

    void initialize_board(int level) {
        int size = level * 5;
        board = vector<string>(size * size);
        for(int i=0; i<board.size(); i++) {
            board[i]=to_string(i+1);
        }
    }

    void display_board(int level) {
        int size = level * 5;
        int width = 3;
        cout<<endl<<endl;
        for(int i=0; i<(board.size()); i++) {
            cout<<setw(width)<<board[i]<<" ";

            if((i+1)%(level*5) == 0) {
                cout<<endl;
            }
        }
    }
    
    void generate_bomb(int level) {
        
        int size = level * 5;
        int bomb_count = level * 5; 
        while(bomb_pos.size() < bomb_count) {
            srand(time(0));
            int position = rand() % (size*size);
            bomb_pos.insert(position);
        }

        /*for(int anything : bomb_pos) {
            board[anything] = "B";
        }*/

    }
    
    void get_position() {
        cin>>plot;
        plot--;
        
        if(bomb_pos.find(plot) != bomb_pos.end()) {
            board[plot] = "💣";
            display_board(level);
            cout<<"You lose \n";
            out=true;
        } else {
            
            board[plot] = "🚩";
        }
    }

    bool checkWin() {
        for(int bomb : bomb_pos) {
            if(board[bomb] != "🚩") {
                return false;
            }
        }
        return true;
    }
};

int main() {
    running mine;
    int level = mine.getlevel();
    mine.initialize_board(level);
    mine.generate_bomb(level);
    while(!mine.out) {
        mine.display_board(level);
        mine.get_position();
        mine.checkWin();
    }

    return 0;
}