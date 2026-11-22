class Solution {
public:
    /*
        Problem: Minimum Platforms

        Goal:
        Find the minimum number of platforms needed
        so that no train has to wait.

        Approach: Greedy + Two Pointers

        1. Sort arrival and departure times separately.
        2. Use i for arrivals and j for departures.
        3. If a train arrives before (or exactly when)
           the next train departs:
              - We need another platform.
              - Increase platforms and move i.
        4. Otherwise, a train has departed:
              - One platform becomes free.
              - Decrease platforms and move j.
        5. Track the maximum occupied platforms.

        Time: O(N log N) - Sorting
        Extra Space: O(1) - Apart from sorting
    */

    int findPlatform(vector<int>& arr, vector<int>& dep) {

        int n = arr.size();

        // STEP 1: Sort both arrays separately
        sort(arr.begin(), arr.end());
        sort(dep.begin(), dep.end());

        // STEP 2: Two pointers
        int i = 0; // Next arriving train
        int j = 0; // Next departing train

        int platforms = 0;    // Currently occupied
        int maxPlatforms = 0; // Maximum needed

        // STEP 3: Process all arrivals
        while (i < n) {

            // A train arrives before or at next departure
            if (arr[i] <= dep[j]) {

                platforms++; // One more platform needed

                // Remember the maximum occupied
                maxPlatforms = max(maxPlatforms, platforms);

                i++; // Move to next arrival
            }
            else {

                // A train leaves before next arrival
                platforms--; // Free one platform

                j++; // Move to next departure
            }
        }

        return maxPlatforms;
    }
};
