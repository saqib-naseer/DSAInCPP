
class Solution {
public:
    /*
        Problem: Maximum Meetings in One Room

        Goal:
        Return the 1-based indices of the maximum
        number of non-overlapping meetings.

        Greedy Approach:
        1. Store {start, finish, original index}.
        2. Sort by earliest finish time.
           If finish times match, prefer smaller index.
        3. Select the first meeting.
        4. Select another meeting only when:
              start > lastFinish
        5. Return selected indices in increasing order.

        Time: O(N log N)
        Space: O(N)
    */

    vector<int> maxMeetings(vector<int>& s, vector<int>& f) {

        int n = s.size();

        // {start, finish, original 1-based index}
        vector<vector<int>> meetings;

        for (int i = 0; i < n; i++) {
            meetings.push_back({s[i], f[i], i + 1});
        }

        // Sort by finish time, then original index
        sort(meetings.begin(), meetings.end(),
             [](const auto& a, const auto& b) {
                 if (a[1] == b[1])
                     return a[2] < b[2];

                 return a[1] < b[1];
             });

        vector<int> ans;

        int lastFinish = -1;

        // Select maximum non-overlapping meetings
        for (auto& meeting : meetings) {

            int start = meeting[0];
            int finish = meeting[1];
            int index = meeting[2];

            if (start > lastFinish) {

                ans.push_back(index); // Save meeting number
                lastFinish = finish;
            }
        }

        // Problem requires indices in increasing order
        sort(ans.begin(), ans.end());

        return ans;
    }
};
