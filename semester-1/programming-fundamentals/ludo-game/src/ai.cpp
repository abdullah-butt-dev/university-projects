#include "config.h"
#include "state.h"
#include "rules.h"
#include "ai.h"

// How many enemy tokens could land on this track cell with their next roll.
int threat(int idx, int except)
{
    int n = 0;
    for (int p = 0; p < numPlayers; p++)
        for (int t = 0; t < 4 && p != except; t++)
        {
            int q = tokens[p][t];
            if (q < 0 || q > 50) continue;
            for (int d = 1; d <= 6; d++)
                if (q + d <= 50 && trackIndex(seat[p], q + d) == idx) { n++; break; }
        }
    return n;
}

// Scores every legal move (capture, finish, safety, progress) and returns the best token.
int chooseAI(int legal[], int n)
{
    int me = active, onBoard = 0, best = legal[0];
    float bestScore = -1e9f;
    for (int t = 0; t < 4; t++) if (tokens[me][t] >= 0 && tokens[me][t] < FINISHED) onBoard++;

    for (int i = 0; i < n; i++)
    {
        int t = legal[i], pr = tokens[me][t], nx = pr == -1 ? 0 : pr + diceValue;
        bool onTrack = pr >= 0 && pr <= 50;
        int idxNow = onTrack ? trackIndex(seat[me], pr) : -1;
        int idxNext = nx <= 50 ? trackIndex(seat[me], nx) : -1;
        bool safeNow = !onTrack || isSafe(idxNow), safeNext = nx > 50 || isSafe(idxNext);
        float sc = nx * 1.5f;

        if (nx == FINISHED) sc += 1000;
        if (pr == -1) { sc += 250; if (onBoard == 0) sc += 200; }
        if (onTrack && nx > 50) sc += 120;
        if (nx <= 50 && isSafe(idxNext) && pr != -1) sc += 30;
        if (!safeNext)
            for (int p = 0; p < numPlayers; p++)
                for (int k = 0; k < 4 && p != me; k++)
                {
                    int q = tokens[p][k];
                    if (q < 0 || q > 50) continue;
                    int e = trackIndex(seat[p], q), gap = (e - idxNext + 52) % 52;
                    if (gap == 0) sc += 500 + q * 4;                        // capture
                    if (gap >= 1 && gap <= 6 && !isSafe(e)) sc += 12;       // chase
                }
        sc += ((safeNow ? 0 : threat(idxNow, me)) - (safeNext ? 0 : threat(idxNext, me))) * (40 + nx * 2);
        if (sc > bestScore) { bestScore = sc; best = t; }
    }
    return best;
}
