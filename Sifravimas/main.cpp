// Domantas Navikas Isf-26/1. Šifravimas. //
#include <iostream>
#include <fstream>
#include <string>
#include <map>
using namespace std;
string A[25000];//uzsifruotas
string B[25000];//dalinai issifruotas su bruksneliais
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
    char maxA = 0, maxB = 0, maxC = 0, maxD = 0, maxE = 0, maxF = 0, maxG = 0, maxH = 0, maxI = 0, maxJ = 0, maxK = 0, maxL = 0, maxM = 0, maxN = 0, maxO = 0, maxP = 0, maxQ = 0, maxR = 0, maxS = 0, maxT = 0, maxU = 0, maxV = 0, maxW = 0, maxX = 0, maxY = 0, maxZ = 0;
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

    int max = 0;


    for (auto i : vienraid)
        if (i.second > max) // A, A raide
        {
            max = i.second;
            maxA = i.first[0];
        }


    max = 0;
    for (auto i : triraid)
        if (i.second > max && i.first[0] == maxA) // AND, N ir D raides
        {
            max = i.second;
            maxN = i.first[1];
            maxD = i.first[2];
        }
    max = 0;
    for (auto i : triraid) // THE, T, H ir E raides
        if (i.second > max && i.first[0] != maxA)
        {
            max = i.second;
            maxT = i.first[0];
            maxH = i.first[1];
            maxE = i.first[2];
        }
    max = 0;
    for (auto i : dviraid) // TO, O raide
    {
        if (i.second > max && i.first[0] == maxT && i.first[0] != maxA)
        {
            max = i.second;
            maxO = i.first[1];
        }
    }
    max = 0;
    for (auto i : dviraid) // AS, S raide
    {
        if (i.second > max && i.first[0] == maxA && i.first[1] != maxN && i.first[1] != maxT)
        {
            max = i.second;
            maxS = i.first[1];
        }
    }
    max = 0;
    for (auto i : dviraid) // IN, I raide
    {
        if (i.second > max && i.first[0] != maxA && i.first[0] != maxE && i.first[1] == maxN)
        {
            max = i.second;
            maxI = i.first[0];
        }
    }
    max = 0;
    for (auto i : dviraid) //OF, F raide
    {
        if (i.second > max && i.first[0] == maxO && i.first[1] != maxN)
        {
            max = i.second;
            maxF = i.first[1];
        }
    }

    max = 0;
    for (auto i : dviraid) //OR, R raide
    {
        if (i.second > max && i.first[0] == maxO && i.first[1] != maxN && i.first[1] != maxF)
        {
            max = i.second;
            maxR = i.first[1];
        }
    }
    max = 0;
    for (auto i : penkraid) // WHICH, W ir C raides
    {
        if (i.second > max && i.first[1] == maxH && i.first[2] == maxI && i.first[4] == maxH)
        {
            max = i.second;
            maxW = i.first[0];
            maxC = i.first[3];
        }
    }
    max = 0;
    for (auto i : dviraid) // BY, B ir Y raides
    {
        if (i.second > max && i.first[1] != maxE && i.first[0] != maxT && i.first[0] != maxA && i.first[1] != maxN && i.first[0] != maxI && i.first[0] != maxO && i.first[0] != maxW && i.first[0] != maxH && i.first[0] != maxS && i.first[0] != maxD)
        {
            max = i.second;
            maxB = i.first[0];
            maxY = i.first[1];
            //cout << i.first << endl;
        }
    }
    max = 0;
    for (auto i : keturraid) // FROM, M raide
    {
        if (i.second > max && i.first[0] == maxF && i.first[1] == maxR && i.first[2] == maxO)
        {
            max = i.second;
            maxM = i.first[3];
        }
    }
    max = 0;
    for (auto i : keturraid) // USED, U raide
    {
        if (i.second > max && i.first[1] == maxS && i.first[2] == maxE && i.first[3] == maxD)
        {
            max = i.second;
            maxU = i.first[0];
        }
    }
    if (maxU == 0)
    {
        max = 0;
        for (auto i : triraid) // BUT, U raide (KItas bandymas)
        {
            if (i.second > max && i.first[0] == maxB && i.first[2] == maxT)
            {
                max = i.second;
                maxU = i.first[1];
            }
        }
    }
    max = 0;
    for (auto i : keturraid) // HAVE, V raide
    {
        if (i.second > max && i.first[0] == maxH && i.first[1] == maxA && i.first[3] == maxE)
        {
            max = i.second;
            maxV = i.first[2];
        }
    }
    if (maxV == 0)
    {
        max = 0;
        for (auto i : keturraid) // OVER, V raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxO && i.first[2] == maxE && i.first[3] == maxR)
            {
                max = i.second;
                maxV = i.first[1];
            }
        }
    }
    max = 0;
    for (auto i : dviraid) // UP, P raide
    {
        if (i.second > max && i.first[0] == maxU && i.first[1] != maxS && i.first[1] != maxN && i.first[1] != maxV)
        {
            max = i.second;
            maxP = i.first[1];
        }
    }
    if (maxP == 0) // PART, P raide (Kitas bandymas)
    {
        max = 0;
        for (auto i : keturraid)
        {
            if (i.second > max && i.first[1] == maxA && i.first[2] == maxR && i.first[3] == maxT && i.first[0] != maxC && i.first[0] != maxD && i.first[0] != maxH && i.first[0] != maxM && i.first[0] != maxT && i.first[0] != maxW)
            {
                max = i.second;
                maxP = i.first[0];
            }
        }
    }
    if (maxP == 0) // POOR, P raide (Kitas bandymas)
    {
        max = 0;
        for (auto i : keturraid)
        {
            if (i.second > max && i.first[1] == maxO && i.first[2] == maxO && i.first[3] == maxR && i.first[0] != maxD)
            {
                max = i.second;
                maxP = i.first[0];
            }
        }
    }
    max = 0;
    for (auto i : keturraid) //HIGH, G raide
    {
        if (i.second > max && i.first[0] == maxH && i.first[1] == maxI && i.first[3] == maxH)
        {
            max = i.second;
            maxG = i.first[2];
        }
    }

    if (maxG == 0)
    {
        max = 0;
        for (auto i : triraid) //AGE, G raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxA && i.first[2] == maxE && i.first[1] != maxR && i.first[1] != maxT && i.first[1] != maxC && i.first[1] != maxP)
            {
                max = i.second;
                maxG = i.first[1];
            }
        }
    }

    if (maxG == 0)
    {
        max = 0;
        for (auto i : keturraid)// GOOD, G raide (Kitas bandymas)
        {
            if (i.second > max && i.first[1] == maxO && i.first[2] == maxO && i.first[3] == maxD && i.first[0] != maxH && i.first[0] != maxM && i.first[0] != maxW && i.first[0] != maxF)
            {
                max = i.second;
                maxG = i.first[0];
            }
        }
    }
    if (maxG == 0)
    {
        max = 0;
        for (auto i : penkraid)// AGAIN, G raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxA && i.first[2] == maxA && i.first[3] == maxI && i.first[4] == maxN)
            {
                max = i.second;
                maxG = i.first[1];
            }
        }
    }
    if (maxG == 0)
    {
        max = 0;
        for (auto i : septraid)// THROUGH, G raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxT && i.first[1] == maxH && i.first[2] == maxR && i.first[3] == maxO && i.first[4] == maxU && i.first[6] == maxH)
            {
                max = i.second;
                maxG = i.first[5];
            }
        }
    }
    max = 0;
    for (auto i : triraid)// ALL, L raide
    {
        if (i.second > max && i.first[0] == maxA && i.first[2] == i.first[1])
        {
            max = i.second;
            maxL = i.first[1];
        }
    }
    max = 0;
    for (auto i : keturraid)// MAKE, K raide
    {
        if (i.second > max && i.first[0] == maxM && i.first[1] == maxA && i.first[3] == maxE && i.first[2] != maxD && i.first[2] != maxT && i.first[2] != maxN && i.first[2] != maxL)
        {
            max = i.second;
            maxK = i.first[2];
        }
    }
    if (maxK == 0)
    {
        max = 0;
        for (auto i : keturraid)// ROCK, K raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxR && i.first[1] == maxO && i.first[2] == maxC)
            {
                max = i.second;
                maxK = i.first[3];
            }
        }
    }
    if (maxK == 0)
    {
        max = 0;
        for (auto i : keturraid) // LACK, K raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxL && i.first[1] == maxA && i.first[2] == maxC && i.first[3] != maxE)
            {
                max = i.second;
                maxK = i.first[3];
            }
        }
    }
    if (maxK == 0)
    {
        max = 0;
        for (auto i : keturraid) // TAKE, K raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxT && i.first[1] == maxA && i.first[3] == maxE && i.first[2] != maxL && i.first[2] != maxM && i.first[2] != maxP && i.first[2] != maxR)
            {
                max = i.second;
                maxK = i.first[2];
            }
        }
    }
    if (maxK == 0)
    {
        max = 0;
        for (auto i : keturraid) // BACK, K raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxB && i.first[1] == maxA && i.first[2] == maxC && i.first[3] != maxH)
            {
                max = i.second;
                maxK = i.first[3];
            }
        }
    }
    max = 0;
    for (auto i : septraid)// QUALITY, Q raide
    {
        if (i.second > max && i.first[1] == maxU && i.first[2] == maxA && i.first[3] == maxL && i.first[4] == maxI && i.first[5] == maxT && i.first[6] == maxY && i.first[2] != maxD)
        {
            max = i.second;
            maxQ = i.first[0];
        }
    }
    if (maxQ == 0)
    {
        max = 0;
        for (auto i : penkraid)// QUICK, Q raide (Kitas bandymas)
        {
            if (i.second > max && i.first[1] == maxU && i.first[2] == maxI && i.first[3] == maxC && i.first[4] == maxK)
            {
                max = i.second;
                maxQ = i.first[0];
            }
        }
    }
    if (maxQ == 0)
    {
        max = 0;
        for (auto i : penkraid)// EQUAL, Q raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxE && i.first[2] == maxU && i.first[3] == maxA && i.first[4] == maxL)
            {
                max = i.second;
                maxQ = i.first[1];
            }
        }
    }
    if (maxQ == 0)
    {
        max = 0;
        for (auto i : astraid) // EQUALITY, Q raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxE && i.first[2] == maxU && i.first[3] == maxA && i.first[4] == maxL && i.first[5] == maxI && i.first[6] == maxT && i.first[7] == maxY)
            {
                max = i.second;
                maxQ = i.first[1];
            }
        }
    }
    if (maxQ == 0)
    {
        max = 0;
        for (auto i : penkraid) // QUEST, Q raide (Kitas bandymas)
        {
            if (i.second > max && i.first[1] == maxU && i.first[2] == maxE && i.first[3] == maxS && i.first[4] == maxT)
            {
                max = i.second;
                maxQ = i.first[0];
            }
        }
    }
    if (maxQ == 0)
    {
        max = 0;
        for (auto i : astraid) // REQUIRED(S), Q raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxR && i.first[1] == maxE && i.first[3] == maxU && i.first[4] == maxI && i.first[5] == maxR && i.first[6] == maxE && (i.first[7] == maxD || i.first[7] == maxS))
            {
                max = i.second;
                maxQ = i.first[2];
            }
        }
    }
    if (maxQ == 0)
    {
        max = 0;
        for (auto i : septraid) // QUARTER, Q raide (Kitas bandymas)
        {
            if (i.second > max && i.first[1] == maxU && i.first[2] == maxA && i.first[3] == maxR && i.first[4] == maxT && i.first[5] == maxE && i.first[6] == maxR)
            {
                max = i.second;
                maxQ = i.first[0];
            }
        }
    }
    if (maxQ == 0)
    {
        max = 0;
        for (auto i : penkraid) // QUEEN, Q raide (Kitas bandymas)
        {
            if (i.second > max && i.first[1] == maxU && i.first[2] == maxE && i.first[3] == maxE && i.first[4] == maxN)
            {
                max = i.second;
                maxQ = i.first[0];
            }
        }
    }
    max = 0;
    for (auto i : septraid)// EXAMPLE, X raide
    {
        if (i.second > max && i.first[0] == maxE && i.first[2] == maxA && i.first[3] == maxM && i.first[4] == maxP && i.first[5] == maxL && i.first[6] == maxE)
        {
            max = i.second;
            maxX = i.first[1];
        }
    }
    if (maxX == 0)
    {
        max = 0;
        for (auto i : triraid)// MAX OR WAX, X raide (Kitas bandymas)
        {
            if (i.second > max && (i.first[0] == maxM || i.first[0] == maxW) && i.first[1] == maxA && i.first[2] != maxN && i.first[2] != maxP && i.first[2] != maxT && i.first[2] != maxY && i.first[2] != maxR && i.first[2] != maxS && i.first[2] != maxO && i.first[2] != maxD)
            {
                max = i.second;
                maxX = i.first[2];
            }
        }
    }
    if (maxX == 0)
    {
        max = 0;
        for (auto i : triraid)// SIX OR MIX, X raide (Kitas bandymas)
        {
            if (i.second > max && (i.first[0] == maxS || i.first[0] == maxM) && i.first[1] == maxI && i.first[2] != maxN && i.first[2] != maxT && i.first[2] != maxR && i.first[2] != maxD && i.first[2] != maxO && i.first[2] != maxD)
            {
                max = i.second;
                maxX = i.first[2];
            }
        }
    }
    if (maxX == 0)
    {
        max = 0;
        for (auto i : penkraid) // MIXED, X raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxM && i.first[1] == maxI && i.first[3] == maxE && i.first[4] == maxD)
            {
                max = i.second;
                maxX = i.first[2];
            }
        }
    }
    if (maxX == 0)
    {
        max = 0;
        for (auto i : septraid) // EXPRESS, X raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxE && i.first[2] == maxP && i.first[3] == maxR && i.first[4] == maxE && i.first[5] == maxS && i.first[6] == maxS)
            {
                max = i.second;
                maxX = i.first[1];
            }
        }
    }
    if (maxX == 0)
    {
        max = 0;
        for (auto i : septraid) // MAXIMUM, X raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxM && i.first[1] == maxA && i.first[3] == maxI && i.first[4] == maxM && i.first[5] == maxU && i.first[6] == maxM)
            {
                max = i.second;
                maxX = i.first[2];
            }
        }
    }
    if (maxX == 0)
    {
        max = 0;
        for (auto i : sesraid) // EXTEND, X raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxE && i.first[2] == maxT && i.first[3] == maxE && i.first[4] == maxN && (i.first[5] == maxD || i.first[5] == maxT))
            {
                max = i.second;
                maxX = i.first[1];
            }
        }
    }
    max = 0;
    for (auto i : keturraid)// SIZE, Z raide
    {
        if (i.second > max && i.first[0] == maxS && i.first[1] == maxI && i.first[3] == maxE && i.first[2] != maxT && i.first[2] != maxD && i.first[2] != maxN && i.first[2] != maxR)
        {
            max = i.second;
            maxZ = i.first[2];
        }
    }
    max = 0;
    for (auto i : astraid) // ADJACENT, J raide
    {
        if (i.second > max && i.first[0] == maxA && i.first[1] == maxD && i.first[3] == maxA && i.first[4] == maxC && i.first[5] == maxE && i.first[6] == maxN && i.first[7] == maxT)
        {
            max = i.second;
            maxJ = i.first[2];
        }
    }
    if (maxJ == 0)
    {
        max = 0;
        for (auto i : sesraid) // OBJECT, J raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxO && i.first[1] == maxB && i.first[3] == maxE && i.first[4] == maxC && i.first[5] == maxT)
            {
                max = i.second;
                maxJ = i.first[2];
            }
        }
    }
    if (maxJ == 0)
    {
        max = 0;
        for (auto i : septraid) // OBJECTS, J raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxO && i.first[1] == maxB && i.first[3] == maxE && i.first[4] == maxC && i.first[5] == maxT && i.first[6] == maxS)
            {
                max = i.second;
                maxJ = i.first[2];
            }
        }
    }
    if (maxJ == 0)
    {
        max = 0;
        for (auto i : keturraid) // JUST, J raide (Kitas bandymas)
        {
            if (i.second > max && i.first[1] == maxU && i.first[2] == maxS && i.first[3] == maxT && i.first[0] != maxM && i.first[0] != maxD && i.first[0] != maxG && i.first[0] != maxR && i.first[0] != maxB)
            {
                max = i.second;
                maxJ = i.first[0];
            }
        }
    }
    if (maxJ == 0)
    {
        max = 0;
        for (auto i : penkraid) // MAJOR, J raide (Kitas bandymas)
        {
            if (i.second > max && i.first[0] == maxM && i.first[1] == maxA && i.first[3] == maxO && i.first[4] == maxR)
            {
                max = i.second;
                maxJ = i.first[2];
            }
        }
    }
    if (maxJ == 0)
    {
        max = 0;
        for (auto i : keturraid) // JUNE, J raide (Kitas bandymas)
        {
            if (i.second > max && i.first[1] == maxU && i.first[2] == maxN && i.first[3] == maxE && i.first[0] != maxM && i.first[0] != maxD && i.first[0] != maxR && i.first[0] != maxT)
            {
                max = i.second;
                maxJ = i.first[0];
            }
        }
    }


    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < A[i].length(); j++)
        {
            if (A[i][j] == maxA)
                B[i][j] = 'A';
            if (A[i][j] == maxB)
                B[i][j] = 'B';
            if (A[i][j] == maxC)
                B[i][j] = 'C';
            if (A[i][j] == maxD)
                B[i][j] = 'D';
            if (A[i][j] == maxE)
                B[i][j] = 'E';
            if (A[i][j] == maxF)
                B[i][j] = 'F';
            if (A[i][j] == maxG)
                B[i][j] = 'G';
            if (A[i][j] == maxH)
                B[i][j] = 'H';
            if (A[i][j] == maxI)
                B[i][j] = 'I';
            if (A[i][j] == maxJ)
                B[i][j] = 'J';
            if (A[i][j] == maxK)
                B[i][j] = 'K';
            if (A[i][j] == maxL)
                B[i][j] = 'L';
            if (A[i][j] == maxM)
                B[i][j] = 'M';
            if (A[i][j] == maxN)
                B[i][j] = 'N';
            if (A[i][j] == maxO)
                B[i][j] = 'O';
            if (A[i][j] == maxP)
                B[i][j] = 'P';
            if (A[i][j] == maxQ)
                B[i][j] = 'Q';
            if (A[i][j] == maxR)
                B[i][j] = 'R';
            if (A[i][j] == maxS)
                B[i][j] = 'S';
            if (A[i][j] == maxT)
                B[i][j] = 'T';
            if (A[i][j] == maxU)
                B[i][j] = 'U';
            if (A[i][j] == maxV)
                B[i][j] = 'V';
            if (A[i][j] == maxW)
                B[i][j] = 'W';
            if (A[i][j] == maxX)
                B[i][j] = 'X';
            if (A[i][j] == maxY)
                B[i][j] = 'Y';
            if (A[i][j] == maxZ)
                B[i][j] = 'Z';
        }
    }
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<A[i].length(); j++)
        {
            if (B[i][j] == '_')
            {
                B[i][j] = 'Z';
            }
        }
    }
    //cout << "\nA yra " << maxA << "\nG " << maxG << "\nI " << maxI << "\nN " << maxN << "\nS " << maxS << "\nT " << maxT << endl;
    //cout << "\nA yra " << maxA << "\nR " << maxR << "\nN " << maxN << "\nT " << maxT << "\nE " << maxE << "\nO " << maxO << "\nS " << maxS << "\nI " << maxI << "\nH " << maxH << "\nB " << maxB << "\nI " << maxI << "\nF " << maxF << "\nG " << maxG << endl;
    ofstream out("tikrastekstas.txt");
    for (int i = 0; i < n; i++)
    {
        out << B[i] << " ";
    }
    out.close();
    return 0;
}
