#include <iostream>
#include<vector>
#include <iomanip>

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
                int replaceIndex = -1, farthest = -1;
                for (int j = 0; j < numFrames; j++) {
                    int nextUse = INT_MAX;
                    for (int k = i + 1; k < numPages; k++) {
                        if (referenceString[k] == frames[j]) {
                            nextUse = k;
                            break;
                        }
                    }
                    if (nextUse > farthest) {
                        farthest = nextUse;
                        replaceIndex = j;
                    }
                }
                frames[replaceIndex] = page;
            }
        }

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