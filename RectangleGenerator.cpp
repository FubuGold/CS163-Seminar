#include <bits/stdc++.h>

using namespace std;

mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());

int rng(int l,int r)
{
    return uniform_int_distribution<int>(l,r)(rnd);
}

// From Test.cpp
struct Rect
{
  Rect()  {}

  Rect(int a_minX, int a_minY, int a_maxX, int a_maxY)
  {
    min[0] = a_minX;
    min[1] = a_minY;

    max[0] = a_maxX;
    max[1] = a_maxY;
  }


  int min[2];
  int max[2];
};

void generateRectangle(ofstream &out, int maxEdge, int fieldSize)
{
    int sizeX = rng(1,maxEdge);
    int sizeY = rng(1,maxEdge);
    int lowerX = rng(-fieldSize,fieldSize - sizeX);
    int lowerY = rng(-fieldSize,fieldSize - sizeY);
    out << lowerX << ' ' << lowerY << ' ' << lowerX + sizeX << ' ' << lowerY + sizeY << '\n';
}

void rectangleGen(std::string filepath, int n, int maxEdge, int m, int fieldSize)
{
    ofstream out(filepath);
    // Base data
    out << n << '\n';
    for (int i=0;i<n;i++) {
        generateRectangle(out, maxEdge, fieldSize);
    }
    // Query data
    out << m << '\n';
    for (int i=0;i<m;i++) {
        generateRectangle(out, maxEdge, fieldSize);
    }
    out.flush();
    out.close();
}


int main()
{
    int numTest = 10;

    for (int i=0;i<numTest;i++) {
        rectangleGen("Data/N1e6-RS2e4-S1e3-F5e4-" + to_string(i) + ".txt", 1e6, 2e4, 1e3, 5e4);
    }
    for (int i=0;i<numTest;i++) {
        rectangleGen("Data/N1e6-RS1e3-S1e3-F1e9-" + to_string(i) + ".txt", 1e6, 5e5, 1e3, 1e9);
    }
    for (int i=0;i<numTest;i++) {
        rectangleGen("Data/N3e5-RS2e4-S1e3-F5e4-" + to_string(i) + ".txt", 3e5, 2e4, 1e3, 5e4);
    }
    for (int i=0;i<numTest;i++) {
        rectangleGen("Data/N3e5-RS1e3-S1e3-F1e9-" + to_string(i) + ".txt", 3e5, 5e5, 1e3, 1e9);
    }

    return 0;
}