
class Solution {
public:
    /*
        Problem: 621. Task Scheduler

        Goal:
        Find the minimum number of CPU intervals required
        to execute all tasks.

        Rules:
        1. Each task takes exactly 1 interval.
        2. Identical tasks need at least n intervals
           between consecutive executions.
        3. Tasks can be rearranged in any order.
        4. Idle intervals also count in the answer.

        Greedy Approach:
        1. Count the frequency of each task (A-Z).
        2. Find maxFreq = highest task frequency.
        3. Count how many task types have maxFreq.
        4. Calculate minimum required intervals:

           (maxFreq - 1) * (n + 1) + maxFreqCount

           Explanation:
           maxFreq - 1  = Number of gaps/groups
           n + 1        = Size of each group
           maxFreqCount = Tasks tied for highest frequency
                          in the final group

        5. Return max(totalTasks, calculatedIntervals).

           Why max()?
           We cannot execute 6 tasks in fewer than
           6 intervals, even if the formula gives 4.

        Time Complexity: O(N)
        Space Complexity: O(1)
        (Only 26 uppercase English letters)
    */

    int leastInterval(vector<char>& tasks, int n) {

        // STEP 1: Count frequency of each task
        vector<int> freq(26, 0);

        for (char task : tasks) {
            freq[task - 'A']++;
        }

        // STEP 2: Find the highest frequency
        int maxFreq = *max_element(freq.begin(), freq.end());

        // STEP 3: Count tasks having the highest frequency
        int maxFreqCount = 0;

        for (int count : freq) {
            if (count == maxFreq) {
                maxFreqCount++;
            }
        }

        // STEP 4: Calculate required intervals
        int calculatedIntervals =
            (maxFreq - 1) * (n + 1) + maxFreqCount;

        // STEP 5: At least one interval per actual task
        int totalTasks = tasks.size();

        return max(totalTasks, calculatedIntervals);
    }
};
