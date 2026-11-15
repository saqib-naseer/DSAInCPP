/*
    Problem: Job Sequencing Problem (Greedy + Min-Heap)

    Goal:
    - Every job has a deadline and profit.
    - Each job takes exactly 1 unit of time.
    - Only one job can be completed in each time slot.
    - Maximize total profit.

    Approach:
    1. Store jobs as {deadline, profit}.
    2. Sort jobs by deadline (ascending).
    3. Use a min-heap to store profits of selected jobs.
    4. For every job:
       - Add its profit to the heap.
       - If heap size exceeds its deadline,
         remove the smallest profit.
    5. Remaining jobs give the maximum profit.

    Why Min-Heap?
    - When too many jobs are selected,
      we want to remove the least profitable job.
    - Min-heap provides that job in O(1) access.

    Time Complexity: O(N log N)
    Space Complexity: O(N)
*/

class Solution {
public:
    vector<int> jobSequencing(vector<int> &deadline,
                              vector<int> &profit) {

        int n = deadline.size();

        // Store each job as {deadline, profit}
        vector<pair<int, int>> jobs;

        for (int i = 0; i < n; i++) {
            jobs.push_back({deadline[i], profit[i]});
        }

        // Process jobs with earlier deadlines first
        sort(jobs.begin(), jobs.end());

        // Min-heap: smallest profit stays at the top
        priority_queue<int, vector<int>, greater<int>> pq;

        for (auto &job : jobs) {

            int currDeadline = job.first;
            int currProfit = job.second;

            // Temporarily select this job
            pq.push(currProfit);

            // Too many jobs to finish by this deadline?
            if (pq.size() > currDeadline) {

                // Remove the least profitable job
                pq.pop();
            }
        }

        // Number of selected jobs
        int count = pq.size();

        int totalProfit = 0;

        // Add profits of all selected jobs
        while (!pq.empty()) {
            totalProfit += pq.top();
            pq.pop();
        }

        return {count, totalProfit};
    }
};

// Approach 1 : TLE Due to O(n^2) search
class Solution {
public:
    vector<int> jobSequencing(vector<int> &deadline, vector<int> &profit) {
        int n = deadline.size();

        vector<pair<int, int>> jobs;

        for (int i = 0; i < n; i++) {
            jobs.push_back({profit[i], deadline[i]});
        }

        sort(jobs.rbegin(), jobs.rend());

        int maxDeadline = *max_element(deadline.begin(), deadline.end());
        vector<bool> slots(maxDeadline + 1, false);

        int count = 0;
        int totalProfit = 0;

        for (auto &job : jobs) {
            int currProfit = job.first;
            int currDeadline = job.second;

            for (int j = currDeadline; j >= 1; j--) {
                if (!slots[j]) {
                    slots[j] = true;
                    count++;
                    totalProfit += currProfit;
                    break;
                }
            }
        }

        return {count, totalProfit};
    }
};