#include <iostream>
#include <vector>
#include <queue>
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

    vector<int> frames;       // Holds current pages in frames
    queue<int> fifoQueue;     // Maintains FIFO order
    int pageFaults = 0, pageHits = 0;

    cout << "\nReference\t";
    for (int i = 1; i <= numFrames; i++)
        cout << "Frame " << i << "\t";
    cout << "Status\n";

    for (int page : referenceString) {
        bool hit = false;

        // Check if page already exists in frames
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

            // If space available, insert page
            if ((int)frames.size() < numFrames) {
                frames.push_back(page);
                fifoQueue.push(page);
            } else {
                // Replace oldest page
                int oldest = fifoQueue.front();
                fifoQueue.pop();

                for (int i = 0; i < numFrames; i++) {
                    if (frames[i] == oldest) {
                        frames[i] = page;
                        break;
                    }
                }
                fifoQueue.push(page);
            }
        }

        // Print current status
        cout << page << "\t\t";
        for (int i = 0; i < numFrames; i++) {
            if (i < (int)frames.size())
                cout << frames[i] << "\t";
            else
                cout << "-\t";
        }
        cout << (hit ? "Page Hit" : "Page Fault") << "\n";
    }

    double faultRate = static_cast<double>(pageFaults) / numPages;
    cout << "\nTotal Page Faults: " << pageFaults;
    cout << "\nTotal Page Hits: " << pageHits;
    cout << fixed << setprecision(3);
    cout << "\nPage Fault Rate: " << pageFaults << " / " << numPages
         << " = " << faultRate << endl;

    return 0;
}
