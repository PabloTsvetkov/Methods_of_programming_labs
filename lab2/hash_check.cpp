#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <set>
#include <map>
using namespace std;
const int TABLE_SIZE = 100003;
int hashFunc(const string &s) {
    long long h = 0, p_pow = 1;
    const int p = 31;
    for (unsigned char c : s) {
        h = (h + c * p_pow) % TABLE_SIZE;
        p_pow = (p_pow * p) % TABLE_SIZE;
    }
    return (int)h;
}
int main() {
    string path = "../aparts_1000000.txt";
    ifstream f(path);
    if (!f) { cerr << "no file\n"; return 1; }
    set<string> owners;
    map<int,int> bucketCount;
    string line;
    while (getline(f,line)) {
        stringstream ss(line);
        int h,a,r,res; float area; string fn,fi,fo;
        ss >> h >> a >> r >> area >> fn >> fi >> fo;
        string owner = fn+" "+fi+" "+fo;
        owners.insert(owner);
        bucketCount[hashFunc(owner)]++;
    }
    int multiBucket = 0, maxChain = 0;
    for (auto &p : bucketCount) {
        if (p.second > 1) multiBucket++;
        if (p.second > maxChain) maxChain = p.second;
    }
    cout << "unique owners: " << owners.size() << "\n";
    cout << "distinct hash buckets used: " << bucketCount.size() << "\n";
    cout << "buckets with >1 key (any): " << multiBucket << "\n";
    cout << "max chain length: " << maxChain << "\n";
    cout << "your collision counter would be: " << (1000000 - bucketCount.size()) << " if only first per bucket\n";
    long long dupInserts = 0;
    for (auto &p : bucketCount) dupInserts += (p.second - 1);
    cout << "inserts into non-empty bucket (duplicate keys): ~" << dupInserts << "\n";
    return 0;
}
