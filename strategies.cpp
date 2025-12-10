// Names: Nadir Shah (working alone)

#include "ConnectFour.h"
#include "Player.h"
#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <iomanip>

void playGame(Player& p1, Player& p2, ConnectFour& game, bool verbose = true) {
    game.reset();
    while (!game.isGameOver()) {
        Player& current = (game.getCurrentPlayer() == 'X') ? p1 : p2;
        int move = current.getMove(game, game.getCurrentPlayer());
        game.makeMove(move);
        if (verbose) std::cout << game.toString();
    }
    char w = game.getWinner();
    if (w == 'X') { p1.incrementWins(); p2.incrementLosses(); }
    else if (w == 'O') { p1.incrementLosses(); p2.incrementWins(); }
    else { p1.incrementTies(); p2.incrementTies(); }
}

int main(int argc, char* argv[]) {
    bool tournament = (argc > 1 && std::string(argv[1]) == "--tournament");

    if (tournament) {
        std::vector<Player> players;

        players.push_back(Player("First Available", [](const ConnectFour& g, char){ for(int c=0;c<7;c++) if(g.isValidMove(c)) return c; return 0; }));

        // Nadir Shah's 6 strategies
        players.push_back(Player("Nadir_CenterKing", [](const ConnectFour& g, char){ int p[]={3,2,4,1,5,0,6}; for(int c:p) if(g.isValidMove(c)) return c; return 0; }));
        players.push_back(Player("Nadir_Random", [](const ConnectFour& g, char){ std::vector<int> v; for(int c=0;c<7;c++) if(g.isValidMove(c)) v.push_back(c); return v.empty()?0:v[rand()%v.size()]; }));
        players.push_back(Player("Nadir_EdgeLover", [](const ConnectFour& g, char){ int p[]={0,6,1,5,2,4,3}; for(int c:p) if(g.isValidMove(c)) return c; return 0; }));
        players.push_back(Player("Nadir_WinNow", [ ](const ConnectFour& g, char s){ for(int c=0;c<7;c++) if(g.isValidMove(c)){ConnectFour t=g; t.makeMove(c,s); if(t.checkWin(s)) return c; } for(int c=7;c<7;c++) if(g.isValidMove(c)) return c; return 0; }));
        players.push_back(Player("Nadir_Blocker", [ ](const ConnectFour& g, char s){ char o=(s=='X')?'O':'X'; for(int c=0;c<7;c++) if(g.isValidMove(c)){ConnectFour t=g; t.makeMove(c,o); if(t.checkWin(o)) return c; } for(int c=0;c<7;c++) if(g.isValidMove(c)) return c; return 0; }));
        players.push_back(Player("Nadir_Smart", [ ](const ConnectFour& g, char s){ char o=(s=='X')?'O':'X';
            for(int c=0;c<7;c++) if(g.isValidMove(c)){ConnectFour t=g; t.makeMove(c,s); if(t.checkWin(s)) return c; }
            for(int c=0;c<7;c++) if(g.isValidMove(c)){ConnectFour t=g; t.makeMove(c,o); if(t.checkWin(o)) return c; }
            int p[]={3,2,4,1,5,0,6}; for(int c:p) if(g.isValidMove(c)) return c; return 0; }));

        // Run tournament
        std::cout << "=== CONNECT FOUR TOURNAMENT ===\n";
        for(size_t i=0; i<players.size(); ++i)
            for(size_t j=i+1; j<players.size(); ++j)
                for(int k=0; k<10; ++k) {
                    ConnectFour g1; playGame(players[i], players[j], g1, false);
                    ConnectFour g2; playGame(players[j], players[i], g2, false);
                }

        std::cout << "\n=== TOURNAMENT RESULTS ===\n";
        std::cout << std::left << std::setw(20) << "Player" << "Wins   Losses   Ties   Total\n";
        std::cout << std::string(55, '-') << '\n';
        for(const auto& p : players)
            std::cout << std::left << std::setw(20) << p.getName()
                      << p.getWins() << "      " << p.getLosses() << "       " << p.getTies()
                      << "      " << (p.getWins()+p.getLosses()+p.getTies()) << '\n';
    }
    return 0; }
}
