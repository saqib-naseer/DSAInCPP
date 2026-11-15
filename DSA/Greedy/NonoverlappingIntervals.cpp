class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        // sort elements by end time
        sort(intervals.begin(),intervals.end(),[](const auto& a, const auto& b){
                return a[1]<b[1];
        });

        //first
        int lastEnd  = intervals[0][1];
        int removals=0;

        for(int i=1;i<intervals.size();i++){
            int currStart = intervals[i][0];
            int currEnd = intervals[i][1];

            if(currStart>=lastEnd){
                lastEnd = currEnd;
            }
            else{
                removals++;
            }
        }

        return removals;
    }
};