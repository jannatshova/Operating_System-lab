#include <iostream>
#include <queue>
#include <unordered_set>

using namespace std;

int main() {
    int numFrames; // Number of frames in memory
    cout << "Enter the number of frames: ";
    cin >> numFrames;

    queue<int> frameQueue; // Queue to store the frames
    unordered_set<int> frameSet; // Set to keep track of frames in memory
    int pageFaults = 0; // Count of page faults

    cout << "Enter the page reference sequence (enter -1 to end input):\n";
    int page;
    
    while (true) {
        cin >> page;
        if (page == -1) {
            break;
        }

        if (frameSet.size() < numFrames) {
            // If there is room in memory, simply add the page
            if (frameSet.find(page) == frameSet.end()) {
                frameSet.insert(page);
                frameQueue.push(page);
            }
        } else {
            // Memory is full, need to replace the oldest page
            if (frameSet.find(page) == frameSet.end()) {
                int oldestPage = frameQueue.front();
                frameQueue.pop();
                frameSet.erase(oldestPage);

                frameSet.insert(page);
                frameQueue.push(page);
                ++pageFaults;
            }
        }
    }

    cout << "Total page faults: " << pageFaults << endl;

    return 0;
}
