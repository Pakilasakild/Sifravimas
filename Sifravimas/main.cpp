// Domantas Navikas Isf-26/1. Šifravimas. //
#include <iostream>
#include <fstream>
#include <string>
#include <map>
using namespace std;
string A[25000];//uzsifruotas
string B[25000];//dalinai issifruotas su bruksneliais

map<char, char> rastiPagrindinesRaides(map<string, int> vienraid, map<string, int> dviraid, map<string, int> triraid, map<string, int> keturraid, map<string, int> penkraid, map<char, char> maxChar);
map<char, char> rastiG(map<string, int> triraid, map<string, int> keturraid, map<string, int> penkraid, map<string, int> septraid, map<char, char> maxChar);
map<char, char> rastiK(map<string, int> keturraid, map<char, char> maxChar);
map<char, char> rastiQ(map<string, int> penkraid, map<string, int> septraid, map<string, int> astraid, map<char, char> maxChar);
map<char, char> rastiX(map<string, int> triraid, map<string, int> penkraid, map<string, int> sesraid, map<string, int> septraid, map<char, char> maxChar);
map<char, char> rastiJ(map<string, int> keturraid, map<string, int> penkraid, map<string, int> sesraid, map<string, int> septraid, map<string, int> astraid, map<char, char> maxChar);
void atstatyti(int n, map<char, char> maxChar);

int main()
{
    ifstream in("uzsifruotastekstas.txt");
    map<string, int> zodziai;
    map<string, int> vienraid;
    map<string, int> dviraid;
    map<string, int> triraid;
    map<string, int> penkraid;
    map<string, int> keturraid;
    map<string, int> sesraid;
    map<string, int> septraid;
    map<string, int> astraid;
    map<char, char> maxChar;
    int n = 0;
    string x;
    while (in >> x)
    {
        string y = "";
        A[n] = x;
        for (int i = 0; i < x.length(); i++)
            y += '_';
        B[n] = y;
        zodziai[x]++;
        if (x.length() == 1)
            vienraid[x]++;
        if (x.length() == 2)
            dviraid[x]++;
        if (x.length() == 3)
            triraid[x]++;
        if (x.length() == 4)
            keturraid[x]++;
        if (x.length() == 5)
            penkraid[x]++;
        if (x.length() == 6)
            sesraid[x]++;
        if (x.length() == 7)
            septraid[x]++;
        if (x.length() == 8)
            astraid[x]++;
        n++;
    }
    in.close();

    /*for (auto i: keturraid)
    {
        if (i.second > 5)
            cout << i.first << " " << i.second << endl;
    }*/

    maxChar = rastiPagrindinesRaides(vienraid, dviraid, triraid, keturraid, penkraid, maxChar);
    maxChar = rastiG(triraid, keturraid, penkraid, septraid, maxChar);
    maxChar = rastiK(keturraid, maxChar);
    maxChar = rastiQ(penkraid, septraid, astraid, maxChar);
    maxChar = rastiX(triraid, penkraid, sesraid, septraid, maxChar);
    maxChar = rastiJ(keturraid, penkraid, sesraid, septraid, astraid, maxChar);

    atstatyti(n, maxChar);

    //cout << "\nA yra " << maxChar['A'] << "\nG " << maxChar['G'] << "\nI " << maxChar['I'] << "\nN " << maxChar['N'] << "\nS " << maxChar['S'] << "\nT " << maxChar['T'] << endl;
    //cout << "\nA yra " << maxChar['A'] << "\nR " << maxChar['R'] << "\nN " << maxChar['N'] << "\nT " << maxChar['T'] << "\nE " << maxChar['E'] << "\nO " << maxChar['O'] << "\nS " << maxChar['S'] << "\nI " << maxChar['I'] << "\nH " << maxChar['H'] << "\nB " << maxChar['B'] << "\nI " << maxChar['I'] << "\nF " << maxChar['F'] << "\nG " << maxChar['G'] << endl;
    ofstream out("tikrastekstas.txt");
    for (int i = 0; i < n; i++)
    {
        out << B[i] << " ";
    }
    out.close();
    return 0;
}

map<char, char> rastiPagrindinesRaides(map<string, int> vienraid, map<string, int> dviraid, map<string, int> triraid, map<string, int> keturraid, map<string, int> penkraid, map<char, char> maxChar)
{
    int max = 0;

    for (auto i : vienraid)
        if (i.second > max) // A, A raide
        {
            max = i.second;
            maxChar['A'] = i.first[0];
        }

    max = 0;
    for (auto i : triraid)
        if (i.second > max && i.first[0] == maxChar['A']) // AND, N ir D raides
        {
            max = i.second;
            maxChar['N'] = i.first[1];
            maxChar['D'] = i.first[2];
        }
    max = 0;
    for (auto i : triraid) // THE, T, H ir E raides
        if (i.second > max && i.first[0] != maxChar['A'])
        {
            max = i.second;
            maxChar['T'] = i.first[0];
            maxChar['H'] = i.first[1];
            maxChar['E'] = i.first[2];
        }
    max = 0;
    for (auto i : dviraid) // TO, O raide
    {
        if (i.second > max && i.first[0] == maxChar['T'] && i.first[0] != maxChar['A'])
        {
            max = i.second;
            maxChar['O'] = i.first[1];
        }
    }
    max = 0;
    for (auto i : dviraid) // AS, S raide
    {
        if (i.second > max && i.first[0] == maxChar['A'] && i.first[1] != maxChar['N'] && i.first[1] != maxChar['T'])
        {
            max = i.second;
            maxChar['S'] = i.first[1];
        }
    }
    max = 0;
    for (auto i : dviraid) // IN, I raide
    {
        if (i.second > max && i.first[0] != maxChar['A'] && i.first[0] != maxChar['E'] && i.first[1] == maxChar['N'])
        {
            max = i.second;
            maxChar['I'] = i.first[0];
        }
    }
    max = 0;
    for (auto i : dviraid) //OF, F raide
    {
        if (i.second > max && i.first[0] == maxChar['O'] && i.first[1] != maxChar['N'])
        {
            max = i.second;
            maxChar['F'] = i.first[1];
        }
    }

    max = 0;
    for (auto i : dviraid) //OR, R raide
    {
        if (i.second > max && i.first[0] == maxChar['O'] && i.first[1] != maxChar['N'] && i.first[1] != maxChar['F'])
        {
            max = i.second;
            maxChar['R'] = i.first[1];
        }
    }
    max = 0;
    for (auto i : penkraid) // WHICH, W ir C raides
    {
        if (i.second > max && i.first[1] == maxChar['H'] && i.first[2] == maxChar['I'] && i.first[4] == maxChar['H'])
        {
            max = i.second;
            maxChar['W'] = i.first[0];
            maxChar['C'] = i.first[3];
        }
    }
    max = 0;
    for (auto i : dviraid) // BY, B ir Y raides
    {
        if (i.second > max && i.first[1] != maxChar['E'] && i.first[0] != maxChar['T'] && i.first[0] != maxChar['A'] && i.first[1] != maxChar['N'] && i.first[0] != maxChar['I'] && i.first[0] != maxChar['O'] && i.first[0] != maxChar['W'] && i.first[0] != maxChar['H'] && i.first[0] != maxChar['S'] && i.first[0] != maxChar['D'])
        {
            max = i.second;
            maxChar['B'] = i.first[0];
            maxChar['Y'] = i.first[1];
            //cout << i.first << endl;
        }
    }
    max = 0;
    for (auto i : keturraid) // FROM, M raide
    {
        if (i.second > max && i.first[0] == maxChar['F'] && i.first[1] == maxChar['R'] && i.first[2] == maxChar['O'])
        {
            max = i.second;
            maxChar['M'] = i.first[3];
        }
    }
    max = 0;
    for (auto i : keturraid) // USED, U raide
    {
        if (i.second > max && i.first[1] == maxChar['S'] && i.first[2] == maxChar['E'] && i.first[3] == maxChar['D'])
        {
            max = i.second;
            maxChar['U'] = i.first[0];
        }
    }
    if (maxChar['U'] == 0)
    {
        max = 0;
        for (auto i : triraid) // BUT, U raide (KItas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['B'] && i.first[2] == maxChar['T'])
            {
                max = i.second;
                maxChar['U'] = i.first[1];
            }
        }
    }
    max = 0;
    for (auto i : keturraid) // HAVE, V raide
    {
        if (i.second > max && i.first[0] == maxChar['H'] && i.first[1] == maxChar['A'] && i.first[3] == maxChar['E'])
        {
            max = i.second;
            maxChar['V'] = i.first[2];
        }
    }
    if (maxChar['V'] == 0)
    {
        max = 0;
        for (auto i : keturraid) // OVER, V raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['O'] && i.first[2] == maxChar['E'] && i.first[3] == maxChar['R'])
            {
                max = i.second;
                maxChar['V'] = i.first[1];
            }
        }
    }
    max = 0;
    for (auto i : dviraid) // UP, P raide
    {
        if (i.second > max && i.first[0] == maxChar['U'] && i.first[1] != maxChar['S'] && i.first[1] != maxChar['N'] && i.first[1] != maxChar['V'])
        {
            max = i.second;
            maxChar['P'] = i.first[1];
        }
    }
    if (maxChar['P'] == 0) // PART, P raide (Kitas bandymas)
    {
        max = 0;
        for (auto i : keturraid)
        {
            if (i.second > max && i.first[1] == maxChar['A'] && i.first[2] == maxChar['R'] && i.first[3] == maxChar['T'] && i.first[0] != maxChar['C'] && i.first[0] != maxChar['D'] && i.first[0] != maxChar['H'] && i.first[0] != maxChar['M'] && i.first[0] != maxChar['T'] && i.first[0] != maxChar['W'])
            {
                max = i.second;
                maxChar['P'] = i.first[0];
            }
        }
    }
    if (maxChar['P'] == 0) // POOR, P raide (Kitas bandymas)
    {
        max = 0;
        for (auto i : keturraid)
        {
            if (i.second > max && i.first[1] == maxChar['O'] && i.first[2] == maxChar['O'] && i.first[3] == maxChar['R'] && i.first[0] != maxChar['D'])
            {
                max = i.second;
                maxChar['P'] = i.first[0];
            }
        }
    }
    max = 0;
    for (auto i : triraid)// ALL, L raide
    {
        if (i.second > max && i.first[0] == maxChar['A'] && i.first[2] == i.first[1])
        {
            max = i.second;
            maxChar['L'] = i.first[1];
        }
    }
    max = 0;
    for (auto i : keturraid)// SIZE, Z raide
    {
        if (i.second > max && i.first[0] == maxChar['S'] && i.first[1] == maxChar['I'] && i.first[3] == maxChar['E'] && i.first[2] != maxChar['T'] && i.first[2] != maxChar['D'] && i.first[2] != maxChar['N'] && i.first[2] != maxChar['R'])
        {
            max = i.second;
            maxChar['Z'] = i.first[2];
        }
    }

    return maxChar;
}

map<char, char> rastiG(map<string, int> triraid, map<string, int> keturraid, map<string, int> penkraid, map<string, int> septraid, map<char, char> maxChar)
{
    int max = 0;
    for (auto i : keturraid) //HIGH, G raide
    {
        if (i.second > max && i.first[0] == maxChar['H'] && i.first[1] == maxChar['I'] && i.first[3] == maxChar['H'])
        {
            max = i.second;
            maxChar['G'] = i.first[2];
        }
    }

    if (maxChar['G'] == 0)
    {
        max = 0;
        for (auto i : triraid) //AGE, G raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['A'] && i.first[2] == maxChar['E'] && i.first[1] != maxChar['R'] && i.first[1] != maxChar['T'] && i.first[1] != maxChar['C'] && i.first[1] != maxChar['P'])
            {
                max = i.second;
                maxChar['G'] = i.first[1];
            }
        }
    }

    if (maxChar['G'] == 0)
    {
        max = 0;
        for (auto i : keturraid)// GOOD, G raide (Kitas bandymas)
        {
            if (i.second > max && i.first[1] == maxChar['O'] && i.first[2] == maxChar['O'] && i.first[3] == maxChar['D'] && i.first[0] != maxChar['H'] && i.first[0] != maxChar['M'] && i.first[0] != maxChar['W'] && i.first[0] != maxChar['F'])
            {
                max = i.second;
                maxChar['G'] = i.first[0];
            }
        }
    }
    if (maxChar['G'] == 0)
    {
        max = 0;
        for (auto i : penkraid)// AGAIN, G raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['A'] && i.first[2] == maxChar['A'] && i.first[3] == maxChar['I'] && i.first[4] == maxChar['N'])
            {
                max = i.second;
                maxChar['G'] = i.first[1];
            }
        }
    }
    if (maxChar['G'] == 0)
    {
        max = 0;
        for (auto i : septraid)// THROUGH, G raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['T'] && i.first[1] == maxChar['H'] && i.first[2] == maxChar['R'] && i.first[3] == maxChar['O'] && i.first[4] == maxChar['U'] && i.first[6] == maxChar['H'])
            {
                max = i.second;
                maxChar['G'] = i.first[5];
            }
        }
    }

    return maxChar;
}

map<char, char> rastiK(map<string, int> keturraid, map<char, char> maxChar)
{
    int max = 0;
    for (auto i : keturraid)// MAKE, K raide
    {
        if (i.second > max && i.first[0] == maxChar['M'] && i.first[1] == maxChar['A'] && i.first[3] == maxChar['E'] && i.first[2] != maxChar['D'] && i.first[2] != maxChar['T'] && i.first[2] != maxChar['N'] && i.first[2] != maxChar['L'])
        {
            max = i.second;
            maxChar['K'] = i.first[2];
        }
    }
    if (maxChar['K'] == 0)
    {
        max = 0;
        for (auto i : keturraid)// ROCK, K raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['R'] && i.first[1] == maxChar['O'] && i.first[2] == maxChar['C'])
            {
                max = i.second;
                maxChar['K'] = i.first[3];
            }
        }
    }
    if (maxChar['K'] == 0)
    {
        max = 0;
        for (auto i : keturraid) // LACK, K raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['L'] && i.first[1] == maxChar['A'] && i.first[2] == maxChar['C'] && i.first[3] != maxChar['E'])
            {
                max = i.second;
                maxChar['K'] = i.first[3];
            }
        }
    }
    if (maxChar['K'] == 0)
    {
        max = 0;
        for (auto i : keturraid) // TAKE, K raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['T'] && i.first[1] == maxChar['A'] && i.first[3] == maxChar['E'] && i.first[2] != maxChar['L'] && i.first[2] != maxChar['M'] && i.first[2] != maxChar['P'] && i.first[2] != maxChar['R'])
            {
                max = i.second;
                maxChar['K'] = i.first[2];
            }
        }
    }
    if (maxChar['K'] == 0)
    {
        max = 0;
        for (auto i : keturraid) // BACK, K raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['B'] && i.first[1] == maxChar['A'] && i.first[2] == maxChar['C'] && i.first[3] != maxChar['H'])
            {
                max = i.second;
                maxChar['K'] = i.first[3];
            }
        }
    }

    return maxChar;
}

map<char, char> rastiQ(map<string, int> penkraid, map<string, int> septraid, map<string, int> astraid, map<char, char> maxChar)
{
    int max = 0;
    for (auto i : septraid)// QUALITY, Q raide
    {
        if (i.second > max && i.first[1] == maxChar['U'] && i.first[2] == maxChar['A'] && i.first[3] == maxChar['L'] && i.first[4] == maxChar['I'] && i.first[5] == maxChar['T'] && i.first[6] == maxChar['Y'] && i.first[2] != maxChar['D'])
        {
            max = i.second;
            maxChar['Q'] = i.first[0];
        }
    }
    if (maxChar['Q'] == 0)
    {
        max = 0;
        for (auto i : penkraid)// QUICK, Q raide (Kitas bandymas)
        {
            if (i.second > max && i.first[1] == maxChar['U'] && i.first[2] == maxChar['I'] && i.first[3] == maxChar['C'] && i.first[4] == maxChar['K'])
            {
                max = i.second;
                maxChar['Q'] = i.first[0];
            }
        }
    }
    if (maxChar['Q'] == 0)
    {
        max = 0;
        for (auto i : penkraid)// EQUAL, Q raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['E'] && i.first[2] == maxChar['U'] && i.first[3] == maxChar['A'] && i.first[4] == maxChar['L'])
            {
                max = i.second;
                maxChar['Q'] = i.first[1];
            }
        }
    }
    if (maxChar['Q'] == 0)
    {
        max = 0;
        for (auto i : astraid) // EQUALITY, Q raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['E'] && i.first[2] == maxChar['U'] && i.first[3] == maxChar['A'] && i.first[4] == maxChar['L'] && i.first[5] == maxChar['I'] && i.first[6] == maxChar['T'] && i.first[7] == maxChar['Y'])
            {
                max = i.second;
                maxChar['Q'] = i.first[1];
            }
        }
    }
    if (maxChar['Q'] == 0)
    {
        max = 0;
        for (auto i : penkraid) // QUEST, Q raide (Kitas bandymas)
        {
            if (i.second > max && i.first[1] == maxChar['U'] && i.first[2] == maxChar['E'] && i.first[3] == maxChar['S'] && i.first[4] == maxChar['T'])
            {
                max = i.second;
                maxChar['Q'] = i.first[0];
            }
        }
    }
    if (maxChar['Q'] == 0)
    {
        max = 0;
        for (auto i : astraid) // REQUIRED(S), Q raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['R'] && i.first[1] == maxChar['E'] && i.first[3] == maxChar['U'] && i.first[4] == maxChar['I'] && i.first[5] == maxChar['R'] && i.first[6] == maxChar['E'] && (i.first[7] == maxChar['D'] || i.first[7] == maxChar['S']))
            {
                max = i.second;
                maxChar['Q'] = i.first[2];
            }
        }
    }
    if (maxChar['Q'] == 0)
    {
        max = 0;
        for (auto i : septraid) // QUARTER, Q raide (Kitas bandymas)
        {
            if (i.second > max && i.first[1] == maxChar['U'] && i.first[2] == maxChar['A'] && i.first[3] == maxChar['R'] && i.first[4] == maxChar['T'] && i.first[5] == maxChar['E'] && i.first[6] == maxChar['R'])
            {
                max = i.second;
                maxChar['Q'] = i.first[0];
            }
        }
    }
    if (maxChar['Q'] == 0)
    {
        max = 0;
        for (auto i : penkraid) // QUEEN, Q raide (Kitas bandymas)
        {
            if (i.second > max && i.first[1] == maxChar['U'] && i.first[2] == maxChar['E'] && i.first[3] == maxChar['E'] && i.first[4] == maxChar['N'])
            {
                max = i.second;
                maxChar['Q'] = i.first[0];
            }
        }
    }

    return maxChar;
}

map<char, char> rastiX(map<string, int> triraid, map<string, int> penkraid, map<string, int> sesraid, map<string, int> septraid, map<char, char> maxChar)
{
    int max = 0;
    for (auto i : septraid)// EXAMPLE, X raide
    {
        if (i.second > max && i.first[0] == maxChar['E'] && i.first[2] == maxChar['A'] && i.first[3] == maxChar['M'] && i.first[4] == maxChar['P'] && i.first[5] == maxChar['L'] && i.first[6] == maxChar['E'])
        {
            max = i.second;
            maxChar['X'] = i.first[1];
        }
    }
    if (maxChar['X'] == 0)
    {
        max = 0;
        for (auto i : triraid)// MAX OR WAX, X raide (Kitas bandymas)
        {
            if (i.second > max && (i.first[0] == maxChar['M'] || i.first[0] == maxChar['W']) && i.first[1] == maxChar['A'] && i.first[2] != maxChar['N'] && i.first[2] != maxChar['P'] && i.first[2] != maxChar['T'] && i.first[2] != maxChar['Y'] && i.first[2] != maxChar['R'] && i.first[2] != maxChar['S'] && i.first[2] != maxChar['O'] && i.first[2] != maxChar['D'])
            {
                max = i.second;
                maxChar['X'] = i.first[2];
            }
        }
    }
    if (maxChar['X'] == 0)
    {
        max = 0;
        for (auto i : triraid)// SIX OR MIX, X raide (Kitas bandymas)
        {
            if (i.second > max && (i.first[0] == maxChar['S'] || i.first[0] == maxChar['M']) && i.first[1] == maxChar['I'] && i.first[2] != maxChar['N'] && i.first[2] != maxChar['T'] && i.first[2] != maxChar['R'] && i.first[2] != maxChar['D'] && i.first[2] != maxChar['O'] && i.first[2] != maxChar['D'])
            {
                max = i.second;
                maxChar['X'] = i.first[2];
            }
        }
    }
    if (maxChar['X'] == 0)
    {
        max = 0;
        for (auto i : penkraid) // MIXED, X raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['M'] && i.first[1] == maxChar['I'] && i.first[3] == maxChar['E'] && i.first[4] == maxChar['D'])
            {
                max = i.second;
                maxChar['X'] = i.first[2];
            }
        }
    }
    if (maxChar['X'] == 0)
    {
        max = 0;
        for (auto i : septraid) // EXPRESS, X raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['E'] && i.first[2] == maxChar['P'] && i.first[3] == maxChar['R'] && i.first[4] == maxChar['E'] && i.first[5] == maxChar['S'] && i.first[6] == maxChar['S'])
            {
                max = i.second;
                maxChar['X'] = i.first[1];
            }
        }
    }
    if (maxChar['X'] == 0)
    {
        max = 0;
        for (auto i : septraid) // MAXIMUM, X raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['M'] && i.first[1] == maxChar['A'] && i.first[3] == maxChar['I'] && i.first[4] == maxChar['M'] && i.first[5] == maxChar['U'] && i.first[6] == maxChar['M'])
            {
                max = i.second;
                maxChar['X'] = i.first[2];
            }
        }
    }
    if (maxChar['X'] == 0)
    {
        max = 0;
        for (auto i : sesraid) // EXTEND, X raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['E'] && i.first[2] == maxChar['T'] && i.first[3] == maxChar['E'] && i.first[4] == maxChar['N'] && (i.first[5] == maxChar['D'] || i.first[5] == maxChar['T']))
            {
                max = i.second;
                maxChar['X'] = i.first[1];
            }
        }
    }

    return maxChar;
}

map<char, char> rastiJ(map<string, int> keturraid, map<string, int> penkraid, map<string, int> sesraid, map<string, int> septraid, map<string, int> astraid, map<char, char> maxChar)
{
    int max = 0;
    for (auto i : astraid) // ADJACENT, J raide
    {
        if (i.second > max && i.first[0] == maxChar['A'] && i.first[1] == maxChar['D'] && i.first[3] == maxChar['A'] && i.first[4] == maxChar['C'] && i.first[5] == maxChar['E'] && i.first[6] == maxChar['N'] && i.first[7] == maxChar['T'])
        {
            max = i.second;
            maxChar['J'] = i.first[2];
        }
    }
    if (maxChar['J'] == 0)
    {
        max = 0;
        for (auto i : sesraid) // OBJECT, J raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['O'] && i.first[1] == maxChar['B'] && i.first[3] == maxChar['E'] && i.first[4] == maxChar['C'] && i.first[5] == maxChar['T'])
            {
                max = i.second;
                maxChar['J'] = i.first[2];
            }
        }
    }
    if (maxChar['J'] == 0)
    {
        max = 0;
        for (auto i : septraid) // OBJECTS, J raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['O'] && i.first[1] == maxChar['B'] && i.first[3] == maxChar['E'] && i.first[4] == maxChar['C'] && i.first[5] == maxChar['T'] && i.first[6] == maxChar['S'])
            {
                max = i.second;
                maxChar['J'] = i.first[2];
            }
        }
    }
    if (maxChar['J'] == 0)
    {
        max = 0;
        for (auto i : keturraid) // JUST, J raide (Kitas bandymas)
        {
            if (i.second > max && i.first[1] == maxChar['U'] && i.first[2] == maxChar['S'] && i.first[3] == maxChar['T'] && i.first[0] != maxChar['M'] && i.first[0] != maxChar['D'] && i.first[0] != maxChar['G'] && i.first[0] != maxChar['R'] && i.first[0] != maxChar['B'])
            {
                max = i.second;
                maxChar['J'] = i.first[0];
            }
        }
    }
    if (maxChar['J'] == 0)
    {
        max = 0;
        for (auto i : penkraid) // MAJOR, J raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxChar['M'] && i.first[1] == maxChar['A'] && i.first[3] == maxChar['O'] && i.first[4] == maxChar['R'])
            {
                max = i.second;
                maxChar['J'] = i.first[2];
            }
        }
    }
    if (maxChar['J'] == 0)
    {
        max = 0;
        for (auto i : keturraid) // JUNE, J raide (Kitas bandymas)
        {
            if (i.second > max && i.first[1] == maxChar['U'] && i.first[2] == maxChar['N'] && i.first[3] == maxChar['E'] && i.first[0] != maxChar['M'] && i.first[0] != maxChar['D'] && i.first[0] != maxChar['R'] && i.first[0] != maxChar['T'])
            {
                max = i.second;
                maxChar['J'] = i.first[0];
            }
        }
    }

    return maxChar;
}

void atstatyti(int n, map<char, char> maxChar)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < A[i].length(); j++)
        {
            for (auto p : maxChar)
            {
                if (A[i][j] == p.second)
                    B[i][j] = p.first;
            }
        }
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < A[i].length(); j++)
        {
            if (B[i][j] == '_')
            {
                B[i][j] = 'Z';
            }
        }
    }
}
