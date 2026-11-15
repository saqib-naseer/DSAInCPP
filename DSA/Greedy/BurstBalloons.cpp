/*
    Problem: Minimum Number of Arrows to Burst Balloons

    Each balloon is represented as:

        [start, end]

    An arrow is shot vertically at some x-position.

    If the arrow's position lies inside a balloon:

        start <= arrowPosition <= end

    then that balloon is burst.

    Goal:
    Burst all balloons using the minimum number of arrows.


    Greedy Approach:
    ----------------
    Sort the balloons by their END position.

    Shoot the first arrow at the end of the balloon
    that finishes earliest.

    Why shoot at the end?

    It guarantees that we burst the current balloon while placing
    the arrow as far right as possible, giving it a good chance
    to also hit upcoming overlapping balloons.


    Example:

        [1,6]
        [2,8]

    Shoot first arrow at x = 6.

        [1------6]
                ↑

        [2------6----8]
                ↑

    The same arrow at 6 bursts both balloons.


    For every next balloon:

    1. If:

           currentStart <= arrowPosition

       then our existing arrow lies inside this balloon.

       The SAME arrow bursts it.
       We do nothing.


    2. Otherwise:

           currentStart > arrowPosition

       the balloon starts after our previous arrow.

       Our previous arrow cannot hit it.

       So:
           - increase arrow count
           - shoot a new arrow at currentEnd


    Important:
    arrowPosition does NOT change when the same arrow works.

    The arrow has already been fired at that position.


    Time Complexity:
        O(n log n) because of sorting.

    Space Complexity:
        O(1) auxiliary space, ignoring sorting internals.
*/

class Solution {
public:
    int findMinArrowShots(vector<vector<int>>& points) {

        // Sort balloons by their END position.
        // Balloon with the smallest end comes first.
        sort(points.begin(), points.end(),
             [](const auto& a, const auto& b) {
                 return a[1] < b[1];
             });

        // We need at least one arrow for the first balloon.
        int arrows = 1;

        // Shoot the first arrow at the end of the first balloon.
        int arrowPosition = points[0][1];

        // Check all remaining balloons.
        for (int i = 1; i < points.size(); i++) {

            int currentStart = points[i][0];
            int currentEnd = points[i][1];

            // If this balloon starts before or exactly at our
            // arrow position, the same arrow already bursts it.
            if (currentStart <= arrowPosition) {

                // Same arrow works.
                // Do NOT move arrowPosition.
            }

            // This balloon starts after our previous arrow.
            // Therefore, we need another arrow.
            else {

                arrows++;

                // Shoot the new arrow at this balloon's end.
                arrowPosition = currentEnd;
            }
        }

        return arrows;
    }
};