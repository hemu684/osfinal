#include <iostream>
#include<vector>
#include <iomanip>
#include<unordered_map>
//#include <bits/stdc++.h>
using namespace std;

int main() {
    int numFrames, numPages;
    cout << "Enter the number of frames: ";
    cin >> numFrames;
    cout << "Enter the number of pages in the reference string: ";
    cin >> numPages;

    vector<int> referenceString(numPages);
    cout << "Enter the reference string: ";
    for (int i = 0; i < numPages; i++)
        cin >> referenceString[i];

    vector<int> frames;
    unordered_map<int, int> lastUsed; // page -> last used index
    int pageFaults = 0, pageHits = 0;

    cout << "\nReference\t";
    for (int i = 1; i <= numFrames; i++)
        cout << "Frame " << i << "\t";
    cout << "Status\n";

    for (int i = 0; i < numPages; i++) {
        int page = referenceString[i];
        bool hit = false;

        for (int f : frames) {
            if (f == page) {
                hit = true;
                break;
            }
        }

        if (hit) {
            pageHits++;
        } else {
            pageFaults++;
            if ((int)frames.size() < numFrames) {
                frames.push_back(page);
            } else {
                int lruIndex = -1, minTime = INT_MAX;
                for (int j = 0; j < numFrames; j++) {
                    int time = lastUsed[frames[j]];
                    if (time < minTime) {
                        minTime = time;
                        lruIndex = j;
                    }
                }
                frames[lruIndex] = page;
            }
        }

        lastUsed[page] = i;

        cout << page << "\t\t";
        for (int i = 0; i < numFrames; i++) {
            if (i < (int)frames.size())
                cout << frames[i] << "\t";
            else
                cout << "-\t";
        }
        cout << (hit ? "Page Hit" : "Page Fault") << "\n";
    }

    double faultRate = (double)pageFaults / numPages;
    cout << "\nTotal Page Faults: " << pageFaults;
    cout << "\nTotal Page Hits: " << pageHits;
    cout << fixed << setprecision(3);
    cout << "\nPage Fault Rate: " << pageFaults << " / " << numPages
         << " = " << faultRate << endl;

    return 0;
}