#include <fstream>
#include <iostream>
#include <string>
#include <cmath>
using namespace std;

int main(void) {
    ifstream f("input.txt");
    string str;

    getline(f, str);
    if (!str.starts_with("Seed: ")) exit(4);
    string seed = str.substr(6);
    cout << "Seed: ";
    cout << seed;
    cout << " (length: ";
    cout << seed.length();
    cout << ")\n";

    getline(f, str);
    if (!str.starts_with("Password start: ")) exit(5);
    int start = stoi(str.substr(16));
    cout << "Passstart: ";
    cout << start;
    cout << "\n";

    getline(f, str);
    if (!str.starts_with("Password length: ")) exit(6);
    int len = stoi(str.substr(17));
    cout << "Passlen: ";
    cout << len;
    cout << "\n";

    
    int minLength = start + len + 1;
    // s = n(n+1)/2
    int bufferN = ceil(sqrt(minLength * 2));
    int bufferedLength = bufferN * (bufferN + 1);
    cout << "Buffered Length: ";
    cout << bufferedLength;
    cout << "\n";
    char *out = new char[bufferedLength];

    int dest;
    for (dest = 0; dest < seed.length(); dest++) {
        out[dest] = seed[dest];
    }
    int n = 1; 
    while (dest < start + len) {
        int i;
        for (i = 0; i < n; i++) {
            out[dest + i] = out[n - 2 + (n - i)];
        }
        dest += i;
        n++;
    }

    // out[start + len] = '\0';
    // cout << out;

    cout << "\nPass password word: ";
    for (int i = 0; i < len; i++) {
        cout << out[start + i - 1];
    }
    cout << "\n";
    delete [] out;

}