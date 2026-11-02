#include <vector>
#include <iostream>
#include "fancytype.cpp"
#include <unordered_map>
#include <string>

bool debug = 1;

void d(std::string s) {
    if(debug) std::cout << s;
}

class MAP {
    public:
    std::vector<std::vector<int>> field;

    public:
    MAP(int size) {
        
        d("creating map\n");

        for(int i = 0; i < size; i++) {
            field.push_back({});
            for(int j = 0; j < size; j++) {
                field[i].push_back(0);
                d("0 ");
            }
            d("\n");
        }

        d("map created\n");
    }
    void alter_map(std::pair<int, int> f, int new_slot) {
        field[f.first][f.second] = new_slot;
    }
    void print_map() {
        std::cout << "=";
        for(int j = 0; j < field[0].size(); j++) std::cout << "====";
        std::cout << "\n";
        for(int i = 0; i < field.size(); i++) {
            std::cout << "|";
            for(int j = 0; j < field[i].size(); j++) {
                if      (field[i][j] == 0) print("   ");
                else if (field[i][j] == 1) print("%RED  X %RESET");
                else                       print("%BLUE  O %RESET");
                std::cout << "|";
            }
            std::cout << "\n=";
            for(int j = 0; j < field[i].size(); j++) std::cout << "====";
            std::cout << "\n";
        }
    }
    int win_check() {
        // -1 = nothing
        //  0 = win X
        //  1 = win O
        //  2 = tie

        for(int i = 0; i < field.size(); i++) {
            bool same = 1;
            int current = field[i][0];
            for(int j = 0; j < field[i].size(); j++) {
                if(field[i][j] == 0 || field[i][j] != current) {
                    same = 0;
                    break;
                }
            }
            if(same) {
                if(current == 1) return 0;
                if(current == 2) return 1;
            }
        }
        for(int i = 0; i < field.size(); i++) {
            bool same = 1;
            int current = field[0][i];
            for(int j = 0; j < field.size(); j++) {
                if(field[j][i] == 0 || field[j][i] != current) {
                    same = 0;
                    break;
                }
            }
            if(same) {
                if(current == 1) return 0;
                if(current == 2) return 1;
            }
        }
        if(field[0][0] != 0) {
            if(field[0][0] == field[1][1] && field[0][0] == field[2][2]) {
                if(field[0][0] == 1) return 0;
                if(field[0][0] == 2) return 1;
            }
        }
        if(field[0][2] != 0) {
            if(field[0][2] == field[1][1] && field[0][2] == field[2][0]) {
                if(field[0][2] == 1) return 0;
                if(field[0][2] == 2) return 1;
            }
        }
        for(int i = 0; i < field.size(); i++) {
            for(int j = 0; j < field.size(); j++) {
                if(field[i][j] == 0) return -1;
            }
        }
        return 2;
    }
    std::vector<int> calculate_outcomes(int player) {
        int win_X = 0;
        int win_O = 0;
        int tie   = 0;
        std::vector<int> new_results;
        bool full = 1;

        int opponent;
        if(player == 1) opponent = 2;
        else            opponent = 1;

        MAP new_outcome(field.size());
        new_outcome.field = field;
        for(int i = 0; i < new_outcome.field.size(); i++) {
            for(int j = 0; j < new_outcome.field[i].size(); j++) {
                if(new_outcome.field[i][j] == 0) {
                    full = 0;

                    new_outcome.alter_map({i,j}, player);
                    switch(new_outcome.win_check()) {
                        case -1:
                        new_results = new_outcome.calculate_outcomes(opponent);
                        win_X += new_results[0];
                        win_O += new_results[1];
                        tie   += new_results[2];
                        break;

                        case 0:
                        win_X++;
                        break;

                        case 1:
                        win_O++;
                        break;

                        case 2:
                        tie++;
                        break;
                    }
                    new_outcome.alter_map({i,j}, 0);
                }
            }
        }
        return {win_X, win_O, tie};
    }

    void make_ai_move(int player) {
        std::vector<std::vector<int>> possible_moves;
        int opponent;
        if(player == 1) opponent = 2;
        else            opponent = 1;

        int wins_for;
        if(player == 1) wins_for = 0;
        if(player == 2) wins_for = 1;

        MAP new_field(field.size());
        new_field.field = field;
    
        for(int i = 0; i < field.size(); i++) {
            for(int j = 0; j < field.size(); j++) {
                if(new_field.field[i][j] == 0) {
                    new_field.field[i][j] = opponent;
                    if(new_field.win_check() == opponent-1) {
                        new_field.field[i][j] = player;
                        field = new_field.field;
                        return;
                    }
                    new_field.field[i][j] = player;
                    if(new_field.win_check() == player-1) {
                        field = new_field.field;
                        return;
                    }
                    std::vector<int> outcomes = new_field.calculate_outcomes(opponent);
                    possible_moves.push_back({i, j, outcomes[wins_for]-outcomes[!wins_for]});
                    new_field.field[i][j] = 0;
                }
            }
        }
        std::vector<int> winner_slot = possible_moves[0];

        for(int i = 0; i < possible_moves.size(); i++) {
            if(debug) {
                std::cout << "\nMove " << i << " : " << possible_moves[i][2];
            }
            if(possible_moves[i][2] > winner_slot[2]) winner_slot = possible_moves[i];
        }
        if(debug) std::cout << "\nBest: " << winner_slot[0] << " " << winner_slot[1] << " " << winner_slot[2];
        field[winner_slot[0]][winner_slot[1]] = player;
    }
};

int main() {
    debug = 0;

    while(1) {
        MAP m(3);
        m.field = {
            {0,0,0},
            {0,0,0},
            {0,0,0}
        };
        while(1) {
            m.print_map();

            bool valid = 0;
            int y, x;

            while(!valid) {
                valid = 0;
                std::cout << "\n Y = ";
                std::cin >> y;
                std::cout << "\n X = ";
                std::cin >> x;
                if(m.field[y-1][x-1] == 0) valid = 1;
            }
            m.alter_map({y-1,x-1}, 1);
            if(m.win_check() != -1) break;

            m.make_ai_move(2);
            if(m.win_check() != -1) break;
            
        }
        std::cout << "\n";
        headLine('/');
        std::cout << "\n\n";
        m.print_map();
        std::cout << "\n";
        headLine('/');
        std::cout << "\n\n";
    }
}