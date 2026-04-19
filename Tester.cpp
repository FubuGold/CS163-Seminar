#include <bits/stdc++.h>
#include "RTree.h"

using namespace std;

using std::chrono::high_resolution_clock;
using std::chrono::duration_cast;
using std::chrono::duration;
using std::chrono::milliseconds;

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

  long long min[2];
  long long max[2];
};

struct ReportData
{
    double avgInsert;
    double avgSearch;
    double avgDelete;
};

bool overlap(Rect r1, Rect r2)
{
    return ((r1.min[0] >= r2.min[0] && r1.min[0] <= r2.max[0]) && (r1.min[1] >= r2.min[1] && r1.min[1] <= r2.max[1]))
    || ((r1.min[0] >= r2.min[0] && r1.min[0] <= r2.max[0]) && (r1.max[1] >= r2.min[1] && r1.max[1] <= r2.max[1]))
    || ((r1.max[0] >= r2.min[0] && r1.max[0] <= r2.max[0]) && (r1.min[1] >= r2.min[1] && r1.min[1] <= r2.max[1]))
    || ((r1.max[0] >= r2.min[0] && r1.max[0] <= r2.max[0]) && (r1.max[1] >= r2.min[1] && r1.max[1] <= r2.max[1]));
}

// void countOverlapPair(std::string filename)
// {
//     ifstream inp(filename);
//     int n; inp >> n;
//     vec.assign(n, Rect(0,0,0,0));
//     int cnt = 0;
//     for (int i=0;i<n;i++) {
//         int a,b,c,d; inp >> a >> b >> c >> d;
//         vec[i] = Rect(a,b,c,d);
//         for (int j=0;j<i;j++) {
//             cnt += overlap(vec[i],vec[j]);
//         }
//     }
//     cout << "Dataset: " << filename << '\n';
//     cout << "Count: " << cnt << " ----- Max: " << n * (n-1LL) / 2 << " ----- avg: " << sqrt(cnt) << '\n';
// }


const float BASE_FACTOR = 0.9;

bool searchCallback(void* id, void* arg)
{
    (*(int*)arg)++;
    return true;
}

template<int M,int m>
ReportData subTest(std::string filename)
{
    cerr << "Testing: " << filename << ", " << M << ", " << m << '\n';
    ifstream inp(filename);
    ReportData reportData;
    RTree<void*, long long, 2, double, 8, 4> tree;

    vector<Rect> vec, searchVec;

    int n; inp >> n;
    for (int i=0;i<n;i++) {
        int a,b,c,d; inp >> a >> b >> c >> d;
        vec.push_back(Rect(a,b,c,d));
    }
    
    cerr << "Data read" << endl;
    
    int baseDataCap = n * BASE_FACTOR;
    int testCount = n - baseDataCap;
    for (int i=0; i < baseDataCap; i++) {
        // cerr << i << '\n';
        tree.Insert(vec[i].min, vec[i].max, (void*)(long long)i);
    }

    cerr << "Tree insert complete" << endl;
    
    // Insert test
    auto t1 = high_resolution_clock::now();
    for (int i = baseDataCap; i < n; i++) {
        tree.Insert(vec[i].min, vec[i].max, (void*)(long long)i);
    }
    auto t2 = high_resolution_clock::now();

    reportData.avgInsert = duration<double, std::milli>(t2 - t1).count() / testCount;

    cerr << "Insert completed" << endl;

    // Search test
    int searchN; inp >> searchN;
    for (int i=0;i<searchN;i++) {
        int a,b,c,d; inp >> a >> b >> c >> d;
        searchVec.push_back(Rect(a,b,c,d));
    }
    int cnt = 0;
    t1 = high_resolution_clock::now();
    for (int i=0;i<searchN;i++) {
        tree.Search(searchVec[i].min, searchVec[i].max, searchCallback, (void*)&cnt);
    }
    t2 = high_resolution_clock::now();

    reportData.avgSearch = duration<double, std::milli>(t2 - t1).count() / searchN;
    
    cerr << "Search completed" << endl;

    // Delete test
    t1 = high_resolution_clock::now();
    for (int i=0;i<testCount;i++) {
        tree.Remove(vec[i].min, vec[i].max, (void*)(long long)i);
    }
    t2 = high_resolution_clock::now();

    reportData.avgDelete = duration<double, std::milli>(t2 - t1).count() / testCount;

    cerr << "Delete completed" << endl;

    // delete tree;

    inp.close();

    return reportData;
}

void helperFunc(string m, int M, ReportData data, map<pair<string,int>, ReportData> &mp)
{
    ReportData &tmp = mp[{m,M}];
    tmp.avgDelete += data.avgDelete;
    tmp.avgInsert += data.avgInsert;
    tmp.avgSearch += data.avgSearch;
}

template<int ...Ms>
void rectTest(std::string dataFile, map<pair<string,int>, ReportData> &mp)
{
    ReportData data;
    initializer_list<int>{
        (helperFunc("M/2", Ms, subTest<Ms,Ms/2>(dataFile), mp), 0)...
    };

    initializer_list<int>{
        (helperFunc("2", Ms, subTest<Ms,2>(dataFile), mp), 0)...
    };
}

const int cntM = 10;
const int arrM[cntM] = {8,16,24,32,40,48,56,64,72,80};
const int numTest = 10; 
const int numThread = 10;

// void helperFunc(ofstream &out, int M, string m, ReportData data)
// {
//     out << M << ',' << m << ',' << data.avgInsert << ',' << data.avgSearch << ',' << data.avgDelete << '\n';
// }

template<size_t... I>
void launchTests(
    string filename,
    int idx,
    array<map<pair<string,int>, ReportData>,numThread>& mp,
    array<thread,numThread>& threads,
    index_sequence<I...>)
{
    (
        threads[I] = std::thread(
            rectTest<8  + I*8>,
            "Data/" + filename + "-" + to_string(idx) + ".txt",
            std::ref(mp[I])
        ),
        ...
    );
}

void datasetTest(string filename)
{
    
    map<pair<string,int>, ReportData> combinedMap;
    for (int i=0;i<numTest;i++) {
        array<thread,numThread> testThread;
        array<map<pair<string,int>, ReportData>,numThread> mp;

        launchTests(filename,i,mp,testThread,std::make_index_sequence<numThread>{});

        for (int j=0;j<numThread;j++) {
            if (testThread[j].joinable())
                testThread[j].join();
        }
        for (int j=0;j<numThread;j++) {
            for (const auto &p : mp[j]) {
                helperFunc(p.first.first, p.first.second, p.second, combinedMap);
            }
        }
    }

    ofstream resOut(filename + ".csv");
    resOut << "m,M,avgInsert,avgSearch,avgDelete\n";
    for (auto e : combinedMap) {
        resOut << e.first.first << ',' << e.first.second << ',' << e.second.avgInsert / numTest << ',' 
               << e.second.avgSearch / numTest << ',' << e.second.avgDelete / numTest << '\n';
    }
}

ReportData bruteSubTest(string filename)
{
    ifstream inp(filename);
    ReportData reportData;
    // RTree<void*, long long, 2, double, 8, 4> tree;

    vector<Rect> vec, searchVec;

    int n; inp >> n;
    for (int i=0;i<n;i++) {
        int a,b,c,d; inp >> a >> b >> c >> d;
        vec.push_back(Rect(a,b,c,d));
    }

    cerr << "Data read\n";

    int baseDataCap = n * BASE_FACTOR;
    int testCount = n - baseDataCap;

    int searchN; inp >> searchN;
    for (int i=0;i<searchN;i++) {
        int a,b,c,d; inp >> a >> b >> c >> d;
        searchVec.push_back(Rect(a,b,c,d));
    }

    auto t1 = high_resolution_clock::now();
    int cnt = 0;
    for (int i=0;i<searchN;i++) {
        Rect cur = searchVec[i];
        for (int j=0;j<n;j++) {
            if (overlap(cur,vec[j])) cnt++;
        }
    }
    auto t2 = high_resolution_clock::now();

    cerr << "Search complete\n";

    reportData.avgSearch = duration<double, std::milli>(t2 - t1).count() / searchN;

    t1 = high_resolution_clock::now();
    for (int i=0;i<testCount;i++) {
        vec.erase(vec.begin() + 0);
    }
    t2 = high_resolution_clock::now();

    cerr << "Delete complete\n";

    reportData.avgDelete = duration<double, std::milli>(t2 - t1).count() / testCount;

    inp.close();

    return reportData;
}

void bruteCompare(string filename)
{
    ofstream resOut(filename + "-bruteTest.csv");
    resOut << "test,RtreeAvgSearch,RtreeAvgDelete,BruteAvgSearch,BruteAvgDelete\n";
    for (int i=0;i<numTest;i++) {
        ReportData rtree = subTest<8,4>("Data/" + filename + "-" + to_string(i) + ".txt"), brute = bruteSubTest("Data/" + filename + "-" + to_string(i) + ".txt");
        resOut << i << ',' << rtree.avgSearch << ',' << rtree.avgDelete << ',' << brute.avgSearch << ',' << brute.avgDelete << '\n';
    }
    resOut.close();
}

int main()
{
    // datasetTest("N1e6-RS2e4-S1e3-F5e4");
    // datasetTest("N1e6-RS1e3-S1e3-F1e9");

    bruteCompare("N3e5-RS2e4-S1e3-F5e4");
    bruteCompare("N3e5-RS1e3-S1e3-F1e9");
    return 0;
}