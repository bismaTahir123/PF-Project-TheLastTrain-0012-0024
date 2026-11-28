#include "physics.h"
#include "util.h"
#include "state.h"

// a ia array of inventory n is inventory count and x is character symbol
bool hasItem(const char a[], int n, char x)
{
    for (int i = 0; i < n; i++)
        if (a[i] == x)
            return true;
    return false;
}

bool addItem(char a[], int &n, char x)
{
    if (n < 0 || n >= MAX_INVENTORY_CAPACITY)
        return false;
    a[n++] = x;
    return true;
}

bool removeItem(char a[], int &n, char x)
{
    for (int i = 0; i < n; i++)
        if (a[i] == x)
        {
            for (int j = i; j < n - 1; j++)
                a[j] = a[j + 1];
            n--;
            return true;
        }
    return false;
}

void applyResourceDelta(int &e, int &t, int de, int dt)
{
    e = clampInt(e + de, 0, MAX_ENERGY);
    t = clampInt(t + dt, 0, MAX_TIME);
}

void applyScoreDelta(int &s, int d)
{
    s += d;
    if (s < 0)
        s = 0;
}

bool isDirectlyConnected(int ff, int fr, int tf, int tr, const char c[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char &out)
{
    if (ff < 1 || ff > NUM_FLOORS || tf < 1 || tf > NUM_FLOORS || fr < 1 || fr > ROOMS_PER_FLOOR || tr < 1 || tr > ROOMS_PER_FLOOR || (ff == tf && fr == tr))
    {
        return false;
    }
    if (ff == tf && (fr == tr + 1 || tr == fr + 1))
    {
        int room;
        if (fr < tr)
            room = fr;
        else
            room = tr;
        char x = c[ff - 1][room - 1];
        if (x == CONN_DOOR || x == CONN_WINDOW || x == CONN_LOCKED_DOOR)
        {
            out = x;
            return true;
        }
        return false;
    }
    if (fr == 1 && tr == 1 && ((ff == 1 && tf == 2) || (ff == 2 && tf == 1) || (ff == 2 && tf == 3) || (ff == 3 && tf == 2) || (ff == 4 && tf == 5) || (ff == 5 && tf == 4)))
    {
        out = CONN_STAIR;
        return true;
    }
    if ((ff == 1 || ff == 2) && (tf == 1 || tf == 2) && fr >= 2 && fr <= 3 && tr >= 2 && tr <= 3)
    {
        out = CONN_LIFT1;
        return true;
    }
    if (fr == 4 && tr == 4 && (ff == 2 || ff == 4 || ff == 5) && (tf == 2 || tf == 4 || tf == 5) && ff != tf)
    {
        out = CONN_LIFT2;
        return true;
    }
    return false;
}

bool canTraverse(int f, int r, char c, const char a[], int n, int trips, bool active)
{
    if (f < 1 || f > NUM_FLOORS || r < 1 || r > ROOMS_PER_FLOOR)
        return false;
    if (c == CONN_DOOR || c == CONN_WINDOW || c == CONN_STAIR || c == CONN_LIFT1)
        return true;
    if (c == CONN_LOCKED_DOOR)
        return hasItem(a, n, ENT_MASTER_KEY);
    if (c == CONN_LIFT2)
    {
           if (active)
        return hasItem(a, n, ENT_LIFT_PASS);
    return hasItem(a, n, ENT_EMERGENCY_CARD) && trips > 0;
}
    return false;
}
