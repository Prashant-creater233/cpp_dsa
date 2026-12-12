#include <iostream>
#include <vector>
using namespace std;


// Raze in a Maze

// void helper(vector<vector<int>> &mat, int r, int c, string path, vector<string> &ans){
//     int n = mat.size();
//     if(r < 0 || c < 0 || r >= n || c >= n || mat[r][c] == 0 || mat[r][c] == -1) {
//         return;
//     }   

//     if(r == n-1 && c == n-1) {
//         ans.push_back(path);
//         return;
//     }   

//     mat[r][c] = -1; // mark as visited

//     helper(mat, r+1, c, path + "D", ans); // down
//     helper(mat, r, c-1, path + "L", ans); // left
//     helper(mat, r, c+1, path + "R", ans); // right
//     helper(mat, r-1, c, path + "U", ans); // up

//     mat[r][c] = 1; // unmark as visited
// }



// vector<string> findPath(vector<vector<int>> &mat){
//     int n = mat.size();
//     vector<string> ans;
//     string path = "";

//     helper(mat, 0, 0, path, ans);

//     return ans;
// }

// int main() {
//     vector<vector<int>> mat = {{1, 0 , 0, 0}, {1, 1, 0, 1}, {1, 1, 0, 0}, {0, 1, 1, 1}};

//     vector<string> ans = findPath(mat);
//     for(string path : ans) {
//         cout << path << endl;
//     }
// }




// Merge Sort (recursive)

// void merge(vector<int> &arr, int st, int mid, int end){ //O(n)
//     vector<int> temp;
//     int i = st, j = mid+1;
//     while(i <= mid && j<=end){
//         if(arr[i] <= arr[j]){   //  agar hma decending order me sort krna hota to yha pe >= use krte
//             temp.push_back(arr[i]);
//             i++;
//         } else {
//             temp.push_back(arr[j]);
//             j++;
//         }
//     }

//     while(i <= mid){
//         temp.push_back(arr[i]);
//         i++;
//     }

//     while(j <= end){
//         temp.push_back(arr[j]);
//         j++;
//     }

//     for(int idx=0; idx<temp.size(); idx++){
//         arr[st + idx] = temp[idx];
//     }
    
// }

// void mergeSort(vector<int> &arr, int st, int end){
//     if(st < end){
//         int mid = st + (end - st) / 2;

//         mergeSort(arr, st, mid); //left half
//         mergeSort(arr, mid + 1, end); // right half

//         merge(arr, st, mid, end);
//     }
// }


// int main(){
//     vector<int> arr {12, 31, 35, 8, 32, 17};

//     mergeSort(arr,0, arr.size()-1);

//     for(int val : arr){
//         cout << val << " ";
//     }

//     return 0;
// }


// Quick Sort ( recursive)

int partition(vector<int> &arr, int st, int end){
    int idx = st-1, pivot = arr[end];
    for(int j=st; j<end; j++){
        if(arr[j] <= pivot){ // decending order me sort krna hota to yha pe >= use krte
            idx++;
            swap(arr[idx], arr[j]);
        }
    }

    idx++;
    swap(arr[idx], arr[end]);
    return idx;
}

void quickSort(vector<int> &arr, int st, int end){
    if(st < end) {
        int pivIdx = partition(arr, st, end);
        quickSort(arr, st, pivIdx-1); // left half

        quickSort(arr, pivIdx+1, end); // right half
    }
}

int main(){
    vector<int> arr {12, 31, 35, 8, 32, 17};

    quickSort(arr,0, arr.size()-1);

    for(int val : arr){
        cout << val << " ";
    }

    return 0;
}


// Count Inversions

// int merge(vector<int> &arr, int st, int mid, int end){
//     vector<int> temp;
//     int i = st, j = mid + 1;
//     int invCount = 0;

//     while(i <= mid && j<=end){
//         if(arr[i] <= arr[j]){
//             temp.push_back(arr[i]);
//             i++;
//         } else {
//             temp.push_back(arr[j]);
//             invCount += (mid - i + 1);
//             j++;
//         }
//     }

//     while(i <= mid){
//         temp.push_back(arr[i]);
//         i++;
//     }

//     while(j <= end){
//         temp.push_back(arr[j]);
//         j++;
//     }

//     for(int idx=0; idx<temp.size(); idx++){
//         arr[st + idx] = temp[idx];
//     }

//     return invCount;
// }

// int mergeSort(vector<int> &arr, int st, int end) {
//     if(st < end) {
//         int mid = st + (end-st)/2;
//         int leftInvCount = mergeSort(arr, st, mid);
//         int rightInvCount = mergeSort(arr, mid + 1, end);

//         int invCount = merge(arr, st, mid, end);
//         return leftInvCount + rightInvCount + invCount;
//     }

//     return 0;
// }

// int main() {
//     // vector<int> arr {6, 3, 5, 2, 7};
//     vector<int> arr {1, 3, 5, 10, 2, 6, 8, 9};

//     int ans = mergeSort(arr, 0, arr.size()-1);
//     cout << "inv count " << ans << endl;

//     return 0;
// }


// class Shape { // abstract class
// public:
//     virtual void draw() = 0; // pure virtual function
// };

// class Circle : public Shape {
// public:
//     void draw() override {
//         cout << "Drawing Circle" << endl;
//     }
// };

// int main() {
//     Circle c1;
//     c1.draw();
//     return 0;
// }

// leetcode 1422
class Solution {
public:
    int maxScore(string s) { //T = O(n)  (better) ( in 1 pass)
        int n = s.size();

        int score = INT_MIN;

        int zeros = 0;
        int ones = 0;

        for(int i=0; i<n-1; i++) {
            if(s[i] == '0') {
                zeros++;
            } else {
                ones++;
            }

            score = max(score, (zeros - ones) );
        }

        if(s[n-1] == '1') {
            ones++;
        }

        return score + ones;
    }
};
class Solution {
public:
    int maxScore(string s) { //T = O(n^2)  (Brute force approach)
        int n = s.size();

        int result = INT_MIN;

        for(int i=0; i<= n-2; i++) {

            // 0 to i -> zero count;
            int zero_count = 0;
            for(int j=0; j<=i; j++) {
                if(s[j] == '0') {
                    zero_count++;
                }
            }

            // i+1 to n-1 -> zero count;
            int one_count = 0;
            for(int j=i+1; j<n; j++) {
                if(s[j] == '1') {
                    one_count++;
                }
            }

            result = max(result, (zero_count + one_count) );
        }

        return result;
    }
};

class Solution {
public:
    int maxScore(string s) { //T = O(n)  (better)
        int n = s.size();

        int result = INT_MIN;
        int totalOne = 0;

        for(int i=0; i<n; i++) {
            if(s[i] == '1') {
                totalOne++;
            }
        }

        int zeros = 0;
        int ones = 0;

        for(int i=0; i<n-1; i++) {
            if(s[i] == '0') {
                zeros++;
            } else {
                ones++;
            }

            int right_ones = totalOne - ones;

            result = max(result, (zeros + right_ones) );
        }

        return result;
    }
};


class Solution {
public:
    bool isPathCrossing(string s) {
        // unordered_set<string> st;
        int n = s.size();

        int x = 0;
        int y = 0;

        string key = to_string(x) + "_" + to_string(y);
        // st.insert(key);

        for(int i=0; i<n; i++) {
            if(s[i] == 'E') {
                x++;
            } else if(s[i] == 'W') {
                x--;
            } else if(s[i] == 'N') {
                y++;
            } else {
                y--;
            }

            key = to_string(x) + "_" + to_string(y);

            // if(st.find(key) != st.end()) {
            //     return true;
            // }

            // st.insert(key);
        }

        return false;
    }
};

