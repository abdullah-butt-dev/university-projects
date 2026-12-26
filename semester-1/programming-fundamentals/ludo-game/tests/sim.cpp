// sim.cpp - plays hundreds of full computer games and checks the rules.
// Player 0 uses the real computer player; the others move randomly.
#include <cstdio>
#include <cstdlib>
#include "config.h"
#include "state.h"
#include "rules.h"
#include "ai.h"

int main()
{
    srand(777);
    int bad = 0;
    for (int n = 2; n <= 4; n++)
    {
        int finished = 0, wins = 0, games = 400;
        for (int g = 0; g < games; g++)
        {
            startGame(n, 0, g % 4);                       // every start color is tested
            int guard = 0;
            while (state == 1 && guard < 40000)
            {
                int legal[4];
                guard++;
                rollDice();
                int c = legalMoves(active, diceValue, legal);
                if (c == 0) endTurn(diceValue == 6);
                else if (active == 0) moveToken(chooseAI(legal, c));
                else moveToken(legal[rand() % c]);
                for (int p = 0; p < n; p++)
                    for (int t = 0; t < 4; t++)
                        if (tokens[p][t] < -1 || tokens[p][t] > FINISHED) bad++;
            }
            if (state == 2) { finished++; if (winner == 0) wins++; }
        }
        printf("%d players: finished %d/%d, AI wins %.1f%% (fair share %.1f%%)\n", n, finished, games, 100.0 * wins / games, 100.0 / n);
        if (finished != games) bad++;
    }
    printf(bad ? "FAILED (%d problems)\n" : "ALL TESTS PASSED\n", bad);
    return bad ? 1 : 0;
}
