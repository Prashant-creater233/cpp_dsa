#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <map>
#include <unordered_set>
#include <stack>
#include <queue>
using namespace std;

int main() {
    vector<int> arr = {1, 2, 4, 4, 4, 5, 7};
    int x = 4;

    auto it = lower_bound(arr.begin(), arr.end(), x);

    cout << "Lower Bound Index: " << it - arr.begin();
    return 0;
}

int main() {
    vector<int> arr = {1, 2, 4, 4, 4, 5, 7};
    int x = 4;

    auto it = upper_bound(arr.begin(), arr.end(), x);

    cout << "Upper Bound Index: " << it - arr.begin();
    return 0;
}

int binarySearch(vector<int>& arr, int x) {
    int low = 0, high = arr.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == x)
            return mid;
        else if (arr[mid] < x)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

vector<int> searchRange(vector<int>& arr, int x) {
    int first = lower_bound(arr.begin(), arr.end(), x) - arr.begin();

    if (first == arr.size() || arr[first] != x)
        return {-1, -1};

    int last = upper_bound(arr.begin(), arr.end(), x) - arr.begin() - 1;

    return {first, last};
}

void reverseArray(vector<int>& arr) {
    int i = 0, j = arr.size() - 1;

    while (i < j) {
        swap(arr[i], arr[j]);
        i++;
        j--;
    }
}

// check if sentence is pangram
class Solution {
public:
    bool checkIfPangram(string sentence) {
        unordered_set<char> s;
    
        for(int i=0; i<sentence.size(); i++) {
            s.insert(sentence[i]);
        }

        return s.size() == 26;
    }
};


//Happy Number

class Solution {
public:
    bool isHappy(int n) {
        unordered_set<int> s;

        if(n < 0) {
            return false;
        }

        while(n != 1 && s.find(n) == s.end()) {
            s.insert(n);

            int sum = 0;

            while(n != 0) {
                int dig = n % 10;
                sum += dig * dig;
                n = n /10;
            }

            n = sum;
        }

        return n == 1;
    }
};


// intersection of two arrays

class Solution {
public:
    vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
        unordered_set<int> s1;
        int n = nums1.size();
        int m = nums2.size();
        unordered_set<int> result;

        for(int i=0; i<n; i++) {
            s1.insert(nums1[i]);
        }

        for(int j=0; j<m; j++) {
            if(s1.find(nums2[j]) != s1.end()) {
                result.insert(nums2[j]);
            }
        }

        vector<int> ans(result.begin(), result.end());
        return ans;
    }
};

// Binary tree inorder traversal

// class Solution {
// public:
//     vector<int> inorderTraversal(TreeNode* root) {
//         vector<int> ans;
//         TreeNode* curr = root;

//         // Morris inorder traversal algorithm
//         while(curr != NULL) {
//             if(curr->left == NULL) {
//                 ans.push_back(curr->val);
//                 curr = curr->right;
//             } else {
//                 //find the IP
//                 TreeNode* IP = curr->left;
//                 while(IP->right != NULL && IP->right != curr) {
//                     IP = IP->right;
//                 }

//                 if(IP->right == NULL) {
//                     IP->right = curr; //create
//                     curr = curr->left;
//                 } else {
//                     IP->right = NULL; //delete
//                     ans.push_back(curr->val);
//                     curr = curr->right;
//                 }
//             }
//         }

//         return ans;
//     }
// };


//single number

class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int ans =0;
        for(int val : nums){
            ans = ans^val;
        }
        return ans;
        
    }
};


// // Leetcode 100 same tree

//     bool isSameTree(TreeNode* p, TreeNode* q) {
//         if(p == NULL || q == NULL) {
//             return p == q;
//         }

//         bool isLeftSame = isSameTree(p->left, q->left);
//         bool isRightSame = isSameTree(p->right, q->right);

//         return (isLeftSame && isRightSame && (p->val == q->val));
//     }
// };


// isomorphic string

class Solution {
public:
    bool isIsomorphic(string s, string t) {

        if (s.length() != t.length()) {
            return false;
        }

        map<char, char> mp1;
        map<char, char> mp2;

        for (int i = 0; i < s.length(); i++) {

            // s -> t check
            if (mp1.find(s[i]) != mp1.end()) {
                if (mp1[s[i]] != t[i]) {
                    return false;
                }
            }

            // t -> s check
            if (mp2.find(t[i]) != mp2.end()) {
                if (mp2[t[i]] != s[i]) {
                    return false;
                }
            }

            // mapping store
            mp1[s[i]] = t[i];
            mp2[t[i]] = s[i];
        }

        return true;
    }
};


// valid anagram

class Solution {
public:
    bool isAnagram(string s, string t) { //O(n)
        if(s.size() != t.size()) {
            return false;
        }
        
        int freq[26] = {0};
        for(int i=0; i<s.size(); i++) {
            freq[s[i] - 'a']++;
            freq[t[i] - 'a']--;
        }

        for(int i=0; i<26; i++) {
            if(freq[i] != 0) {
                return false;
            }
        }

        return true;
    }
};


//count number of words

class Solution {
  public:
    int countWords(string &s) {
        // code here
        int count = 0;
        bool inWord = false;
        
        for(int i=0; i<s.size(); i++) {
            if(s[i] == ' ' || s[i] == '\n' || s[i] == '\t') {
                inWord = false;
            } else if (!inWord) {
                count++;
                inWord = true;
            }
        }
        
        return count;
    }
};

// minimum repeat to make a substring

class Solution {
  public:
    int minRepeats(string& s1, string& s2) {
        // code here
        
        string temp = "";
        int count = 0;
        
        while(temp.length() < s2.length()) {
            temp += s1;
            count++;
        }
        
        //current string check
        if(temp.find(s2) != string::npos) {
            return count;
        }
        
        //one extra repetation
        temp += s1;
        count++;
        
        if(temp.find(s2) != string::npos) {
            return count;
        }
        
        return -1;
        
    }
};


//leetcode 114
// flatteb binary tree in linked lsit
// class Solution {
// public:
//     TreeNode* nextRight = NULL; // declare as globally

//     void flatten(TreeNode* root) {
//         if(root == NULL) {
//             return;
//         }

//         flatten(root->right);
//         flatten(root->left);

//         root->left = NULL;
//         root->right = nextRight;
//         nextRight = root;
//     }
// };


//merge two binary trees
//leetcode 617

// class Solution {
// public:
//     TreeNode* mergeTrees(TreeNode* root1, TreeNode* root2) {
//         if(!root1 && !root2) {
//             return NULL;
//         }
//         if(root1==NULL){
//             return root2;
//         }
//         if(root2==NULL){
//             return root1;
//         }

//         TreeNode* root = new TreeNode(root1->val + root2->val);

//         root->left = mergeTrees(root1->left, root2->left);
//         root->right = mergeTrees(root1->right, root2->right);

//         return root;
//     }
// };


//Length of last word
// leeetcode 58
class Solution {
public:
    int lengthOfLastWord(string s) {
        int count = 0;
        int n = s.size();
        int i = n-1;

        while(i>=0 && s[i] == ' ') {
            i--;
        } 

        while(i>=0 && s[i] != ' ') {
            count++; i--;
        }

        return count;
    }
};


// constuct binary tree from preorder and inorder traversal

// class Solution {
// public:
//     int search(vector<int>& inorder, int left, int right, int val) {
//         for(int i=left; i<=right; i++) {
//             if(inorder[i] == val) {
//                 return i;
//             }
//         }

//         return -1;
//     }

//     TreeNode* helper(vector<int>& preorder, vector<int>& inorder, int& preIdx, int left, int  right) {
//         if(left > right) {
//             return NULL;
//         }

//         TreeNode* root = new TreeNode(preorder[preIdx]);

//         int inIdx = search(inorder, left, right, preorder[preIdx]);
//         preIdx++;;

//         root->left = helper(preorder, inorder, preIdx, left, inIdx-1);
//         root->right = helper(preorder, inorder, preIdx, inIdx+1, right);

//         return root;
//     }

//     TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
//         int preIdx = 0;
//         return helper(preorder, inorder, preIdx, 0, inorder.size()-1);
//     }
// };




// BST (binary serach tree)

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
// class Solution {
// public:
//     int prevOrder = 0;

//     int kthSmallest(TreeNode* root, int k) {
//         if(root == NULL) {
//             return -1;
//         }

//         if(root->left != NULL) {
//             int leftAns = kthSmallest(root->left, k);
//             if(leftAns != -1) {
//                 return leftAns;
//             }
//         }

//         if(prevOrder + 1 == k) {
//             return root->val;
//         }
//         prevOrder = prevOrder + 1;

//         if(root->right != NULL) {
//             int rightAns = kthSmallest(root->right, k);
//             if(rightAns != -1) {
//                 return rightAns;
//             }
//         }

//         return -1;
//     }
// };


// Minimun distance between nodes

// class Solution {
// public:
//     TreeNode* prev = NULL;

//     int minDiffInBST(TreeNode* root) {
//         if(root == NULL) {
//             return INT_MAX;
//         }

//         int ans = INT_MAX;
//         if(root->left != NULL) {
//             int leftMin = minDiffInBST(root->left);
//             ans = min(ans, leftMin);
//         }

//         if(prev != NULL) {
//             ans = min(ans, root->val - prev->val);
//         }
//         prev = root;

//         if(root->right != NULL) {
//             int rightMin = minDiffInBST(root->right);
//             ans = min(ans, rightMin);
//         }
        
//         return ans;
//     }
// };


// validate bst

// class Solution {
// public:
//     bool helper(TreeNode* root, TreeNode* min, TreeNode* max) {
//         if(root == NULL) {
//             return true;
//         }

//         if(min != NULL && root->val <= min->val) {
//             return false;
//         }

//         if(max != NULL && root->val >= max->val) {
//             return false;
//         }

//         return helper(root->left, min, root) && helper(root->right, root, max);
//     }

//     bool isValidBST(TreeNode* root) {

//         return helper(root, NULL, NULL);
//     }
// };


// convert sorted tree into binary serach tree 

// class Solution {
// public:
//     TreeNode* helper(vector<int>& nums, int st, int end) {
//         if(st > end) {
//             return NULL;
//         }

//         int mid = st + (end-st)/2;

//         TreeNode* root = new TreeNode(nums[mid]);
        
//         root->left = helper(nums, st, mid-1);
//         root->right = helper(nums, mid+1, end);

//         return root;
//     }

//     TreeNode* sortedArrayToBST(vector<int>& nums) {

//         return helper(nums, 0, nums.size()-1);
//     }
// };

//flatten binary tree

// class Solution {
// public:
//     TreeNode* nextRight = NULL; // declare as globally

//     void flatten(TreeNode* root) {
//         if(root == NULL) {
//             return;
//         }

//         flatten(root->right);
//         flatten(root->left);

//         root->left = NULL;
//         root->right = nextRight;
//         nextRight = root;
//     }
// };


// count negatve no of matrix

class Solution {
public:
    int countNegatives(vector<vector<int>>& grid) {
        int count = 0;
        int m = grid.size();
        int n = grid[0].size();

        for(int i=0; i<m; i++) {
            int st =0, end = n-1;
            int ans = n;

            while(st <= end) {
                int mid = st + (end - st)/2;
                
                if(grid[i][mid] < 0) {
                    ans = mid;
                    end = mid-1;
                } else {
                    st = mid + 1;
                }
            }
            
            count += n - ans;
        }

        return count;
    }
};


// maximum width of binary tree

// class Solution {
// public:
//     int widthOfBinaryTree(TreeNode* root) {
//         queue<pair<TreeNode*, unsigned long long>> q;
//         q.push({root, 0});
//         int maxWidth = 0;

//         while(q.size() > 0) {
//             unsigned long long currLevelSize = q.size();
//             unsigned long long stIdx = q.front().second;
//             unsigned long long endIdx = q.back().second;

//             maxWidth = max(maxWidth, (int)(endIdx - stIdx + 1));

//             for(int i=0; i<currLevelSize; i++) {
//                 auto curr = q.front();
//                 q.pop();

//                 if(curr.first->left) {
//                     q.push({curr.first->left, curr.second*2 + 1});
//                 }

//                 if(curr.first->right) {
//                     q.push({curr.first->right, curr.second*2 + 2});
//                 }
//             }
//         }

//         return maxWidth;
//     }
// };



// convert bst from preorder leetcode 1008

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
// class Solution { // O(n*2)
// public:
//     TreeNode* helper(vector<int>& preorder, int& i, int bound) {   
//         if(i >= preorder.size() || preorder[i] > bound) {
//             return NULL;
//         }

//         TreeNode* root = new TreeNode(preorder[i]);
//         i++;

//         root->left = helper(preorder, i, root->val);
//         root->right = helper(preorder, i, bound);

//         return root;
//     }

//     TreeNode* bstFromPreorder(vector<int>& preorder) {
//         int i = 0;
//         return helper(preorder, i, INT_MAX);
//     }
// };

// convert bst from preorder leetcode 1008

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
// class Solution { // O(n*2)
// public:
//     TreeNode* helper(vector<int>& preorder, int& i, int bound) {   
//         if(i >= preorder.size() || preorder[i] > bound) {
//             return NULL;
//         }

//         TreeNode* root = new TreeNode(preorder[i]);
//         i++;

//         root->left = helper(preorder, i, root->val);
//         root->right = helper(preorder, i, bound);

//         return root;
//     }

//     TreeNode* bstFromPreorder(vector<int>& preorder) {
//         int i = 0;
//         return helper(preorder, i, INT_MAX);
//     }
// };


//kth lowest element in bst

// class Solution {
// public:
//     int prevOrder = 0;

//     int kthSmallest(TreeNode* root, int k) {
//         if(root == NULL) {
//             return -1;
//         }

//         if(root->left != NULL) {
//             int leftAns = kthSmallest(root->left, k);
//             if(leftAns != -1) {
//                 return leftAns;
//             }
//         }

//         if(prevOrder + 1 == k) {
//             return root->val;
//         }
//         prevOrder = prevOrder + 1;

//         if(root->right != NULL) {
//             int rightAns = kthSmallest(root->right, k);
//             if(rightAns != -1) {
//                 return rightAns;
//             }
//         }

//         return -1;
//     }
// };


// lowest common ancestor

// class Solution {
// public:
//     TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
//         if(root == NULL) {
//             return NULL;
//         }

//         if(root->val > p->val && root->val > q->val) { //left suubtree
//             return lowestCommonAncestor(root->left, p, q);
//         } else if(root->val < p->val && root->val < q->val) { //right subtree
//             return lowestCommonAncestor(root->right, p, q);
//         } else {
//             return root;
//         }
//     }
// };


//minimum distanxe between bst nodes

// class Solution {
// public:
//     TreeNode* prev = NULL;

//     int minDiffInBST(TreeNode* root) {
//         if(root == NULL) {
//             return INT_MAX;
//         }

//         int ans = INT_MAX;
//         if(root->left != NULL) {
//             int leftMin = minDiffInBST(root->left);
//             ans = min(ans, leftMin);
//         }

//         if(prev != NULL) {
//             ans = min(ans, root->val - prev->val);
//         }
//         prev = root;

//         if(root->right != NULL) {
//             int rightMin = minDiffInBST(root->right);
//             ans = min(ans, rightMin);
//         }
        
//         return ans;
//     }
// };


//Recover Binary Search tree

// class Solution {
// public:
//     TreeNode* prev = NULL;
//     TreeNode* first = NULL;
//     TreeNode* second = NULL;

//     void inorder(TreeNode* root) {
//         if(root == NULL) {
//             return;
//         }

//         inorder(root->left);

//         if(prev != NULL && prev->val > root->val) {
//             if(first == NULL) {
//                 first = prev;
//             }
//             second = root;
//         }
//         prev = root;

//         inorder(root->right);
//     }

//     void recoverTree(TreeNode* root) {
//         inorder(root);

//         int temp = first->val;
//         first->val = second->val;
//         second->val = temp;
//     }
// };


//Populate Next Right Pointers

// class Solution {
// public:
//     Node* connect(Node* root) {
//         if(root == NULL || root->left == NULL) {
//             return root;
//         }

//         queue<Node*> q;
//         q.push(root);
//         q.push(NULL); //mark the end of a level

//         Node* prev = NULL;

//         while(q.size() > 0) {
//             Node* curr = q.front();
//             q.pop();

//             if(curr == NULL) {
//                 if(q.size() == 0) {
//                     break;
//                 }

//                 q.push(NULL);
//             } else {
//                 if(curr->left != NULL) {
//                     q.push(curr->left);
//                 }

//                 if(curr->right != NULL) {
//                     q.push(curr->right);
//                 }

//                 if(prev != NULL) {
//                     prev->next = curr;
//                 }
//             }

//             prev = curr;
//         }

//         return root;
//     }
// };


// Transformation array

class Solution {
public:
    vector<int> constructTransformedArray(vector<int>& nums) {
        int n = nums.size();
        vector<int> result(n, 0);

        for (int i = 0; i < n; i++) {
            int idx = ((i + nums[i]) % n + n) % n;
            result[i] = nums[idx];
        }

        return result;
    }
};



//square of a sorted array

class Solution {
public:
    vector<int> sortedSquares(vector<int>& nums) {
        int n = nums.size();
        vector<int> ans(n);

        int left=0, right=n-1;
        for(int i=n-1; i>=0; i--) {
            if(abs(nums[left]) < abs(nums[right])) {
                ans[i] = nums[right]*nums[right];
                right--;
            } else {
                ans[i] = nums[left]*nums[left];
                left++;
            }
        }

        return ans;
    }
};


//Two sum ||

class Solution {
public:
    vector<int> twoSum(vector<int>& arr, int target) {
        int n = arr.size();
        vector<int> ans;

        int st = 0, end = n-1;
        while(st < end) {
            if(arr[st] + arr[end] < target){
                st++;
            } else if(arr[st] + arr[end] > target) {
                end--;
            } else {
                ans.push_back(st+1);
                ans.push_back(end+1);
                break;
            }
        }

        return ans;
    }
};



// populate next right pointers


// class Solution {
// public:
//     Node* connect(Node* root) {
//         if(root == NULL || root->left == NULL) {
//             return root;
//         }

//         queue<Node*> q;
//         q.push(root);
//         q.push(NULL); //mark the end of a level

//         Node* prev = NULL;

//         while(q.size() > 0) {
//             Node* curr = q.front();
//             q.pop();

//             if(curr == NULL) {
//                 if(q.size() == 0) {
//                     break;
//                 }

//                 q.push(NULL);
//             } else {
//                 if(curr->left != NULL) {
//                     q.push(curr->left);
//                 }

//                 if(curr->right != NULL) {
//                     q.push(curr->right);
//                 }

//                 if(prev != NULL) {
//                     prev->next = curr;
//                 }
//             }

//             prev = curr;
//         }

//         return root;
//     }
// };


// Populating next pointer

// class Solution {
// public:
//     Node* connect(Node* root) {
//         if(root == NULL || root->left == NULL) {
//             return root;
//         }

//         queue<Node*> q;
//         q.push(root);
//         q.push(NULL);

//         Node* prev = NULL;

//         while(q.size() > 0) {
//             Node* curr = q.front();
//             q.pop();

//             if(curr == NULL) {
//                 if(q.size() == 0) {
//                     break;
//                 }
//                 q.push(NULL);
//             } else {
//                 if(curr->left != NULL) {
//                     q.push(curr->left);
//                 }

//                 if(curr->right != NULL) {
//                     q.push(curr->right);
//                 }

//                 if(prev != NULL) {
//                     prev->next = curr;
//                 }
//             }
//             prev = curr;
//         }

//         return root;
//     }
// };


// sort array by parity

class Solution {
public:
    vector<int> sortArrayByParity(vector<int>& nums) {
        int j = 0;

        for(int i = 0; i < nums.size(); i++) {
            if(nums[i] % 2 == 0) {
                swap(nums[i], nums[j]);
                j++;
            }
        }

        return nums;
    }
};


// row with maximum ones


class Solution {
public:
    vector<int> rowAndMaximumOnes(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();

        int maxx = -1;
        int idx = 0;

        for(int i = 0; i < m; i++) {
            int curr = 0;

            for(int j = 0; j < n; j++) {
                curr += mat[i][j];
            }

            if(curr > maxx) {
                maxx = curr;
                idx = i;
            }
        }

        return {idx, maxx};
    }
};



// max row with ones


class Solution {
public:
    vector<int> rowAndMaximumOnes(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();

        int maxx = -1;
        int idx = 0;

        for(int i = 0; i < m; i++) {
            int curr = 0;

            for(int j = 0; j < n; j++) {
                curr += mat[i][j];
            }

            if(curr > maxx) {
                maxx = curr;
                idx = i;
            }
        }

        return {idx, maxx};
    }
};


// running sum of 1d array

class Solution {
public:
    vector<int> runningSum(vector<int>& nums) {
        vector<int> ans;
        int s = 0;
        int n = nums.size();

        for (int i = 0; i < n; i++) {
            s = s + nums[i];
            ans.push_back(s);
        }

        return ans;
    }
};

// convert 1d into 2d array

class Solution {
public:
    vector<vector<int>> construct2DArray(vector<int>& original, int m, int n) {
        if(m * n != original.size()) {
            return {};
        }

        vector<vector<int>> ans(m, vector<int>(n));
        int index = 0;
        for(int i=0; i<m; i++) {
            for(int j=0; j<n; j++) {
                ans[i][j] = original[index];
                index++;
            }
        }

        return ans;
    }
};

// add digits

class Solution {
public:
    int addDigits(int num) {
        while(!(num >= 0 && num <= 9) ) {
            int ans = 0;
            while(num != 0 ) {
                int digit = num%10;
                ans += digit;
                num = num/10;
            }
            num = ans;
        }

        return num;
    }
};


//clear digits

class Solution {
public:
    string clearDigits(string s) {
        string ans;

        for(int i = 0; i < s.size(); i++) {
            if(s[i] >= '0' && s[i] <= '9') {
                ans.pop_back();
            }
            else {
                ans.push_back(s[i]);
            }
        }

        return ans;
    }
};


// Rotating Oranges

// class Solution {
// public:
//     int orangesRotting(vector<vector<int>>& grid) {
//         int n = grid.size();
//         int m = grid[0].size();
//         int ans = 0;

//         vector<vector<bool>> vis(n, vector<bool>(m, false));
//         queue<pair<pair<int, int>, int>> q; // (i,j), time

//         // pushing all sources in queue
//         for(int i=0; i<n; i++) {
//             for(int j=0; j<m; j++) {
//                 if(grid[i][j] == 2) {
//                     q.push({{i,j}, 0});
//                     vis[i][j] = true;
//                 }
//             }
//         }

//         while(q.size() > 0) {
//             int i = q.front().first.first;
//             int j = q.front().first.second;
//             int time = q.front().second;
//             q.pop();

//             ans = max(ans, time);

//             if(i-1 >= 0 && !vis[i-1][j] && grid[i-1][j] == 1) { // top
//                 q.push({{i-1, j}, time+1});
//                 vis[i-1][j] = true;
//             }

//             if(j+1 < m && !vis[i][j+1] && grid[i][j+1] == 1) { // right
//                 q.push({{i, j+1}, time+1});
//                 vis[i][j+1] = true;
//             }

//             if(i+1 < n && !vis[i+1][j] && grid[i+1][j] == 1) { // bottom
//                 q.push({{i+1, j}, time+1});
//                 vis[i+1][j] = true;
//             }

//             if(j-1 >= 0 && !vis[i][j-1] && grid[i][j-1] == 1) { // left-1
//                 q.push({{i, j-1}, time+1});
//                 vis[i][j-1] = true;
//             }
//         }

//         //check for fresh orange
//         for(int i=0; i<n; i++) {
//             for(int j=0; j<m; j++) {
//                 if(grid[i][j] == 1 && !vis[i][j]) {
//                     return -1;
//                 }
//             }
//         }

//         return ans;
//     }
// };


//sort array

class Solution {
public:
    int oddCells(int m, int n, vector<vector<int>>& indices) {
        vector<vector<int>> mat(m, vector<int>(n, 0));
        
        for(int i=0; i<indices.size(); i++) {
            int row = indices[i][0];
            int col = indices[i][1];

            for(int j=0; j<n; j++) {
                mat[row][j]++;
            }

            for(int j=0; j<m; j++) {
                mat[j][col]++;
            }
        }
        
        int count = 0;
        for(int i=0; i<m; i++) {
            for(int j=0; j<n; j++) {
                if((mat[i][j] %2) != 0) {
                    count++;
                }
            }
        }

        return count;
    }
};


class Solution {
public:
    string generateTheString(int n) {
        string s(n, 'p');
        if(n%2 == 0) {
            s[n-1] = 'z';
        }

        return s;
    }
};


// Course Schedule

class Solution {
public:
    bool isCycleDFS(int src, vector<bool> &vis, vector<bool> &recPath, vector<vector<int>>& edges) {
        vis[src] = true;
        recPath[src] = true;

        for(int i=0; i<edges.size(); i++) {
            int v = edges[i][0];
            int u = edges[i][1];

            if(u == src) {
                if(!vis[v]) {
                    if(isCycleDFS(v, vis, recPath, edges)) {
                        return true;
                    }
                } else if(recPath[v]) {
                    return true;
                }
            }
        }

        recPath[src] = false;
        return false;
    }

    bool canFinish(int n, vector<vector<int>>& edges) {
        vector<bool> vis(n, false);
        vector<bool> recPath(n, false);

        for(int i=0; i<n; i++) {
            if(!vis[i]) {
                if(isCycleDFS(i, vis, recPath, edges)) {
                    return false;
                }
            }
        }

        return true;
    }
};


// couse schedule 2

class Solution {
public:
    bool isCycleDFS(int src, vector<bool> &vis, vector<bool> &recPath, vector<vector<int>>& edges) {
        vis[src] = true;
        recPath[src] = true;

        for(int i=0; i<edges.size(); i++) {
            int v = edges[i][0]; 
            int u = edges[i][1]; 

            if(src == u) {
                if(!vis[v]) {
                    if(isCycleDFS(v, vis, recPath, edges)) {
                        return true;
                    }
                } else if(recPath[v]) { //BACK EDGE -> cycle
                    return true;
                }
            }
        }

        recPath[src] = false;
        return false;
    }

    void topoOrder(int src, vector<bool> &vis, stack<int> &s, vector<vector<int>>& edges) {
        vis[src] = true;

        for(int i=0; i<edges.size(); i++) {
            int v = edges[i][0]; 
            int u = edges[i][1]; 

            if(src == u) {
                if(!vis[v]) {
                    topoOrder(v, vis, s, edges);
                }
            }
        }

        s.push(src);
    } 

    vector<int> findOrder(int n, vector<vector<int>>& edges) {
        vector<bool> vis(n, false);
        vector<bool> recPath(n, false);
        vector<int> ans;

        for(int i=0; i<n; i++) {
            if(!vis[i]) {
                if(isCycleDFS(i, vis, recPath, edges)) {
                    return ans;
                }
            }
        }

        // Topological sorted order - DAG
        stack<int> s;
        vis.assign(n, false);

        for(int i=0; i<n; i++) {
            if(!vis[i]) {
                topoOrder(i, vis, s, edges);
            }
        }

        while(s.size() > 0) {
            ans.push_back(s.top());
            s.pop();
        }

        return ans;
    }
};


// Flood Fill

class Solution {
public:
    void dfs(vector<vector<int>>& image, int i, int j, int newColor, int orgColor) {
        if(i < 0 || j < 0 || i >= image.size() || j >= image[0].size() || image[i][j] != orgColor || image[i][j] == newColor) {
            return;
        }

        image[i][j] = newColor;

        dfs(image, i-1, j, newColor, orgColor); //top
        dfs(image, i, j+1, newColor, orgColor); //right
        dfs(image, i+1, j, newColor, orgColor); //bottom
        dfs(image, i, j-1, newColor, orgColor); //left
    }

    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        dfs(image, sr, sc, color, image[sr][sc]);

        return image;
    }
};


// sort colors

class Solution {
public:
    void sortColors(vector<int>& nums) { // O(n)
        int n = nums.size();
        int low = 0, mid = 0, high = n-1;

        while(mid <= high) {
            if(nums[mid] == 0) {
                swap(nums[low], nums[mid]);
                mid++;
                low++;
            } else if(nums[mid] == 1) {
                mid++;
            } else { // 2
                swap(nums[high], nums[mid]);
                high--;
            }
        }
    }
};


// Add two Integers

class Solution {
public:
    int sum(int num1, int num2) {
        int ans = num1 + num2;

        return ans;
    }
};



// add to array form integers


class Solution {
public:
    vector<int> addToArrayForm(vector<int>& num, int k) {

        vector<int> ans;

        int i = num.size() - 1;

        while(i >= 0 || k > 0) {

            if(i >= 0) {
                k += num[i];
                i--;
            }

            ans.push_back(k % 10);
            k = k / 10;
        }

        reverse(ans.begin(), ans.end());

        return ans;
    }
};


// Maximum product of two digits

class Solution {
public:
    int maxProduct(int n) {
        vector<int> ans;

        while(n > 0) {
            int dig = n % 10;
            ans.push_back(dig);
            n = n/10;
        }

        int maxProd = INT_MIN;
        for(int i=0; i<ans.size(); i++) {
            for(int j=i+1; j<ans.size(); j++){
                int prod = ans[i]*ans[j];
                maxProd = max(maxProd, prod);
            }
        }

        return maxProd;
    }
};



//generate a string with characters that have odd counts

class Solution {
public:
    string generateTheString(int n) {
        string s(n, 'p');
        if(n%2 == 0) {
            s[n-1] = 'z';
        }

        return s;
    }
};


// 4sum

class Solution {
public:
    vector<vector<int>> fourSum(vector<int>& nums, int tar) {
        vector<vector<int>> ans;
        int n = nums.size();

        sort(nums.begin(), nums.end());

        for(int i=0; i<n; i++) {
            if(i > 0 && nums[i] == nums[i-1]) continue;

            for(int j=i+1; j<n; ) {

                int p = j+1, q = n-1;

                while(p < q) {
                    long long sum = (long long)nums[i] + (long long)nums[j] + (long long)nums[p] + (long long)nums[q];

                    if(sum < tar) {
                        p++;
                    } else if(sum > tar) {
                        q--;
                    } else{ // sum == tar
                        ans.push_back({nums[i], nums[j], nums[p], nums[q]});
                        p++;  q--;

                        while(p < q &&  nums[p] == nums[p-1]) p++;
                    }
                }

                j++;
                while(j < n && nums[j] == nums[j-1]) j++;
            }
        }

        return ans;
    }
};

//swap nodes in pair


// class Solution {
// public:
//     ListNode* swapPairs(ListNode* head) {
//         if(head == NULL || head->next == NULL) {
//             return head;
//         }

//         ListNode* first = head;
//         ListNode* sec = head->next;
//         ListNode* prev = NULL;

//         while(first != NULL && sec != NULL) {
//            ListNode* third = sec->next;

//            sec->next = first;
//            first->next = third;

//            if(prev != NULL) {
//             prev->next = sec;
//            } else {
//             head = sec;
//            }

//            //update
//            prev = first;
//            first = third;
//            if(third != NULL) {
//             sec = third->next;
//            } else {
//             sec = NULL;
//            }
//         }

//         return head;
//     }
// };


// next permutations

class Solution {
public:
    void nextPermutation(vector<int>& A) { // TC O(n)  SC O(1)
        //step1 find the pivot
        int pivot = -1, n = A.size();
        for(int i=n-2; i>=0; i--){
            if(A[i] < A[i+1]) {
                pivot = i;
                break;
            }
        }
        if(pivot == -1){
            reverse(A.begin(), A.end()); //in place changes
            return;
        }

        //step2 : next larger element
        for(int i=n-1; i>pivot;  i--){
            if(A[i] > A[pivot]){
                swap(A[i], A[pivot]);
                break;
            }
        }

        //step3 : reverse (piv+1 to n-1)

        //reverse(A.begin() + pivot + 1, A.end());  // Alternate method to reverse

    
        int i=pivot+1, j=n-1;
        while(i <= j) {
            swap(A[i], A[j]);
            i++;
            j--;
        }

    }
};


//remove duplicates from sorted array

class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        if (nums.empty()) return 0;
        
        int i = 0;
        
        for (int j = 1; j < nums.size(); j++) {
            if (nums[j] != nums[i]) {
                i++;
                nums[i] = nums[j];
            }
        }
         
        return i + 1;
    }
};


//reverse nodes in k group

// class Solution {
// public:
//     ListNode* reverseKGroup(ListNode* head, int k) {
//         ListNode* temp = head;
//         int count = 0;

//         //check if nodes exixt
//         while(count < k) {
//             if(temp == NULL) {
//                 return head;
//             }
//             temp = temp->next;
//             count++;
//         }

//         //recursively call for rest of LL
//         ListNode* prevNode = reverseKGroup(temp, k);

//         //reverse current group
//         temp = head; count = 0;
//         while(count < k) {
//             ListNode* next = temp->next;
//             temp->next = prevNode;
//             prevNode = temp;
//             temp = next;

//             count++;
//         }

//         return prevNode;
//     }
// };



// leetcode 1192

class Solution {
public:
    int time;
    vector<int> dt, low;

    void dfs(int u, int parU, vector<vector<int>> &adj, vector<vector<int>> &cc) {
        dt[u] = low[u] = ++time;

        for(int i=0; i<adj[u].size(); i++) {
            int v = adj[u][i];

            if(dt[v] == -1) {
                dfs(v, u, adj, cc);
                //update low
                low[u] = min(low[v], low[u]);

                //Bridge
                if(low[v] > dt[u]) {
                    cc.push_back({u, v});
                }
            } else if(v != parU) {
                low[u] = min(low[u], dt[v]);
            }
        }
    }

    vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
        //adj
        vector<vector<int>> adj(n);
        for(int i=0; i<connections.size(); i++) {
            int u = connections[i][0];
            int v = connections[i][1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        time = 0;
        dt.resize(n, -1);
        low.resize(n);

        vector<vector<int>> bridges;

        for(int i=0; i<n; i++) {
            if(dt[i] == -1) {
                dfs(i, -1, adj, bridges);
            }
        }

        return bridges;
    }
};


// Delelete node in linked list

// class Solution {
// public:
//     void deleteNode(ListNode* node) {
//         node->val = node->next->val;

//         node->next = node->next->next;
//     }
// };


//Remove duplicates from sorted array

class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        if (nums.empty()) return 0;
        
        int i = 0;
        
        for (int j = 1; j < nums.size(); j++) {
            if (nums[j] != nums[i]) {
                i++;
                nums[i] = nums[j];
            }
        }
         
        return i + 1;
    }
};


// Keys and rooms

class Solution {
public:
    void dfs(int src, vector<bool> &vis, vector<vector<int>>& rooms) {
        vis[src] = true;

        for(int key : rooms[src]) {
            if(!vis[key]) {
                dfs(key, vis, rooms);
            }
        }
    }

    bool canVisitAllRooms(vector<vector<int>>& rooms) {
        int n = rooms.size();
        vector<bool> vis(n, false);

        dfs(0, vis, rooms);

        for(int i=0; i<n; i++) {
            if(!vis[i]) {
                return false;
            }
        }

        return true;
    }
};


// Find the town judge

class Solution {
public:
    int findJudge(int n, vector<vector<int>>& trust) {
        vector<int> outdegree(n+1, 0);           
        vector<int> indegree(n+1, 0);

        for(int i=0; i<trust.size(); i++) {
            int a = trust[i][0];
            int b = trust[i][1];

            outdegree[a]++;
            indegree[b]++;
        }

        for(int i=1; i<=n; i++) {
            if(indegree[i] == n-1 && outdegree[i] == 0) {
                return i;
            }
        }  

        return -1;  
    }
};


//Finnd centre of start graph

class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        if(edges[0][0] == edges[1][0] || 
           edges[0][0] == edges[1][1]) {
            return edges[0][0];
        }

        return edges[0][1];
    }
};


//critical connections in network graph

class Solution {
public:
    int time;
    vector<int> dt, low;

    void dfs(int u, int parU, vector<vector<int>> &adj, vector<vector<int>> &cc) {
        dt[u] = low[u] = ++time;

        for(int i=0; i<adj[u].size(); i++) {
            int v = adj[u][i];

            if(dt[v] == -1) {
                dfs(v, u, adj, cc);
                //update low
                low[u] = min(low[v], low[u]);

                //Bridge
                if(low[v] > dt[u]) {
                    cc.push_back({u, v});
                }
            } else if(v != parU) {
                low[u] = min(low[u], dt[v]);
            }
        }
    }

    vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
        //adj
        vector<vector<int>> adj(n);
        for(int i=0; i<connections.size(); i++) {
            int u = connections[i][0];
            int v = connections[i][1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        time = 0;
        dt.resize(n, -1);
        low.resize(n);

        vector<vector<int>> bridges;

        for(int i=0; i<n; i++) {
            if(dt[i] == -1) {
                dfs(i, -1, adj, bridges);
            }
        }

        return bridges;
    }
};


// house robber2

class Solution {
public:
    int helper(vector<int>& nums, int st, int end) { //house robber 1 - logic
        int n = nums.size();

        vector<int> dp(n-1);

        int prev1 = nums[st];
        int prev2 = max(nums[st] , nums[st+1]);
        int result = prev2;

        for(int i=st+2, j=2; i<=end; i++, j++) {
            result = max(prev2, prev1 + nums[i]);

            prev1 = prev2;
            prev2 = result;
        }

        return result;
    }

    int rob(vector<int>& nums) {
        int n = nums.size();
        if(n == 1) return nums[0];
        if(n == 2) return max(nums[0], nums[1]);
        
        return max(helper(nums, 0, n-2), helper(nums, 1, n-1));
    }
};


// house robber

class Solution {
public:
    int rob(vector<int>& nums) { // O(n)
        int n = nums.size();

        if(n == 1) return nums[0];

        int prev1 = nums[0];
        int prev2 = max(nums[0], nums[1]);
        int result = prev2;

        for(int i=2; i<n; i++) {
            result = max(prev1 + nums[i], prev2);
            prev1 = prev2;
            prev2 = result;
        }

        return result;
    }
};


// house robber - 1

class Solution {
public:
    int rob(vector<int>& nums) { // O(n)
        int n = nums.size();

        if(n == 1) return nums[0];

        int prev1 = nums[0];
        int prev2 = max(nums[0], nums[1]);
        int result = prev2;

        for(int i=2; i<n; i++) {
            result = max(prev1 + nums[i], prev2);
            prev1 = prev2;
            prev2 = result;
        }

        return result;
    }
};




// house robber - II

class Solution {
public:
    int helper(vector<int>& nums, int st, int end) { //house robber 1 - logic
        int n = nums.size();

        vector<int> dp(n-1);

        int prev1 = nums[st];
        int prev2 = max(nums[st] , nums[st+1]);
        int result = prev2;

        for(int i=st+2, j=2; i<=end; i++, j++) {
            result = max(prev2, prev1 + nums[i]);

            prev1 = prev2;
            prev2 = result;
        }

        return result;
    }

    int rob(vector<int>& nums) {
        int n = nums.size();
        if(n == 1) return nums[0];
        if(n == 2) return max(nums[0], nums[1]);
        
        return max(helper(nums, 0, n-2), helper(nums, 1, n-1));
    }
};


// house robber

class Solution {
public:
    int rob(vector<int>& nums) { // O(n)
        int n = nums.size();

        if(n == 1) return nums[0];

        int prev1 = nums[0];
        int prev2 = max(nums[0], nums[1]);
        int result = prev2;

        for(int i=2; i<n; i++) {
            result = max(prev1 + nums[i], prev2);
            prev1 = prev2;
            prev2 = result;
        }

        return result;
    }
};


// Climing Stairs DP


class Solution {
public:
    int climbStairs(int n) { //tabulation db
        if(n == 1 || n == 2) return n;

        int prev2 = 1; // n-2
        int prev1 = 2; // n-1

        int result = prev1;

        for(int i=3; i<=n; i++) {
            result = prev1 + prev2;
            prev2 = prev1;
            prev1 = result;
        }

        return result;
    }
};

// min cost to climbing stairs

class Solution { // TC = O(n)  SC = (n)
public:
    int minCostClimbingStairs(vector<int>& cost) {
        int n = cost.size();

        vector<int> dp(n+1);

        dp[0] = 0;
        dp[1] = 0;

        for(int i=2; i<=n; i++) {
            dp[i] = min(dp[i-1] + cost[i-1] , dp[i-2] + cost[i-2]);
        }

        return dp[n];
    }
};


// min cost to climbing stairs (no vector use we optimise space complexity)

class Solution { // TC = O(n)  SC = (1)
public:
    int minCostClimbingStairs(vector<int>& cost) {
        int n = cost.size();

        int prev1 = 0;
        int prev2 = 0;
        int result = prev2;

        for(int i=2; i<=n; i++) {
            result = min(prev2 + cost[i-1] , prev1+ cost[i-2]);

            prev1 = prev2;
            prev2 = result;
        }

        return result;
    }
};


// find if path exixts in graph


class Solution {
public:
    bool dfs(vector<vector<int>>& adj, vector<bool>& vis, int src, int dest) {

        vis[src] = true;

        // Base case
        if(src == dest) {
            return true;
        }

        // Visit neighbours
        for(auto v : adj[src]) {
            if(!vis[v]) {

                if(dfs(adj, vis, v, dest)) {
                    return true;
                }
            }
        }

        return false;
    }

    bool validPath(int n, vector<vector<int>>& edges, int source, int destination) {

        // Create adjacency list
        vector<vector<int>> adj(n);

        for(auto edge : edges) {
            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<bool> vis(n, false);

        return dfs(adj, vis, source, destination);
    }
};


// two sum

class Solution {
public:
    vector<int> twoSum(vector<int>& arr, int target) {
        unordered_map<int, int> m;
        vector<int> ans;

        for(int i=0; i<arr.size(); i++) {
            int first = arr[i];
            int sec = target - first;

            if(m.find(sec) != m.end()) {
                ans.push_back(i);
                ans.push_back(m[sec]);
                break;
            }

            m[first] = i;
        }
        return ans;
    }
};


//linked list cycle II


// class Solution {
// public:
//     ListNode *detectCycle(ListNode *head) {
//         ListNode* slow = head;
//         ListNode* fast = head;
//         bool isCycle = false;

//         while(fast != NULL && fast->next != NULL) {
//             slow = slow->next;
//             fast = fast->next->next;

//             if(slow == fast) {
//                 isCycle = true;
//                 break;
//             }
//         }

//         if(!isCycle) {
//             return NULL;
//         }

//         slow = head;
//         while(slow != fast) {
//             slow = slow->next;
//             fast = fast->next;
//         }

//         return slow;
//     }
// };


// nTh Tribonacci number

class Solution {
public:
    int tribonacci(int n) {
        if(n == 0 || n == 1) return n;
        if(n == 2) return 1;

        vector<int> dp(n+1);
        dp[0] = 0;
        dp[1] = 1;
        dp[2] = 1;

        for(int i=3; i<=n; i++) {
            dp[i] = dp[i-1] + dp[i-2] + dp[i-3];
        }

        return dp[n];
    }
};

class Solution {
public:
    int tribonacci(int n) {
        if(n == 0 || n == 1) return n;
        if(n == 2) return 1;

        int prev1 = 0;
        int prev2 = 1;
        int prev3 = 1;
        int result = prev3;

        for(int i=3; i<=n; i++) {
            result = prev3 + prev2 + prev1;

            prev1 = prev2;
            prev2 = prev3;
            prev3 = result;
        }

        return result;
    }
};


// fibonacci number by dp

class Solution {
public:
    int fib(int n) {
        if(n == 0 || n == 1) {
            return n;
        }

        vector<int> dp(n+1);
        dp[0] = 0;
        dp[1] = 1;

        for(int i=2; i<=n; i++) {
            dp[i] = dp[i-1] + dp[i-2];
        }

        return dp[n];
    }
};

class Solution {
public:
    int fib(int n) {
        if(n == 0 || n == 1) {
            return n;
        }
        
        int prev1 = 0;
        int prev2 = 1;
        int result = prev2;

        for(int i=2; i<=n; i++) {
            result = prev2 + prev1;

            prev1 = prev2;
            prev2 = result;
        }

        return result;
    }
};

// Get maximum in generated array


class Solution {
public:
    int getMaximumGenerated(int n) {

        if(n == 0) return 0;

        vector<int> nums(n + 1, 0);

        nums[0] = 0;
        nums[1] = 1;

        int maxx = 1;

        for(int i = 2; i <= n; i++) {

            if(i % 2 == 0) {
                nums[i] = nums[i / 2];
            }
            else {
                nums[i] = nums[i / 2] + nums[i / 2 + 1];
            }

            maxx = max(maxx, nums[i]);
        }

        return maxx;
    }
};


// Maximum 69 Number

class Solution {
public:
    int maximum69Number(int num) {
        vector<int> arr;

        while(num != 0) {
            int dig = num % 10;
            arr.push_back(dig);
            num = num / 10;
        }

        for(int i = arr.size()-1; i >= 0; i--) {
            if(arr[i] == 6) {
                arr[i] = 9;
                break;
            }
        }

        int num1 = 0;

        for(int i = arr.size()-1; i >= 0; i--) {
            num1 = num1 * 10 + arr[i];
        }

        return num1;
    }
};



// Ugly Number


class Solution {
public:
    bool isUgly(int n) {

        if(n <= 0) return false;

        while(n % 2 == 0) {
            n = n / 2;
        }

        while(n % 3 == 0) {
            n = n / 3;
        }

        while(n % 5 == 0) {
            n = n / 5;
        }

        return n == 1;
    }
};


// Single Number

class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int ans =0;
        for(int val : nums){
            ans = ans^val;
        }
        return ans;
        
    }
};


// Find the duplicate number

class Solution {
public:
    int findDuplicate(vector<int>& arr) {
        int slow = arr[0], fast = arr[0];

        do {
            slow = arr[slow]; //+1
            fast = arr[arr[fast]]; //+2
        } while(slow != fast);

        slow = arr[0];

        while(slow != fast) {
            slow = arr[slow]; //+1
            fast = arr[fast]; //+1
        }

        return slow;
    }
};


// Relative sort array

class Solution {
public:
    vector<int> relativeSortArray(vector<int>& arr1, vector<int>& arr2) {
        map<int, int> m;
        vector<int> ans;

        // Step 1: Store frequency of arr1
        for(int i=0; i<arr1.size(); i++) {
            m[arr1[i]]++;
        }

        // Step 2: Arrange elements according to arr2
        for(int i=0; i<arr2.size(); i++) {
            int num = arr2[i];

            while(m[num] > 0) {
                ans.push_back(arr2[i]);
                m[num]--;
            }
        }

        // Step 3: Add remaining elements in ascending order
        for(auto it : m) {
            while(it.second > 0) {
                ans.push_back(it.first);
                it.second--;
            }
        }

        return ans;
    }
};


// Relative Ranks

class Solution {
public:
    vector<string> findRelativeRanks(vector<int>& score) {
        int n = score.size();
        vector<pair<int, int>> arr;
        for(int i=0; i<n; i++) {
            arr.push_back({score[i], i});
        }

        sort(arr.rbegin(), arr.rend());
        vector<string> ans(n);
    
        for(int i=0; i<n; i++) {
            int idx = arr[i].second;

            if(i == 0) {
                ans[idx] = "Gold Medal";
            } else if(i == 1) {
                ans[idx] = "Silver Medal";
            } else if(i == 2) {
                ans[idx] = "Bronze Medal";
            } else {
                ans[idx] = to_string(i+1);
            }
        }

        return ans;
    }
};


// contains duplicate ||

// brute force approach

class Solution {
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        int n = nums.size();

        for(int i=0; i<n; i++) {
            for(int j=i+1; j<n; j++) {
                if(nums[i] == nums[j] && abs(i-j) <= k) {
                    return true;
                }
            }
        }

        return false;
    }
};

// by hashmap

class Solution {
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        int n = nums.size();
        unordered_map<int,int> m;

        for(int i=0; i<n; i++) {
            if(m.find(nums[i]) == m.end()) {
                m[nums[i]] = i;
            } else {
                if(abs(i-m[nums[i]]) <= k) {
                    return true;
                }
                m[nums[i]] = i;
            }
        }

        return false;
    }
};


// contains duplicate shorter way

class Solution {
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        unordered_map<int,int> m;

        for(int i = 0; i < nums.size(); i++) {

            if(m.find(nums[i]) != m.end()) {
                if(i - m[nums[i]] <= k) {
                    return true;
                }
            }

            m[nums[i]] = i;
        }

        return false;
    }
};



// Find the Difference 


class Solution {
public:
    char findTheDifference(string s, string t) {
        int freq[26] = {0};

        for(int i = 0; i < s.size(); i++) {
            freq[s[i] - 'a']++;
        }

        for(int i = 0; i < t.size(); i++) {
            freq[t[i] - 'a']--;
        }

        for(int i = 0; i < 26; i++) {
            if(freq[i] < 0) {
                return 'a' + i;
            }
        }

        return ' ';
    }
};



//valid word



class Solution {
public:
    bool isValid(string word) {

        if(word.size() < 3) return false;

        for(int i = 0; i < word.size(); i++) {
            if(!((tolower(word[i]) >= 'a' && tolower(word[i]) <= 'z') ||
                 (word[i] >= '0' && word[i] <= '9'))) {
                return false;
            }
        }

        int count1 = 0;
        int count2 = 0;

        for(int i = 0; i < word.size(); i++) {

            char ch = tolower(word[i]);

            if(ch == 'a' || ch == 'e' || ch == 'i' ||
               ch == 'o' || ch == 'u') {
                count1++;
            }
            else if(ch >= 'a' && ch <= 'z') {
                count2++;
            }
        }

        if(count1 < 1 || count2 < 1) {
            return false;
        }

        return true;
    }
};


// leetcode Delete and Earn


class Solution {
public:
    int deleteAndEarn(vector<int>& nums) {
        int maxi = *max_element(nums.begin(), nums.end());

        vector<int> points(maxi + 1, 0);

        for(int num : nums) {
            points[num] += num;
        }

        vector<int> dp(maxi + 1, 0);

        dp[0] = points[0];

        if(maxi >= 1) {
            dp[1] = max(points[0], points[1]);
        }

        for(int i = 2; i <= maxi; i++) {
            dp[i] = max(dp[i-1], points[i] + dp[i-2]);
        }

        return dp[maxi];
    }
};


// by optimisation


class Solution {
public:
    int deleteAndEarn(vector<int>& nums) {
        int maxi = *max_element(nums.begin(), nums.end());

        vector<int> points(maxi + 1, 0);

        for(int num : nums) {
            points[num] += num;
        }

        if(maxi == 0) return points[0];

        int prev1 = points[0];
        int prev2 = max(points[0], points[1]);

        int result = prev2;

        for(int i = 2; i <= maxi; i++) {
            result = max(prev2, points[i] + prev1);

            prev1 = prev2;
            prev2 = result;
        }

        return result;
    }
};

//gfg fractional knapsack

class Solution {
  public:
    double fractionalKnapsack(vector<int>& val, vector<int>& wt, int capacity) {
        // code here
        int n = val.size();

        vector<pair<double, int>> items;

        for(int i = 0; i < n; i++) {
            double ratio = (double)val[i] / wt[i];
            items.push_back({ratio, i});
        }
        
        sort(items.rbegin(), items.rend()); 
        
        double ans = 0.0;
        
        for(int i=0; i<val.size(); i++) {
            int idx = items[i].second;
            
            if(wt[idx] <= capacity) {
                ans += val[idx];
                capacity -= wt[idx];
            } else {
                ans += (items[i].first * capacity);
                capacity = 0;
                break;
            }
        }
        
        return ans;
    }
};


//gfg frog jump

class Solution {
  public:
    int minCost(vector<int>& height) {
        // Code here
        int n = height.size();
        if(n == 1) return 0;
        if(n == 2) return abs(height[0] - height[1]);
        
        
        int prev1 = 0;
        int prev2 = abs(height[0] - height[1]);
        int result = prev2;
        
        for(int i=2; i<n; i++) {
            result = min(prev2 + abs(height[i] - height[i-1]), prev1 + abs(height[i] - height[i-2]));
            
            prev1 = prev2;
            prev2 = result;
        }
        
        return result;
    }
};


//leetcode find misssng and repeted values

class Solution {
public:
    vector<int> findMissingAndRepeatedValues(vector<vector<int>>& grid) {
        vector<int> ans;
        unordered_set<int> s;
        int n = grid.size();
        int a, b;

        int expSum = 0, actualSum = 0;

        for(int i=0; i<n; i++) {
            for(int j=0; j<n; j++) {
                actualSum += grid[i][j];

                if(s.find(grid[i][j]) != s.end()) {
                    a = grid[i][j];
                    ans.push_back(a);
                }
                s.insert(grid[i][j]);
            }
        }

        expSum = (n*n) * (n*n + 1)/2;
        b = expSum + a - actualSum;
        ans.push_back(b);

        return ans;
    }
};

//power of two

class Solution {
public:
    bool isPowerOfTwo(int n) {
        if(n <= 0) return false;

        return (n & (n - 1)) == 0;
    }
};

//power of 3

class Solution {
public:
    bool isPowerOfThree(int n) {
        if(n <= 0) return false;

        while(n > 1) {
            if(n%3 != 0) {
                return false;
            }
            n = n/3;
        }

        return true;;
    }
};

//power of 4

class Solution {
public:
    bool isPowerOfFour(int n) {
        if(n <=0 ) return false;

        return (n & (n - 1)) == 0 && (n % 3 == 1);
    }
};


// Leetcode 62 Unique Paths

class Solution {
public:
    int uniquePaths(int m, int n) {
        vector<vector<int>> dp(m, vector<int>(n, 0));

        // Base case 1st coloumn
        for(int i=0; i<m; i++) {
            dp[i][0] = 1;
        }

        // Base case 1st row
        for(int j=0; j<n; j++) {
            dp[0][j] = 1;
        }

        //DP calculation
        for(int i=1; i<m; i++) {
            for(int j=1; j<n; j++) {
                dp[i][j] = dp[i-1][j] + dp[i][j-1];
            }
        }
        
        return dp[m-1][n-1];
    }
};

//two out of three

class Solution {
public:
    vector<int> twoOutOfThree(vector<int>& nums1, vector<int>& nums2, vector<int>& nums3) {

        int a[101] = {0};
        int b[101] = {0};
        int c[101] = {0};

        for(int x : nums1) {
            a[x] = 1;
        }

        for(int x : nums2) {
            b[x] = 1;
        }

        for(int x : nums3) {
            c[x] = 1;
        }

        vector<int> ans;

        for(int i = 1; i <= 100; i++) {
            if(a[i] + b[i] + c[i] >= 2) {
                ans.push_back(i);
            }
        }

        return ans;
    }
};



// unique path ||


class Solution {
public:
    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
        int m = obstacleGrid.size();
        int n = obstacleGrid[0].size();

        vector<vector<int>> dp(m, vector<int>(n, 0));

        // Starting cell
        if(obstacleGrid[0][0] == 1) return 0;

        dp[0][0] = 1;

        // First column
        for(int i = 1; i < m; i++) {
            if(obstacleGrid[i][0] == 0) {
                dp[i][0] = dp[i-1][0];
            }
        }

        // First row
        for(int j = 1; j < n; j++) {
            if(obstacleGrid[0][j] == 0) {
                dp[0][j] = dp[0][j-1];
            }
        }

        // Remaining cells
        for(int i = 1; i < m; i++) {
            for(int j = 1; j < n; j++) {

                if(obstacleGrid[i][j] == 1) {
                    dp[i][j] = 0;
                }
                else {
                    dp[i][j] = dp[i-1][j] + dp[i][j-1];
                }
            }
        }

        return dp[m-1][n-1];
    }
};

//Triangle

class Solution {
public:
    int minimumTotal(vector<vector<int>>& triangle) {
        int n = triangle.size();
        vector<vector<int>> dp(n, vector<int> (n, 0));

        // copy last row
        for(int j=0; j<n; j++) {
            dp[n-1][j] = triangle[n-1][j];
        }

        // Bottom-up dp
        for(int i=n-2; i>=0; i--) {
            for(int j=0; j<=i; j++) {
                dp[i][j] = triangle[i][j] + min(dp[i+1][j], dp[i+1][j+1]);
            }
        }

        return dp[0][0];
    }
};

//remove duplicates from sorted list ||

// class Solution {
// public:
//     ListNode* deleteDuplicates(ListNode* head) {
//         ListNode* dummy = new ListNode(0);
//         dummy->next = head;

//         ListNode* prev = dummy;
//         ListNode* curr = head;

//         while(curr != NULL) {
//             if(curr->next != NULL && curr->val == curr->next->val) {
//                 while(curr->next != NULL && curr->val == curr->next->val) {
//                     curr = curr->next;
//                 }
//                 prev->next = curr->next;
//             } else {
//                 prev = prev->next;
//             }

//             curr = curr->next;
//         }

//         return dummy->next;
//     }
// };


// add two numbers

// class Solution {
// public:
//     ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
//         ListNode* temp1 = l1;
//         ListNode* temp2 = l2;

//         ListNode* dummyNode = new ListNode(-1);
//         ListNode* temp = dummyNode;

//         int sum = 0;
//         int carry = 0;

//         while(temp1 != NULL || temp2 != NULL) {
//             sum = carry;

//             if(temp1) sum += temp1->val;
//             if(temp2) sum += temp2->val;

//             ListNode* newNode = new ListNode(sum % 10);
//             carry = sum / 10;

//             temp->next = newNode;
//             temp = temp->next;  // MAIN FIX

//             if(temp1) temp1 = temp1->next;
//             if(temp2) temp2 = temp2->next;
//         }

//         if(carry) {
//             temp->next = new ListNode(carry);
//         }

//         return dummyNode->next;
//     }
// };


//remove duplicates from sorted list
// class Solution {
// public:
//     ListNode* deleteDuplicates(ListNode* head) {
//         ListNode* temp = head;

//         while( temp != NULL && temp->next != NULL) {
//             if(temp->val == temp->next->val) {
//                 temp->next = temp->next->next;
//             } else {
//                 temp=temp->next;
//             }
//         }

//         return head;
//     }
// };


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


// Minimum falling path sum

class Solution {
public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int n = matrix.size();

        vector<vector<int>> dp(n, vector<int>(n, 0));

        for(int j=0; j<n; j++) {
            dp[0][j] = matrix[0][j];
        }

        for(int i=1; i<n; i++) {
            for(int j=0; j<n; j++) {
                int left = INT_MAX;
                if(j-1>=0) {
                    left =  dp[i-1][j-1];
                }

                int right = INT_MAX;
                if(j+1<n) {
                    right =  dp[i-1][j+1];
                }

                int up = dp[i-1][j];

                dp[i][j] = matrix[i][j] + min(left, min(right, up));
            }
        }

        int minn = INT_MAX;

        for(int j=0; j<n; j++) {
            minn = min(minn, dp[n-1][j]);
        }

        return minn;
    }
};


//Palindrome linked list

// class Solution {
// public:
//     bool isPalindrome(ListNode* head) {
//         vector<int> ans1, ans2;

//         if(head == NULL) return true;

//         ListNode* slow = head;
//         ListNode* fast = head;

//         while(fast != NULL && fast->next != NULL) {
//             ans1.push_back(slow->val);

//             slow = slow->next;
//             fast = fast->next->next;
//         }

//         // Skip middle node if odd length
//         if(fast != NULL) {
//             slow = slow->next;
//         }

//         while(slow != NULL) {
//             ans2.push_back(slow->val);
//             slow = slow->next;
//         }

//         reverse(ans2.begin(), ans2.end());

//         return ans1 == ans2;
//     }
// };


//Triangle

class Solution {
public:
    int minimumTotal(vector<vector<int>>& triangle) {
        int n = triangle.size();
        vector<vector<int>> dp(n, vector<int> (n, 0));

        // copy last row
        for(int j=0; j<n; j++) {
            dp[n-1][j] = triangle[n-1][j];
        }

        // Bottom-up dp
        for(int i=n-2; i>=0; i--) {
            for(int j=0; j<=i; j++) {
                dp[i][j] = triangle[i][j] + min(dp[i+1][j], dp[i+1][j+1]);
            }
        }

        return dp[0][0];
    }
};

// flatten a multilevel Doubly linked list 

// class Solution {
// public:
//     Node* flatten(Node* head) {
//         if(head == NULL) {
//             return head;
//         }

//         Node* curr = head;
//         while(curr != NULL) {
//             if(curr->child != NULL) {
//                 // flatten the child nodes
//                 Node* next = curr->next;
//                 curr->next = flatten(curr->child);

//                 curr->next->prev = curr;
//                 curr->child = NULL;

//                 //find tail
//                 while(curr->next != NULL) {
//                     curr = curr->next;
//                 }

//                 //attach tail with next node
//                 if(next != NULL) {
//                     curr->next = next;
//                     next->prev = curr;
//                 }
//             }

//             curr = curr->next;
//         }

//         return head;
//     }
// };


//flatten Binary tree to linked list

// class Solution {
// public:
//     TreeNode* nextRight = NULL; // declare as globally

//     void flatten(TreeNode* root) {
//         if(root == NULL) {
//             return;
//         }

//         flatten(root->right);
//         flatten(root->left);

//         root->left = NULL;
//         root->right = nextRight;
//         nextRight = root;
//     }
// };



// leetcode 221 (Maximal Square)

class Solution {
public:
    int maximalSquare(vector<vector<char>>& matrix) {
        int m = matrix.size();
        int n = matrix[0].size();

        vector<vector<int>> dp(m, vector<int>(n, 0));

        int maxi = 0;

        //first row
        for(int j=0; j<n ;j++) {
            if(matrix[0][j] == '1') {
                dp[0][j] = 1;
            }
            maxi = max(maxi, dp[0][j]);
        }

        //first coloumn
        for(int i=0; i<m ;i++) {
            if(matrix[i][0] == '1') {
                dp[i][0] = 1;
            }
            maxi = max(maxi, dp[i][0]);
        }

        //Remaining matrix
        for(int i=1; i<m; i++) {
            for(int j=1; j<n; j++) {
                if(matrix[i][j] == '1') {
                    dp[i][j] = 1 + min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]});

                    maxi = max(maxi, dp[i][j]);
                }
            }
        }

        return maxi*maxi;
    }
};



// convert binary number into linked list integer

// class Solution {
// public:
//     int getDecimalValue(ListNode* head) {
//         int ans = 0;

//         while(head != NULL) {
//             ans = ans*2 + head->val;
//             head = head->next;
//         }

//         return ans;
//     }
// };


// Intersection of two linked list

// class Solution {
// public:
//     ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
//         ListNode* temp1 = headA;
//         ListNode* temp2 = headB;

//         while(temp1 != temp2) {
//             if(temp1 == NULL) {
//                 temp1 = headB;
//             } else {
//                 temp1 = temp1->next;
//             }

//             if(temp2 == NULL) {
//                 temp2 = headA;
//             } else {
//                 temp2 = temp2->next;
//             }
//         }

//         return temp1;
//     }
// };


// Partition equal subset sum

class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int sum = 0;

        for(int num : nums) {
            sum += num;
        }

        if(sum % 2 != 0) {
            return false;
        }

        int target = sum / 2;

        vector<int> dp(target + 1, false);

        dp[0] = true;

        for(int num : nums) {
            for(int j = target; j >= num; j--) {
                dp[j] = dp[j] || dp[j-num];
            }
        }

        return dp[target];
    }
};


// merge two sorted lists

// class Solution {
// public:
//     ListNode* mergeTwoLists(ListNode* head1, ListNode* head2) {
//         if(head1 == NULL || head2 == NULL) {
//             return head1 == NULL ? head2 : head1;
//         }

//         //case1
//         if(head1->val <= head2->val){
//             head1->next = mergeTwoLists(head1->next, head2);
//             return head1;
//         } else{ //case2
//             head2->next = mergeTwoLists(head1, head2->next);
//             return head2;
//         }
//     }
// };


// leetcode 19

// class Solution {
// public:
//     ListNode* removeNthFromEnd(ListNode* head, int n) {
//         ListNode* temp = head;
//         int size = 0;

//         // Calculate length
//         while(temp != NULL) {
//             size++;
//             temp=temp->next;
//         }

//         int val1 = size - n;
        
//         // If head needs to be deleted
//         if(val1 == 0) {
//             return head->next;
//         }

//         temp = head;
//         // Reach previous node
//         for(int i=1; i<val1; i++) {
//             temp=temp->next;
//         }

//         // Delete node
//         ListNode* del = temp->next;
//         temp->next = temp->next->next;
//         delete del;

//         return head;
//     }
// };

// remove duplicates

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
// class Solution {
// public:
//     ListNode* deleteDuplicates(ListNode* head) {
//         ListNode* dummy = new ListNode(0);
//         dummy->next = head;

//         ListNode* prev = dummy;
//         ListNode* curr = head;

//         while(curr != NULL) {
//             if(curr->next != NULL && curr->val == curr->next->val) {
//                 while(curr->next != NULL && curr->val == curr->next->val) {
//                     curr = curr->next;
//                 }
//                 prev->next = curr->next;
//             } else {
//                 prev = prev->next;
//             }

//             curr = curr->next;
//         }

//         return dummy->next;
//     }
// };


// coin change

class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        vector<int> dp(amount + 1, amount + 1);

        dp[0] = 0;

        for(int i=1; i<=amount; i++) {
            for(int coin : coins) {
                if(i >= coin) {
                    dp[i] = min(dp[i], 1 + dp[i-coin]);
                }
            }
        }

        return dp[amount] > amount ? -1 : dp[amount];
    }
};


// recursion case for upper 

// class Solution {
// public:
//     int solve(vector<int>& coins, int amount) {
//         //base case
//         if(amount == 0) {
//             return 0;
//         }

//         if(amount < 0) {
//             //invalid amount wala case
//             return INT_MAX;
//         }

//         int minn = INT_MAX;

//         // i will trying each and every possible combination to find min coins count

//         for(int coin : coins) {
//             int recursionAns = solve(coins, amount - coins);

//             if(recursionAns != INT_MAX) {
//                 int totalCoinsUsed = recursionAns + 1;
//                 minn = min(minn, totalCoinsUsed);
//             }
//         }  

//         return minn;
//     }
//     int coinChange(vector<int>& coins, int amount) {
//         // By Recursion
//         int ans = solve(coins, amount);
        
//         if(ans == INT_MAX) {
//             return -1;
//         } else {
//             return ans;
//         }
//     }
// };


// memoization dp (coin change

class Solution {
public:
    int solve(vector<int>& coins, int amount, vector<int> &dp) {   // memoization
        //base case
        if(amount == 0) {
            return 0;
        }

        if(dp[amount] != -1) {
            return dp[amount];
        }

        int ans = INT_MAX;

        for(int coin : coins) {
            if(amount >= coin) {
                int sub = solve(coins, amount - coin, dp);

                if(sub != INT_MAX) {
                    ans = min(ans, sub + 1);
                }
            }
        }  

        return dp[amount] = ans;;
    }
    int coinChange(vector<int>& coins, int amount) {
        // By Recursion
        vector<int> dp(amount + 1, -1);
        int ans = solve(coins, amount, dp);
        
        return ans == INT_MAX ? -1 : ans;
    }
};


// permutations

class Solution {
public:
    void getPerms(vector<int>& nums, int idx, vector<vector<int>> &ans) {

        if(idx == nums.size()) {
            ans.push_back({nums});
            return;
        }

        for(int i=idx; i<nums.size(); i++) {

            swap(nums[idx], nums[i]); //idx place => ith element choice
            getPerms(nums, idx+1, ans);

            swap(nums[idx], nums[i]); //backtracking
        }
    }

    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> ans;
        getPerms(nums, 0, ans);
        return ans;
    }
};


//coin change two by recursion

// class Solution {
// public:
//     int solve(int i, int amount, vector<int> &coins) {
//         if(amount == 0) {
//             return 1;
//         }

//         if(i == n) {
//             return 0;
//         }

//         if(coins[idx] > amount) {
//             return solve(i+1, amount, coins);
//         }

//         int take = solve(i, amount-coin, coins);

//         int skip = solve(i+1, amount, coins);

//         return take + skip;
//     }

//     int change(int amount, vector<int>& coins) { //memoization
//         int n = coins.size();

//         int ans = solve(0, amount, coins);

//         return ans;
//     }
// };


// memoization

// class Solution {
// public:
//     int solve(int i, int amount, vector<int> &coins, vector<vector<int>> &dp) {
//         int n = coins.size();

//         if(amount == 0) {
//             return 1;
//         }

//         if(i == n) {
//             return 0;
//         }

//         if(dp[i][amount] != -1) {
//             return dp[i][amount];
//         }

//         if(coins[i] > amount) {
//             return dp[i][amount] = solve(i+1, amount, coins, dp);
//         }

//         int take = solve(i, amount-coins[i], coins, dp);

//         int skip = solve(i+1, amount, coins, dp);

//         return dp[i][amount] = take + skip;
//     }

//     int change(int amount, vector<int>& coins) { //memoization
//         int n = coins.size();
//         vector<vector<int>> dp(n+1, vector<int>(amount+1, -1));

//         return solve(0, amount, coins, dp);
//     }
// };


// tabulation  approach

class Solution {
public:
    int change(int amount, vector<int>& coins) { //memoization
        int n = coins.size();
        vector<vector<int>> dp(n+1, vector<int>(amount+1, 0));

        for(int i=0; i<=n; i++) {
            dp[i][0] = 1;
        }

        for(int i=n-1; i>=0; i--) {
            for(int j=0; j<=amount; j++) {
                long long skip = dp[i+1][j];
                long long take = 0;

                if(j >= coins[i]) {
                    take = dp[i][j - coins[i]];
                }

                dp[i][j] = take + skip;
            }
        }

        return dp[0][amount];
    }
};


// last stone weight II


class Solution {
public:

    int solve(int i, int target, vector<int>& stones,
              vector<vector<int>>& dp) {

        if(i == stones.size()) {
            return 0;
        }

        if(dp[i][target] != -1) {
            return dp[i][target];
        }

        // Not take
        int notTake = solve(i+1, target, stones, dp);

        // Take
        int take = 0;

        if(stones[i] <= target) {
            take = stones[i] +
                   solve(i+1, target-stones[i], stones, dp);
        }

        return dp[i][target] = max(take, notTake);
    }

    int lastStoneWeightII(vector<int>& stones) {

        int sum = 0;

        for(int x : stones) {
            sum += x;
        }

        int target = sum / 2;

        vector<vector<int>> dp(
            stones.size(),
            vector<int>(target+1, -1)
        );

        int s1 = solve(0, target, stones, dp);

        return sum - 2*s1;
    }
};


//product of array except self

class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();
        vector<int> ans(n, 1);

        // prefix
        for(int i=1; i<n; i++){
            ans[i] = ans[i-1] * nums[i-1];
        }

        int suffix = 1;
        //suffix
        for(int i=n-2; i>=0; i--){
            suffix *= nums[i+1]; // ith suffix
            ans[i] *= suffix;
        }

        return ans;
    }
};


//get maximum in genearted array


class Solution {
public:
    int getMaximumGenerated(int n) {

        if(n == 0) return 0;

        vector<int> nums(n + 1, 0);

        nums[0] = 0;
        nums[1] = 1;

        int maxx = 1;

        for(int i = 2; i <= n; i++) {

            if(i % 2 == 0) {
                nums[i] = nums[i / 2];
            }
            else {
                nums[i] = nums[i / 2] + nums[i / 2 + 1];
            }

            maxx = max(maxx, nums[i]);
        }

        return maxx;
    }
};



//  string dp problems

// 1 Longest common subsequence
// 2 delete operation for two strings 
// 3 edit distance
// 4 distinct subsequence


// 1st LCS (brute force by dp)

class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int m = text1.size();
        int n = text2.size();

        vector<vector<int>> dp(m+1, vector<int> (n+1, 0));

        for(int i=1; i<=m; i++) {
            for(int j=1; j<=n; j++) {
                if(text1[i-1] == text2[j-1]) {
                    dp[i][j] = dp[i-1][j-1] + 1;
                } else {
                    dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
                }
            }
        }

        return dp[m][n];
    }
};

// space optimization

class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int m = text1.size();
        int n = text2.size();

        vector<int> prev(n+1, 0);
        vector<int> curr(n+1, 0);

        for(int i=1; i<=m; i++) {
            for(int j=1; j<=n; j++) {
                if(text1[i-1] == text2[j-1]) {
                    curr[j] = prev[j-1] + 1;
                } else {
                    curr[j] = max(prev[j], curr[j-1]);
                }
            }

            prev = curr;
        }

        return prev[n];
    }
};

//memoization

class Solution {
public:
    int solve(string &s1, string &s2, int i, int j, vector<vector<int>> &dp) {  // memoization
        if(i >= s1.length() || j >= s2.length()) {
            return 0;
        }

        if(dp[i][j] != -1) {
            return dp[i][j];
        }

        if(s1[i] == s2[j]) {
            return dp[i][j] = 1 + solve(s1, s2, i+1, j+1, dp);
        } else {
            return dp[i][j] = max(solve(s1, s2, i+1, j, dp), solve(s1, s2, i, j+1, dp));
        }
    }

    int longestCommonSubsequence(string text1, string text2) {
        int m = text1.size();
        int n = text2.size();

        vector<vector<int>> dp(m, vector<int> (n, -1));

        return solve(text1, text2, 0, 0, dp);
    }
};



// Edit Distance

class Solution { // recursion
public:
    int m, n;
    int solve(int i, int j, string &s1, string &s2) {
        if(i == m) {
            return n - j; // insert
        }

        if(j == n) {
            return m - i; //deletion
        }

        if(s1[i] == s2[j]) {
            return solve(i+1, j+1, s1, s2);
        } else {
            int insert = 1 + solve(i, j+1, s1, s2);
            int deletion = 1 + solve(i+1, j, s1, s2);
            int replace = 1 + solve(i+1, j+1, s1, s2);

            return min({insert, deletion, replace});
        }
    }

    int minDistance(string word1, string word2) {
        m = word1.size();
        n = word2.size();

        return solve(0, 0, word1, word2);
    }
};

// memoization  

class Solution {
public:
    int m, n;
    int solve(int i, int j, string &s1, string &s2, vector<vector<int>> &dp) { // memoization
        if(i == m) {
            return n - j; // insert
        }

        if(j == n) {
            return m - i; //deletion
        }

        if(dp[i][j] != -1) {
            return dp[i][j];
        }

        if(s1[i] == s2[j]) {
            return dp[i][j] = solve(i+1, j+1, s1, s2, dp);
        } else {
            int insert = 1 + solve(i, j+1, s1, s2, dp);
            int deletion = 1 + solve(i+1, j, s1, s2, dp);
            int replace = 1 + solve(i+1, j+1, s1, s2, dp);

            return dp[i][j] =  min({insert, deletion, replace});
        }
    }

    int minDistance(string word1, string word2) {
        m = word1.size();
        n = word2.size();

        vector<vector<int>> dp(m+1, vector<int> (n+1, -1));

        return solve(0, 0, word1, word2, dp);
    }
};


// tabulation

class Solution {
public:
    int minDistance(string word1, string word2) { // tabulation
        int m = word1.size();
        int n = word2.size();

        vector<vector<int>> dp(m+1, vector<int> (n+1, 0));

        // Base cases
        for(int i = 0; i <= m; i++) {
            dp[i][0] = i;
        }

        for(int j = 0; j <= n; j++) {
            dp[0][j] = j;
        }

        for(int i=1; i<=m; i++) {
            for(int j=1; j<=n; j++) {
                if(word1[i-1] == word2[j-1]) {
                    dp[i][j] = dp[i-1][j-1];
                } else {
                    dp[i][j] = 1 + min({dp[i][j-1], dp[i-1][j], dp[i-1][j-1]});
                }
            }
        }

        return dp[m][n];
    }
};

// LIS

class Solution {
public:
    int lengthOfLIS(vector<int>& nums) { // tabulation (bottom-up)
        int n = nums.size();

        vector<int> dp(n, 1);

        //dp[i] = LIS endin at ith index

        int maxLIS = 1;
        for(int i=0; i<n; i++) {
            for(int j=0; j<i; j++) {
                if(nums[j] < nums[i]) {
                    dp[i] = max(dp[i], dp[j] + 1);
                    maxLIS = max(maxLIS, dp[i]);
                }
            }
        }

        return maxLIS;
    }
};

// memoization

class Solution {
public:
    int n;
    int dp[2501][2501];
    int solve(int i, int P, vector<int>& nums) { // P-> prev idx   memoization
        if(i >= n) {
            return 0;
        }

        if(P != -1 && dp[i][P] != -1) {
            return dp[i][P];
        }

        //take
        int take = 0;
        if(P == -1 || nums[P] < nums[i]) {
            take = 1 + solve(i+1, i, nums);
        }

        //skip
        int skip = solve(i+1, P, nums);

        if(P != -1) {
            dp[i][P] = max(take, skip);
        }

        return  max(take, skip);
    }

    // int lengthOfLIS(vector<int>& nums) {
    //     n = nums.size();

    //     memset(dp, -1, sizeof(dp));

    //     return solve(0, -1, nums);
    // }
};


// maximum length of pair chain

class Solution {
public:
    int n;
    int dp[1001][1001];
    int solve(int i, int P, vector<vector<int>>& nums) { // P-> prev idx   memoization
        if(i >= n) {
            return 0;
        }

        if(P != -1 && dp[i][P] != -1) {
            return dp[i][P];
        }

        //take
        int take = 0;
        if(P == -1 || nums[P][1] < nums[i][0]) {
            take = 1 + solve(i+1, i, nums);
        }

        //skip
        int skip = solve(i+1, P, nums);

        if(P != -1) {
            dp[i][P] = max(take, skip);
        }

        return  max(take, skip);
    }

    // int findLongestChain(vector<vector<int>>& pairs) {
    //     n = pairs.size();

    //     memset(dp, -1, sizeof(dp));
    //     sort(pairs.begin(), pairs.end()); //You can select pairs in any order.

    //     return solve(0, -1, pairs);
    // }
};


// tabulation

class Solution {
public:
    int findLongestChain(vector<vector<int>>& pairs) { //tabulation
        int n = pairs.size();
        sort(pairs.begin(), pairs.end());

        vector<int> dp(n, 1);

        //dp[i] = LIS endin at ith index

        int maxLIS = 1;
        for(int i=0; i<n; i++) {
            for(int j=0; j<i; j++) {
                if(pairs[j][1] < pairs[i][0]) {
                    dp[i] = max(dp[i], dp[j] + 1);
                    maxLIS = max(maxLIS, dp[i]);
                }
            }
        }

        return maxLIS;
    }
};


// leetcode 1911

class Solution {
public:
    typedef long long ll;
    int n;
    long long dp[100001][2];
    ll solve(int idx, vector<int>& nums, bool flag) {
        if(idx >= n) {
            return 0;
        }

        if(dp[idx][flag] != -1) {
            return dp[idx][flag];
        }

        ll skip = solve(idx + 1, nums, flag);

        ll val = nums[idx];
        if(flag == false) {
            val = -val;
        }

        ll take =  solve(idx + 1, nums, !flag) + val;

        return dp[idx][flag] = max(skip, take);
    }

    // long long maxAlternatingSum(vector<int>& nums) {
    //     n = nums.size();
    //     memset(dp, -1, sizeof(dp));

    //     return solve(0, nums, true); // = = even index; true : +
    // }
};


class Solution {
public:
    long long maxAlternatingSum(vector<int>& nums) { //tabulation
        int n = nums.size();

        vector<vector<long>> dp(n+1, vector<long> (2, 0)); // even : 0, odd : 1

        for(int i=1; i<=n; i++) {
            //Even
            dp[i][0] = max(dp[i-1][1] - nums[i-1], dp[i-1][0]);

            //odd
            dp[i][1] = max(dp[i-1][0] + nums[i-1], dp[i-1][1]);
        }   

        return max(dp[n][0], dp[n][1]);
    }
};


// leetcode 2926 maximum balanced subsequence sum

class Solution {
public:
    unordered_map<string, long long> mp;

    long long solve(int prev, int i, vector<int>& nums) {
        if(i >= nums.size()) {
            return 0; //no elements sum = 0
        }

        string key = to_string(prev) + "_" + to_string(i);
        if(mp.find(key) != mp.end()) {
            return mp[key];
        }

        long long taken = INT_MIN;
        long long not_taken = INT_MIN;

        if(prev == -1 ||  nums[i] - i >= nums[prev] - prev) {
            taken = nums[i] + solve(i, i+1, nums);
        }

        not_taken = solve(prev, i+1, nums);

        return mp[key] = max<long long>(taken, not_taken);
    }

    long long maxBalancedSubsequenceSum(vector<int>& nums) {
        int maxEl = *max_element(begin(nums), end(nums));

        if(maxEl <= 0) {
            return maxEl;
        }

        return solve(-1, 0, nums);
    }
};


// Bottom up

class Solution {
public:
    long long maxBalancedSubsequenceSum(vector<int>& nums) {
        int n = nums.size();

        int maxEl = *max_element(begin(nums), end(nums));

        if(maxEl <= 0) {
            return maxEl;
        }

        vector<long long> dp(n);
        //t[i] = maximum maBalanedSusequenceSum till index i

        for(int i=0; i<n; i++) {
            dp[i] = nums[i];
        }

        long long maxSum = INT_MIN;

        for(int i=0; i<n; i++) {
            for(int j=0; j<i; j++) {
                
                if(nums[i] - i >= nums[j] - j) {
                    dp[i] = max<long long>(dp[i], dp[j] + nums[i]);

                    maxSum = max(maxSum, dp[i]);
                }
            }
        }

        return maxSum > maxEl ? maxSum : maxEl;
    }
};


// leetcode 368 largest divisible subset

class Solution {
public:
    void solve(int idx, vector<int>& nums, vector<int>& result, vector<int>& temp, int prev) {
        if(idx >= nums.size()) {
            if(temp.size() > result.size()) {
                result = temp;
            }

            return;
        }

        //Take option 
        if(prev == -1 || nums[idx] % prev == 0) {
            temp.push_back(nums[idx]); // take
            solve(idx+1, nums, result, temp, nums[idx]);
            temp.pop_back(); // not take
        }

        solve(idx+1, nums, result, temp, prev);
    }

    vector<int> largestDivisibleSubset(vector<int>& nums) {
        sort(begin(nums), end(nums));

        vector<int> result;
        vector<int> temp;

        int prev = -1;
        solve(0, nums, result, temp, prev);

        return result;
    }
};


// shortest common supersequence using LCS


class Solution {
public:
    int minSuperSeq(string &s1, string &s2) { // tabulation

        int m = s1.size();
        int n = s2.size();
        
        vector<vector<int>> dp(m+1, vector<int> (n+1, 0));
        
        //t[i][j] = lcs of string s1 and s2 length  i and j  res
        //using lcs
        
        for(int i=0; i<=m; i++) {
            for(int j=0; j<=n; j++) {
                if(i == 0 || j == 0) {
                    dp[i][j] = 0;
                } else if(s1[i-1] == s2[j-1]) {
                    dp[i][j] = 1 + dp[i-1][j-1];
                } else {
                    dp[i][j] = max(dp[i-1][j], 
                                       dp[i][j-1]);
                }
            }
        }
        
        int LCS = dp[m][n];
        
        int extra_letters_s1 = m - LCS;
        int extra_letters_s2 = n- LCS;
        
        
        return LCS + extra_letters_s1 + extra_letters_s2;
    }
};


//tabulation


class Solution {
public:
    int minSuperSeq(string &s1, string &s2) { // tabulation

        int m = s1.size();
        int n = s2.size();
        
        vector<vector<int>> dp(m+1, vector<int> (n+1, 0));
        
        //t[i][j] = scs of string s1 and s2 length  i and j  res
        
        for(int i=0; i<=m; i++) {
            for(int j=0; j<=n; j++) {
                if(i == 0 || j == 0) {
                    dp[i][j] = i + j;
                } else if(s1[i-1] == s2[j-1]) {
                    dp[i][j] = 1 + dp[i-1][j-1];
                } else {
                    dp[i][j] = 1 + min(dp[i-1][j], 
                                       dp[i][j-1]);
                }
            }
        }
        
        return dp[m][n];
    }
};

// memeo


class Solution {
public:
    int dp[501][501];
    int solve(string &s1, string &s2, int m, int n) {

        if(m == 0 || n == 0) {
            return m + n;
        }
        
        if(dp[m][n] != -1) {
            return dp[m][n];
        }

        if(s1[m-1] == s2[n-1]) {
            return dp[m][n] = 1 + solve(s1, s2, m-1, n-1);
        }
        else {
            return dp[m][n] = 1 + min(solve(s1, s2, m-1, n),
                           solve(s1, s2, m, n-1));
        }
    }

    // int minSuperSeq(string &s1, string &s2) {

    //     int m = s1.size();
    //     int n = s2.size();
        
    //     memset(dp, -1, sizeof(dp));

    //     return solve(s1, s2, m, n);
    // }
};


//leetcode 1312

class Solution {
public:
    int t[501][501]; // memoization
    int solve(string &s, int i, int j) {
        if(i >= j) {
            return 0;
        }

        if(t[i][j] != -1) {
            return t[i][j];
        }

        if(s[i] == s[j]) {
            return t[i][j] = solve(s, i+1, j-1);
        } else {
            return t[i][j] = 1 + min(solve(s, i, j-1), solve(s, i+1, j));
        }
    }
    // int minInsertions(string s) {
    //     int n = s.size();

    //     memset(t, -1, sizeof(t));

    //     return solve(s, 0, n-1);
    // }
};


//leetcode 5

class Solution {
public:
    string longestPalindrome(string s) { // SC = O(n*n)  // TC= O(n*n)
        int n = s.size();
        
        vector<vector<bool>> t(n, vector<bool> (n)); // blue print

        int maxL = 0;
        int st_idx = 0;

        for(int i=0; i<n; i++) {
            t[i][i] = true;
            maxL = 1;
        }

        for(int L=2; L <= n; L++) {
            for(int i=0; i < n-L+1; i++) {
                int j = i + L - 1;

                if(s[i] == s[j] && L == 2) {
                    t[i][j] = true; 
                    maxL = 2;
                    st_idx = i;
                } else if(s[i] == s[j] && t[i+1][j-1] == true) {
                    t[i][j] = true;
                    if(j-i+1 > maxL) {
                        maxL = j-i+1;
                        st_idx = i;
                    }
                } else {
                    t[i][j] = false; // not a palindrome
                }
            }
        }

        return s.substr(st_idx, maxL);
    }
};

//memo

class Solution {
public:
    int t[1001][1001];
    bool solve(string &s, int i, int j) { // with memoization
        if(i >= j) {
            return 1;
        }

        if(t[i][j] != -1) { // 1->true  0->false
            return t[i][j];
        }

        if(s[i] == s[j]) {
            return t[i][j] = solve(s, i+1, j-1);
        }
        return t[i][j] = 0;
    }

    string longestPalindrome(string s) {
        int n = s.size();
        // memset(t, -1, sizeof(t));

        int maxLen = INT_MIN;
        int sp = 0;

        for(int i=0; i<n; i++) {
            for(int j=i; j<n; j++) {

                if(solve(s, i, j) == true) {
                    if(j - i + 1 > maxLen) {
                        maxLen = j-i+1;
                        sp = i;
                    }
                }
            }
        }

        return s.substr(sp, maxLen);
    }
};

class Solution {
public:
    bool solve(string &s, int i, int j) {
        if(i >= j) {
            return true;
        }

        if(s[i] == s[j]) {
            return solve(s, i+1, j-1);
        }
        return false;
    }

    string longestPalindrome(string s) {
        int n = s.size();

        int maxLen = INT_MIN;
        int sp = 0;

        for(int i=0; i<n; i++) {
            for(int j=i; j<n; j++) {

                if(solve(s, i, j) == true) {
                    if(j - i + 1 > maxLen) {
                        maxLen = j-i+1;
                        sp = i;
                    }
                }
            }
        }

        return s.substr(sp, maxLen);
    }
};

// leetcode 1312

class Solution {
public:
    int minInsertions(string s) { // by using blueprint   TC = O(n^2)   SC = O(n^2) 
        int n = s.size();

        vector<vector<int>> t(n, vector<int> (n, 0));  // isme hmna phele  hi sari values ko 0 kr liya so length 1 ke liya vo 0 hi hoga alag se loop lgane ki need nhi ha
        //t[i][j] = min insertion to make s[i....j] a palindrome

        //t[0][0], t[1][1]..... t[n-1][n-1] = 0

        for(int L=2; L<=n; L++) {
            for(int i=0; i<n-L+1; i++) {
                int j = i+L-1;

                if(s[i] == s[j]) {
                    t[i][j] = t[i+1][j-1];
                } else {
                    t[i][j] = 1 + min(t[i][j-1], t[i+1][j]);
                }
            }
        }

        return t[0][n-1];
    }
};

//leetcode 132 by recursion

class Solution {
public:
    bool isPalin(string &s, int i, int j) {
        while(i <= j) {
            if(s[i] != s[j]) {
                return false;
            }

            i++;
            j--;
        }

        return true;
    }

    int solve(string &s, int i, int j) {
        if(i >= j) {
            return 0; //0 cuts
        }

        if(isPalin(s, i, j)) {
            return 0; // 0 cuts as its a palindrome
        }

        int cuts = INT_MAX;
        for(int k=i; k<=j-1; k++) {
            int temp = 1 + solve(s, i, k) + solve(s, k+1, j);
            cuts = min(cuts, temp);
        }

        return cuts;
    }

    int minCut(string s) {
        int n = s.size();

        return solve(s, 0, n-1);
    }
};

//by rec + memo
class Solution {
public: // rec + memo
    int t[2001][2001];
    bool isPalin(string &s, int i, int j) {
        while(i <= j) {
            if(s[i] != s[j]) {
                return false;
            }

            i++;
            j--;
        }

        return true;
    }

    int solve(string &s, int i, int j) {
        if(i >= j) {
            return 0; //0 cuts
        }

        if(t[i][j] != -1) {
            return t[i][j];
        }

        if(isPalin(s, i, j)) {
            return t[i][j] = 0; // 0 cuts as its a palindrome
        }

        int cuts = INT_MAX;
        for(int k=i; k<=j-1; k++) {
            int temp = 1 + solve(s, i, k) + solve(s, k+1, j);
            cuts = min(cuts, temp);
        }

        return t[i][j] = cuts;
    }

    int minCut(string s) {
        int n = s.size();
        //t[n+1][n+1] // O(n^2 * n) ~ O(n^3)
        // memset(t, -1, sizeof(t));

        return solve(s, 0, n-1);
    }
};

class Solution {
public:
    int minCut(string s) { //optimize bottom up code
        int n =s.length();

        /// Blue print code use
        vector<vector<bool>> t(n, vector<bool> (n, false));
        //t[i][j] = true/false (s[i...j] ubstring is a palindrome or not)

        for(int i=0; i<n; i++) {  // Length = 1 substring (diagonal is always true)
            t[i][i] = true;
        }

        for(int L=2; L<=n; L++) { //Length >= 2
            for(int i=0; i<n-L+1; i++) {
                int j = i+L-1;
                if(s[i] == s[j]) {
                    if(L == 2) {  //string size 2 only  like "ac"
                        t[i][j] = true;
                    } else {
                        t[i][j] = t[i+1][j-1];
                    }
                }
            }
        }

        vector<int> dp(n);
        // dp[i] = min cuts required to cut a string s[0...i] into palindrome

        for(int i=0; i<n; i++) {
            if(t[0][i] == true) { // s[0....i] is a palindrome
                dp[i] = 0; // no cuts required
            } else {
                dp[i] = INT_MAX;
                for(int k = 0; k < i; k++) {
                    if(t[k+1][i] == true && (1 + dp[k]) < dp[i]) {
                        dp[i] = 1 + dp[k];
                    }
                }
            }
        }

        return dp[n-1]; // s[0....n-1] //entire string min cuts required to splitit into palindrome only
    }
};

//leetcode 62

class Solution {
public: // recursion with memo
    int solve(int i, int j, int m, int n, vector<vector<int>> &t) {
        if(i == m-1 && j == n-1) {
            return 1; // we found 1 path to reach [m-1][n-1]
        }

        if(i<0 || i>=m || j<0 || j>=n) {
            return 0;
        }

        if(t[i][j] != -1) {
            return t[i][j];
        }

        int right = solve(i, j+1, m, n, t);
        int bottom = solve(i+1, j, m, n, t);

        return t[i][j] = (right + bottom);
    }

    int uniquePaths(int m, int n) {
        vector<vector<int>> t(m+1, vector<int> (n+1, -1));

        return solve(0, 0, m, n, t);
    }
};


//leetcode 63

class Solution {
public:
    int uniquePathsWithObstacles(vector<vector<int>>& grid) {  // by bottom up
        int m = grid.size();
        int n = grid[0].size();

        vector<vector<int>> t(m, vector<int>(n, 0));

        // First row
        for(int col = 0; col < n; col++) {
            if(col >= 1 && grid[0][col-1] == 1) {
                t[0][col] = 0;
                grid[0][col] = 1;
            } else if(grid[0][col] == 1) {
                t[0][col] = 0;
            } else {
                t[0][col] = 1;
            }
        }

        // First col
        for(int row = 0; row < m; row++) {
            if(row >= 1 && grid[row-1][0] == 1) {
                t[row][0] = 0;
                grid[row][0] = 1;
            } else if(grid[row][0] == 1) {
                t[row][0] = 0;
            } else {
                t[row][0] = 1;
            }
        }

        // Remaining cells
        for(int i = 1; i < m; i++) {
            for(int j = 1; j < n; j++) {

                if(grid[i][j] == 1) {
                    t[i][j] = 0;
                }
                else {
                    t[i][j] = t[i-1][j] + t[i][j-1];
                }
            }
        }

        return t[m-1][n-1];
    }
};


//leetcode 1594

class Solution {
public:
    typedef long long ll;
    int MOD = 1e9+7;
    int maxProductPath(vector<vector<int>>& grid) { // bottom up
        int m = grid.size();
        int n = grid[0].size();
        vector<vector<pair<ll, ll>>> t(m, vector<pair<ll,ll>>(n, {LLONG_MIN, LLONG_MAX}));
        //t[i][j] = {maxVal, minVal} to reach from {0,0} to (i, j)

        t[0][0] = {grid[0][0], grid[0][0]};

        // first row 
        for(int j=1; j<n; j++) {
            t[0][j].first = t[0][j-1].first * grid[0][j]; // maxVal
            t[0][j].second = t[0][j-1].second * grid[0][j]; //minVal
        }

        //first col
        for(int i=1; i<m; i++) {
            t[i][0].first = t[i-1][0].first * grid[i][0]; // maxVal
            t[i][0].second = t[i-1][0].second * grid[i][0]; //minVal
        }

        for(int i=1; i<m; i++) {
            for(int j=1; j<n; j++) {
                ll upMax = t[i-1][j].first;
                ll upMin = t[i-1][j].second;

                ll leftMax = t[i][j-1].first;
                ll leftMin = t[i][j-1].second;

                t[i][j].first = max({upMax * grid[i][j], upMin * grid[i][j], leftMax * grid[i][j], leftMin * grid[i][j]});
                t[i][j].second = min({upMax * grid[i][j], upMin * grid[i][j], leftMax * grid[i][j], leftMin * grid[i][j]});
            }
        }

        auto [maxProd, minProd] = t[m-1][n-1];

        return maxProd < 0 ? -1 : maxProd % MOD;
    }
};

// leetcode 3363
    
class Solution {
public:
    int maxCollectedFruits(vector<vector<int>>& fruits) { // bottom up (tabulation)
        int n = fruits.size();
        vector<vector<int>> t(n, vector<int> (n, 0));
        //t[i][j] = max fruits collected till [i][j]

        //child!collect - Diagonal elements
        int result = 0;
        for(int i=0; i<n; i++) {
            result += fruits[i][i];
        }

        //Before child2 and child3, nullify the cells which can;t be visited  by child2 and child3
        for(int i=0; i<n; i++) {
            for(int j=0; j<n; j++) {
                if(i < j &&  i+j < n-1) {
                    t[i][j] = 0;
                } else if(i > j && i+j < n-1) {
                    t[i][j] = 0;
                } else {
                    t[i][j] = fruits[i][j];
                }
            }
        }

        //child2 collect fruits
        //cells upper to daidonals : i<j
        for(int i=1; i<n; i++) {
            for(int j = i+1; j<n; j++) {
                t[i][j] += max({t[i-1][j-1], t[i-1][j], (j+1 < n) ? t[i-1][j+1] : 0});
            }
        }

        //child2 collect fruits
        //cells upper to daidonals : i<j
        for(int j=1; j<n; j++) {
            for(int i = j+1; i<n; i++) {
                t[i][j] += max({t[i-1][j-1], t[i][j-1], (i+1 < n) ? t[i+1][j-1] : 0});
            }
        }

        return result + t[n-1][n-2] + t[n-2][n-1];
    }
};

class Solution {
public:
    int n;
    vector<vector<int>> t;

    int child1Collect( vector<vector<int>>& fruits) { // by rectursion + memoization
        int count = 0;
        for(int i=0; i<n; i++) {
            count += fruits[i][i];
        }

        return count;
    }

    int child2Collect(int i, int j, vector<vector<int>>& fruits) {
        if(i >= n || j < 0 || j >= n) {
            return 0;
        }

        if(i == n-1 && j == n-1) {
            return 0; //because [n-1][n-1] was already collected by child1
        }

        if(i == j || i > j) {
            return 0;
        }

        if(t[i][j] != -1) {
            return t[i][j];
        }
        
        int bottomLeft = fruits[i][j] + child2Collect(i+1, j-1, fruits);
        int bottomDown = fruits[i][j] + child2Collect(i+1, j, fruits);
        int bottomRight = fruits[i][j] + child2Collect(i+1, j+1, fruits);

        return t[i][j] = max({bottomLeft, bottomDown, bottomRight});
    }

    int child3Collect(int i, int j, vector<vector<int>>& fruits) {
        if(i >= n || i < 0 || j >= n) {
            return 0;
        }

        if(i == n-1 && j == n-1) {
            return 0; //because [n-1][n-1] was already collected by child1
        }


        if(i == j || i < j) {
            return 0;
        }

        if(t[i][j] != -1) {
            return t[i][j];
        }
        
        int upRight = fruits[i][j] + child3Collect(i-1, j+1, fruits);
        int rightCell = fruits[i][j] + child3Collect(i, j+1, fruits);
        int bottomRight = fruits[i][j] + child3Collect(i+1, j+1, fruits);

        return t[i][j] = max({upRight, rightCell, bottomRight});
    }

    int maxCollectedFruits(vector<vector<int>>& fruits) {
        n = fruits.size();
        t.resize(n, vector<int> (n, -1));

        int c1 = child1Collect(fruits);

        int c2 = child2Collect(0, n-1, fruits);

        int c3 = child3Collect(n-1, 0, fruits);

        return c1 + c2 + c3;
    }
};

//leetcode 494

class Solution {
public:
    int t[21][1001];

    int countSubsetSum(int n, int sum, vector<int>& nums) {
        if(n == 0) {
            return (sum == 0) ? 1 : 0;
        }

        if(t[n][sum] != -1) {
            return t[n][sum];
        }

        int skip = countSubsetSum(n-1, sum, nums);

        int take = 0;
        if(nums[n-1] <= sum) {
            take = countSubsetSum(n-1, sum - nums[n-1], nums);
        }

        return t[n][sum] = take + skip;
    }

    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();
        // memset(t, -1, sizeof(t));
        
        int sum = 0;

        target = abs(target);
        for(int &x : nums) {
            sum += x;
        }

        if(((sum + target) % 2) != 0) {
            return 0;
        }

        int s1 = (sum + target)/2; // now find the count of subsets having sum = s1

        return countSubsetSum(n, s1, nums);
    }
};

//leetcode 416

class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int n = nums.size();

        int sum = 0;
        for(int i=0; i<n; i++) {
            sum += nums[i];
        }

        if((sum % 2) != 0) {
            return false;
        }

        int s = sum/2;

        vector<bool> prev(s+1, false); // t[i-1]
        vector<bool> curr(s+1, false); // t[i]
        
        
        prev[0] = true;
        curr[0] = true;
        
        
        for(int i=1; i<n+1; i++) {
            for(int j=1; j<s+1; j++) {
                bool skip = prev[j];
                
                bool take = false;
                if(nums[i-1] <= j) {
                    take = prev[j-nums[i-1]];
                }
                
                curr[j] = (take || skip);
            }
            prev = curr;
        }

        return prev[s];
    }
};

class Solution {
public:
    int t[201][10001]; // rec + memoization
    bool subsetSum(int n, int s, vector<int>& nums) {
        if(s == 0) {
            return true;
        }

        if(n == 0) {
            return false;
        }

        if(t[n][s] != -1) {
            return t[n][s];
        }

        bool skip = subsetSum(n-1, s, nums);

        bool take = false;
        if(nums[n-1] <= s) {
            take = subsetSum(n-1, s - nums[n-1], nums);
        }

        return t[n][s] = (take || skip);
    }

    bool canPartition(vector<int>& nums) {
        int n = nums.size();
        // memset(t, -1, sizeof(t));

        int sum = 0;
        for(int i=0; i<n; i++) {
            sum += nums[i];
        }

        if((sum % 2) != 0) {
            return false;
        }

        return subsetSum(n, sum/2, nums);
    }
};

//leeetcode 264
class Solution {
public:
    bool isUgly(int n) {

        if(n <= 0) return false;

        while(n % 2 == 0) {
            n = n / 2;
        }

        while(n % 3 == 0) {
            n = n / 3;
        }

        while(n % 5 == 0) {
            n = n / 5;
        }

        return n == 1;
    }

    int nthUglyNumber(int n) {
        int count = 0;
        int i = 0;
        
        while(count != n) {
            i++;
            if(isUgly(i)) {
                count++;
            }
        }

        return i;
    }
};

//leetcode 264 optimized
class Solution {
public:
    int nthUglyNumber(int n) {
        vector<int> t(n+1);
        //t[i] = ith ugly number
        //t[n] = nth ugly number
        // return t[n]

        int i2;
        int i3;
        int i5;

        i2 = i3 = i5 = 1;

        // 1st ugly number is 1
        t[1] = 1;

        for(int i=2; i<=n; i++) {

            int i2UglyNum = t[i2] * 2;
            int i3UglyNum = t[i3] * 3;
            int i5UglyNum = t[i5] * 5;

            int minUglyNum = min({i2UglyNum, i3UglyNum, i5UglyNum});

            t[i] = minUglyNum;

            //jiska minimum hua uske pointer badhte yhe

            if(minUglyNum == i2UglyNum) {
                i2++;
            }

            if(minUglyNum == i3UglyNum) {
                i3++;
            }

            if(minUglyNum == i5UglyNum) {
                i5++;
            }
        }

        return t[n]; //nth ugly number
    }
};

//leetcode 1496

class Solution {
public:
    bool isPathCrossing(string s) {
        unordered_set<string> st;
        int n = s.size();

        int x = 0;
        int y = 0;

        string key = to_string(x) + "_" + to_string(y);
        st.insert(key);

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

            if(st.find(key) != st.end()) {
                return true;
            }

            st.insert(key);
        }

        return false;
    }
};

//leetcode 1422 brute force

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

//leetcode 1422 optimized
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

//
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

//leetcode 2706

class Solution {
public:
    int buyChoco(vector<int>& nums, int money) { //TC = O(nlog(n))
        int n = nums.size();
        
        sort(begin(nums), end(nums));

        int cost = nums[0] + nums[1];

        if(cost <= money) {
            return money - cost;
        }

        return money;
    }
};


// 
class Solution {
public:
    int buyChoco(vector<int>& nums, int money) { //TC = O(n)
        int n = nums.size();
        int first = INT_MAX;
        int second = INT_MAX;

        for(int num : nums) {
            if(num < first) {
                second = first;
                first = num;
            } else {
                second = min(second, num);
            }
        }

        int cost = first + second;

        if( cost <= money ) {
            return money - cost;
        }

        return money;
    }
};

// leetcode 2966

class Solution {
public:
    vector<vector<int>> divideArray(vector<int>& nums, int k) {
        int n = nums.size();
        vector<vector<int>> result;

        sort(begin(nums), end(nums));

        for(int i=0; i<n; i += 3) {
            // i, i+1, i+2
            if(nums[i+2] - nums[i] > k) {
                return {};
            }

            result.push_back({nums[i], nums[i+1], nums[i+2]});
        }

        return result;
    }
};


// leetcode 387

class Solution {
public:
    int firstUniqChar(string s) {
        int n = s.size();
        int freq[26] = {0};

        for(int i=0; i<n; i++) {
            char ch = s[i];
            freq[ch-'a']++;
        }

        for(int i=0; i<n; i++) {
            char ch = s[i];
            if(freq[ch-'a'] == 1) {
                return i;
            }
        }

        return -1;
    }
};


// leetcode 268 approach 4
class Solution {
public:
    bool isPowerOfTwo(int n) {
        if(n <= 0) return false;
        
        // return ((int)pow(2, 30) % n == 0);
    }
};

class Solution {
public:
    bool isPowerOfTwo(int n) {
        if(n <= 0) return false;
        if(n == 1) return true;
        
        return  n%2 == 0 && isPowerOfTwo(n/2); // by using recurion trust on recursion
    }
};

class Solution {
public:
    bool isPowerOfTwo(int n) {
        if(n <= 0) return false;

        int count = __builtin_popcount(n);

        return count == 1;
    }
};

class Solution {
public:
    bool isPowerOfTwo(int n) {
        if(n <= 0) return false;

        return (n & (n - 1)) == 0;
    }
};

class Solution {
public:
    vector<string> findRelativeRanks(vector<int>& score) {
        int n = score.size();
        vector<pair<int, int>> arr;
        for(int i=0; i<n; i++) {
            arr.push_back({score[i], i});
        }

        sort(arr.rbegin(), arr.rend());
        vector<string> ans(n);
    
        for(int i=0; i<n; i++) {
            int idx = arr[i].second;

            if(i == 0) {
                ans[idx] = "Gold Medal";
            } else if(i == 1) {
                ans[idx] = "Silver Medal";
            } else if(i == 2) {
                ans[idx] = "Bronze Medal";
            } else {
                ans[idx] = to_string(i+1);
            }
        }

        return ans;
    }
};

// lleetcode 926

class Solution {
public:
    int n;
    int t[100001][2];

    int solve(string &s, int curr_index, int prev_val) { // Rec + Memo  TC = O(n)
        if(curr_index >= n) {
            return 0;
        }

        if(t[curr_index][prev_val] != -1) {
            return t[curr_index][prev_val];
        }

        int flip = INT_MAX;
        int no_flip = INT_MAX;

        if(s[curr_index] == '0') {
            if(prev_val == 0) {
                flip = 1 + solve(s, curr_index+1, 1);
                no_flip = solve(s, curr_index+1, 0);
            } else { // prev_val == 1
                flip = 1 + solve(s, curr_index+1, 1);
            }
        } else { // (s[curr_index] == '1')
            if(prev_val == 0) {
                flip = 1 + solve(s, curr_index+1, 0);
                no_flip = solve(s, curr_index+1, 1);
            } else { // prev_val == 1
                no_flip = solve(s, curr_index+1, 1);
            }
        }

        return t[curr_index][prev_val] = min(flip, no_flip);
    }

    int minFlipsMonoIncr(string s) {
        n = s.size();
        // memset(t, -1, sizeof(t));

        return solve(s, 0, 0); // prev vaalue 0 because monotonic hona ke liya prev value 0 honi chaiya
    }
};


class Solution {
public:
    int n;

    int solve(string &s, int curr_index, int prev_val, vector<vector<int>> &t) { // Rec + memo
        if(curr_index >= n) {
            return 0;
        }

        if(t[curr_index][prev_val] != -1) {
            return t[curr_index][prev_val];
        }

        int flip = INT_MAX;
        int no_flip = INT_MAX;

        if(s[curr_index] == '0') {
            if(prev_val == 0) {
                flip = 1 + solve(s, curr_index+1, 1, t);
                no_flip = solve(s, curr_index+1, 0, t);
            } else { // prev_val == 1
                flip = 1 + solve(s, curr_index+1, 1, t);
            }
        } else { // (s[curr_index] == '1')
            if(prev_val == 0) {
                flip = 1 + solve(s, curr_index+1, 0, t);
                no_flip = solve(s, curr_index+1, 1, t);
            } else { // prev_val == 1
                no_flip = solve(s, curr_index+1, 1, t);
            }
        }

        return t[curr_index][prev_val] = min(flip, no_flip);
    }

    int minFlipsMonoIncr(string s) {
        n = s.size();
        vector<vector<int>> t(n+1, vector<int>(2, -1));

        return solve(s, 0, 0, t); // prev vaalue 0 because monotonic hona ke liya prev value 0 honi chaiya
    }
};

//leetccode 55

class Solution {
public:
    bool canJump(vector<int>& nums) { //TC = O(n)
        int n = nums.size();

        int maxReachable = 0;

        for(int i=0; i<n; i++) {
            if(i > maxReachable) {
                return false;
            }

            maxReachable = max(maxReachable, i + nums[i]);
        }

        return true;
    }
};

class Solution {
public:
    bool canJump(vector<int>& nums) { // TC = O(n^2) bottom-up
        int n = nums.size();

        vector<bool> t(n, false);

        //t[i] = true : means, mai i tak pahoch sakta hu
        //t[i] = false : nahi pahoch sakta i tak

        t[0] = true;

        for(int i=1; i<n; i++) {
            for(int j=i-1; j>=0; j--) {
                if(t[j] == true && j + nums[j] >= i) {
                    t[i] = true;
                    break;
                }
            }
        }

        return t[n-1];
    }
};

class Solution {
public:
    int t[10001];

    bool solve(vector<int>& nums, int n, int idx) {

        if(idx == n-1) {
            return true;
        }

        if(t[idx] != -1) {
            return t[idx];
        }

        for(int i = 1; i <= nums[idx]; i++) {

            if(idx + i < n && solve(nums, n, idx+i)) {
                return t[idx] = true;
            }
        }

        return t[idx] = false;
    }

    bool canJump(vector<int>& nums) {
        int n = nums.size();

        // memset(t, -1, sizeof(t));

        return solve(nums, n, 0);
    }
};

class Solution {
public:
    int t[10001];

    bool solve(vector<int>& nums, int n, int idx) {

        if(idx >= n-1) {
            return true;
        }

        if(t[idx] != -1) {
            return t[idx];
        }

        for(int i = 1; i <= nums[idx]; i++) {

            if(idx + i < n && solve(nums, n, idx+i)) {
                return t[idx] = true;
            }
        }

        return t[idx] = false;
    }

    bool canJump(vector<int>& nums) {
        int n = nums.size();

        // memset(t, -1, sizeof(t));

        return solve(nums, n, 0);
    }
};

// 926
class Solution {
public:
    int minFlipsMonoIncr(string s) { // TC = O(n)
        int n = s.length();

        int count_ones = 0;
        int flips = 0;

        for(int i=0; i<n; i++) {
            if(s[i] == '1') {
                count_ones++;
            } else {
                flips = min(flips + 1, count_ones);
            }
        }

        return flips;
    }
};

// leeetcode 983

class Solution {
public:
    int t[366];

    int solve(vector<int>& days, vector<int>& costs, int n, int i) { // Rec + Memo
        if(i >= n) {
            return 0; // you can't travel, so no cost
        }

        if(t[i] != -1) {
            return t[i];
        }

        // 1 day pass
        int cost_1 = costs[0] + solve(days, costs, n, i+1);

        // 7day pass
        int j = i;
        int maxDay = days[i] + 7;
        while(j < n && days[j] < maxDay) {
            j++;
        }

        int cost_7 = costs[1] + solve(days, costs, n, j);

        // 30day pass
        j = i;
        maxDay = days[i] + 30;
        while(j < n && days[j] < maxDay) {
            j++;
        }

        int cost_30 = costs[2] + solve(days, costs, n, j);

        return t[i] = min({cost_1, cost_7, cost_30});
    }

    int mincostTickets(vector<int>& days, vector<int>& costs) {
        int n =  days.size();
        // memset(t, -1, sizeof(t));

        return solve(days, costs, n, 0);
    }
};

class Solution {
public:
    int mincostTickets(vector<int>& days, vector<int>& costs) { // bottom-up TC = O(n + D) D = last day
        unordered_set<int> st(begin(days), end(days));
        int n = days.size();
        int last_day = days.back();

        vector<int> t(last_day+1, 0);
        //t[i] = min cost to travel till day i of your travel plan

        t[0] = 0;

        for(int i=1; i<=last_day; i++) {
            //check if you have to travel on ith day or not

            if(st.find(i) == st.end()) {
                t[i] = t[i-1];
                continue;
            }

            t[i] = INT_MAX;

            int day_1_pass = costs[0] + t[max(i-1, 0)];
            int day_7_pass = costs[1] + t[max(i-7, 0)];
            int day_30_pass = costs[2] + t[max(i-30, 0)];

            t[i] = min({day_1_pass, day_7_pass, day_30_pass});
        }

        return t[last_day];
    }
};


class Solution {
public:
    int longestPalindromeSubseq(string s) { // tabulation space optimization
        int n = s.size();

        vector<vector<int>> t(n, vector<int>(n)); // by blueprint
        //t[i][j] = LPS in s[i....j];

        for(int i=0; i<n; i++){
            t[i][i] = 1; // 1 length is always a palindrome
        }

        for(int L=2; L<=n; L++) {
            for(int i=0; i< n-L+1; i++) {
                int j = i + L - 1;

                if(s[i] == s[j]) {
                    t[i][j] = 2 + t[i+1][j-1];
                }
                else {
                    t[i][j] = max(t[i][j-1], t[i+1][j]);
                }
            }
        }

        return t[0][n-1]; // LPS of whole string s[0..n-1]
    }
};

class Solution {
public:
    int m, n;
    int apples[55][55];
    int t[55][55][15];

    int MOD = 1e9 + 7;

    int solve(int i, int j, int k) {

        if(apples[i][j] < k) {
            return 0;
        }

        if(k == 1) {
            return 1;
        }

        if(t[i][j][k] != -1) {
            return t[i][j][k];
        }

        int ans = 0;

        // Horizontal cut
        for(int h = i+1; h < m; h++) {

            int upper_slice_apples = apples[i][j] - apples[h][j];

            if(upper_slice_apples >= 1) {
                ans = (ans + solve(h, j, k-1)) % MOD;
            }
        }

        // Vertical cut
        for(int v = j+1; v < n; v++) {

            int left_slice_apples = apples[i][j] - apples[i][v];

            if(left_slice_apples >= 1) {
                ans = (ans + solve(i, v, k-1)) % MOD;
            }
        }

        return t[i][j][k] = ans;
    }

    int ways(vector<string>& pizza, int k) {

        m = pizza.size();
        n = pizza[0].size();

        // memset(apples, 0, sizeof(apples));

        for(int i=m-1; i>=0; i--) {
            for(int j=n-1; j>=0; j--) {
                apples[i][j] = apples[i][j+1];

                for(int l=i; l<m; l++) {
                    if(pizza[l][j] == 'A') {
                        apples[i][j] += 1;
                    }
                }
            }
        }
        // memset(t, -1, sizeof(t));

        return solve(0, 0, k);
    }
};


class Solution {
public:
    int n;
    int t[1001][2001];

    int solve(int i, vector<vector<int>>& piles, int k) { // Rec + Memo

        if(i >= n) {
            return 0;
        }

        if(t[i][k] != -1) {
            return t[i][k];
        }
        
        int not_taken = solve(i+1, piles, k);

        int taken = 0;
        int sum = 0;

        for(int j=0; j < min((int)piles[i].size(), k); j++) {
            sum += piles[i][j];

            taken = max(taken, sum + solve(i+1, piles, k-(j+1)) );
        }

        return t[i][k] = max(taken, not_taken);
    }
    
    int maxValueOfCoins(vector<vector<int>>& piles, int k) {
        n = piles.size();
        // memset(t, -1, sizeof(t));

        return solve(0, piles, k);
    }
};

class Solution {
public:
    int minMovesToSeat(vector<int>& seats, vector<int>& students) {
        int n = seats.size();

        vector<int> position_seat(101, 0);
        vector<int> position_student(101, 0);

        for(int &pos : seats) {
            position_seat[pos]++;
        }

        for(int &pos : students) {
            position_student[pos]++;
        }

        int i=0, j=0;
        int moves = 0;

        while(n > 0) {
            if(position_seat[i] == 0) {
                i++;
                continue;
            } 
            if (position_student[j] == 0) {
                j++;
                continue;
            } 
            
            if(position_seat[i] != 0 && position_student[j] != 0) {
                moves += abs(j-i);
                position_seat[i]--;
                position_student[j]--;
                n--;
            }
        }

        return moves;
    }
};

class Solution {
public:
    int minMovesToSeat(vector<int>& seats, vector<int>& students) {
        int n = seats.size();

        vector<int> position_seat(101, 0);
        vector<int> position_student(101, 0);

        for(int &pos : seats) {
            position_seat[pos]++;
        }

        for(int &pos : students) {
            position_student[pos]++;
        }

        int i=0, j=0;
        int moves = 0;

        while(i <= 100 && j <= 100) {
            if(position_seat[i] == 0) {
                i++;
                continue;
            } 
            if (position_student[j] == 0) {
                j++;
                continue;
            } 
            
            if( i <= 100 && j <= 100 && position_seat[i] != 0 && position_student[j] != 0) {
                moves += abs(j-i);
                position_seat[i]--;
                position_student[j]--;
            }
        }

        return moves;
    }
};

class Solution {
public:
    int minMovesToSeat(vector<int>& seats, vector<int>& students) { // TC = O(nlogn)
        sort(begin(seats), end(seats));
        sort(begin(students), end(students));
        int n = seats.size();

        int moves = 0;
        for(int i=0; i<n; i++) {
            moves += abs(seats[i] - students[i]);
        }

        return moves;
    }
};

class Solution {
public:
    int passThePillow(int n, int time) {
        int fullRound = time/(n-1);
        int timeLeft = time % (n-1);

        if((fullRound % 2) == 0) { // evenround ha to means standing in 1st position
            return timeLeft + 1;
        }

        return n - timeLeft; // oddround ha maeans standing in nth position
    }
};

class Solution {
public:
    int passThePillow(int n, int time) {
        int idx = 1;
        int dir = 1;

        while(time > 0) {
            if(dir + idx >=1 && idx + dir <=n) {
                idx += dir;
                time--;
            } else {
                dir *= -1;
            }
        }

        return idx;
    }
};


// toplogical

class Solution {
  public:
    vector<int> topoSort(vector<vector<int>>& adj) {
        // code here
        int V = adj.size();
        queue<int> q;
        
        vector<int> inDegree(V, 0);
        
        //1 calcute indegree
        for(int u=0; u<V; u++) {
            for(int &v : adj[u]) {
                inDegree[v]++;
            }
        }
        
        // 2. Fill the queue, indegree with 0
        for(int i=0; i<V; i++) {
            if(inDegree[i] == 0) {
                q.push(i);
            }
        }
        
        // 3. Simple BFS
        vector<int> result;
        
        while(!q.empty()) {
            int u = q.front();
            result.push_back(u);
            q.pop();
            
            for(int &v : adj[u]) {
                inDegree[v]--;
                
                if(inDegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        
        return result;
    }
};


class Solution {
  public:
    int DFS(vector<vector<int>>& adj, int u, vector<bool> &visited, stack<int> &s) {
        visited[u] = true;
        
        //phele u->v v ko daloo 
        for(int &v : adj[u]) {
            if(!visited[v]) {
                DFS(adj, v, visited, s);
            }
        }
        
        // ab u ko daloo
        s.push(u);
    }
  
    vector<int> topoSort(vector<vector<int>>& adj) {
        // code here
        int V = adj.size();
        
        vector<bool> visited(V, false);
        stack<int> s;
        
        for(int i=0; i<V; i++) {
            if(!visited[i]) {
                DFS(adj, i, visited, s);
            }
        }
        
        vector<int> result;
        while(!s.empty()) {
            result.push_back(s.top());
            s.pop();
        }
        
        return result;
    }
};


class Solution {
  public:
    bool isCycleDFS(vector<vector<int>>& adj, int u, vector<bool> &visited, vector<bool> &inRecursion) {
       visited[u] = true;
       inRecursion[u] = true;
       
       for(int &v : adj[u]) {
           //if not visited, then we check for cycle in DFS
           if(!visited[v] && isCycleDFS(adj, v, visited, inRecursion)) {
               return true;
           } else if(inRecursion[v] == true) { // if alraedy visited ha
               return true;
           }
       }
       
       inRecursion[u] = false;
       return false;
    }
   
    bool isCyclic(vector<vector<int>>& adj) {
        // code here
        int V = adj.size();
        
        vector<bool> visited(V, false);
        vector<bool> inRecursion(V, false);
        
        for(int i=0; i<V; i++) {
            if(!visited[i] && isCycleDFS(adj, i, visited, inRecursion)) {
                return true;
            }
        }
        
        return false;
    }
};


class Solution {
  public:
    bool isBfsCycle(vector<vector<int>>& adj, int u, vector<bool> &visited, int parent) {
        queue<pair<int,int>> q;
        
        q.push({u, parent});
        visited[u] = true;
        
        while(!q.empty()) {
            pair<int, int> P =q.front();
            q.pop();
            
            int source = P.first;
            int par = P.second;
            
            for(int &v : adj[source]) {
                if(visited[v] == false) {
                    visited[v] = true;
                    q.push({v, source});
                } else if(v != par) {
                    return true;
                }
            }
        }
        
        return false;
    }
    
    bool isCycle(vector<vector<int>>& adj) {
        // Code here
        int V = adj.size();
        
        vector<bool> visited(V, false);
        
        for(int i=0; i<V; i++) {
            if(!visited[i]) {
                if(isBfsCycle(adj, i, visited, -1)) {
                    return true;
                }
            }
        }
        
        return false;
    }
};


class Solution {
  public:
    bool isDfsCycle(vector<vector<int>>& adj, int u, vector<bool> &visited, int parent) {
        visited[u] = true;
        
        for(int &v : adj[u]) {
            if(v == parent) {
                continue;
            }
            
            if(visited[v] == true) {
                return true;
            }
             
            if(isDfsCycle(adj, v, visited, u) == true) {
                return true;
            }
        }
        
        return false;
    }
    
    bool isCycle(vector<vector<int>>& adj) {
        // Code here
        int V = adj.size();
        
        vector<bool> visited(V, false);
        
        for(int i=0; i<V; i++) {
            if(!visited[i]) {
                if(isDfsCycle(adj, i, visited, -1)) {
                    return true;
                }
            }
        }
        
        return false;
    }
};

class Solution {
  public:
    bool isCyclic(vector<vector<int>>& adj) { // by using Kahn's algoritnm
        // code here
        int V = adj.size(); 
        queue<int> q;
        
        vector<int> inDegree(V, 0);
        
        // 1. calculate inDegree
        for(int u=0; u<V; u++) {
            for(int &v :adj[u]) {
                inDegree[v]++;
            }
        }
        
        //2. push in queue where indegree is 0
        for(int i=0; i<V; i++) {
            if(inDegree[i] == 0) {
                q.push(i);
            }
        }
        
        //3. simple bfs to detect cycle
        int count = 0;
        
        while(!q.empty()) {
            int u = q.front();
            count++;
            q.pop();
            
            for(int &v : adj[u]) {
                inDegree[v]--;
                
                if(inDegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        
        if(count == V) {
            return false;
        }
        
        return true;
    }
};

class Solution {
public:
    int Z, O;
    int L, H;

    const int M = 1e9+7;

    int t[100001];

    int solve(int l) {
        if(l > H) {
            return 0;
        }

        bool addOne = false;

        if(l >= L && l <= H) {
            addOne = true;
        }

        if(t[l] != -1) {
            return t[l];
        }

        int append_zero = solve(l+Z);
        int append_one = solve(l+O);
        
        return t[l] = (addOne + append_zero + append_one) % M;  // addOne == true so add 1 otherwise 0 add
    }

    int countGoodStrings(int low, int high, int zero, int one) {
        L = low;
        H = high;
        Z = zero;
        O = one;

        // memset(t, -1, sizeof(t));

        return solve(0); // solve("") starting length empty means 0;
    }
};

class Solution {
public:
    long long mostPoints(vector<vector<int>>& q) { // bottom up
        int n = q.size();

        if(n == 1) {
            return q[0][0];
        }

        vector<long long> t(200001, 0);
        //t[i] = max points gained by Qns from i to n-1
        //return t[0] -> 0 to n-1

        for(int i=n-1; i>=0; i--) {
            t[i] = max((q[i][0] + t[i + q[i][1] +1]), t[i+1]);
        }

        return t[0];
    }
};


class Solution {
public:
    int m;

    long long t[200002];

    long long solve(vector<vector<int>>& questions, int i) {
        if(i >= m) {
            return 0;
        }

        if(t[i] != -1) {
            return t[i];
        }

        long long take = questions[i][0] + solve(questions, (questions[i][1] + i + 1));
        long long not_take = solve(questions, i+1);

        return t[i] = max(take, not_take);
    }

    long long mostPoints(vector<vector<int>>& questions) {
        m = questions.size();
        // memset(t, -1, sizeof(t));

        return solve(questions, 0);
    }
};

class Solution {
public:
    int maxUncrossedLines(vector<int>& nums1, vector<int>& nums2) { //tabulation (space optization)
        int m = nums1.size();
        int n = nums2.size();

        vector<int> prev(n+1, 0);
        vector<int> curr(n+1, 0);

        for(int i=1; i<=m; i++) {
            for(int j=1; j<=n; j++) {
                if(nums1[i-1] == nums2[j-1]) {
                    curr[j] = 1 + prev[j-1];
                } else {
                    curr[j] = max(prev[j], curr[j-1]);
                }
            }
            prev = curr;
            fill(curr.begin(), curr.end(), 0);
        }

        return prev[n];
    }
};

class Solution {
public:
    int m, n;
    int solve(int i, int j, vector<int>& a1, vector<int>& a2, vector<vector<int>> &dp) {
        if(i == m || j == n) {
            return 0;
        }

        if(dp[i][j] != -1) {
            return dp[i][j];
        }

        if(a1[i] == a2[j]) {
            return dp[i][j] = 1 + solve(i+1, j+1, a1, a2, dp);
        } else {
            int oneC = solve(i+1, j, a1, a2, dp);
            int twoC = solve(i, j+1, a1, a2, dp);

            return dp[i][j] = max(oneC, twoC);
        }
    }

    int maxUncrossedLines(vector<int>& nums1, vector<int>& nums2) {
        m = nums1.size();
        n = nums2.size();

        vector<vector<int>> dp(m+1, vector<int> (n+1, -1));

        return solve(0, 0, nums1, nums2, dp);
    }
};

class Solution {
public:
    int maxUncrossedLines(vector<int>& nums1, vector<int>& nums2) { //tabulation
        int m = nums1.size();
        int n = nums2.size();

        vector<vector<int>> dp(m+1, vector<int> (n+1, 0));

        for(int i=1; i<=m; i++) {
            for(int j=1; j<=n; j++) {
                if(nums1[i-1] == nums2[j-1]) {
                    dp[i][j] = 1 + dp[i-1][j-1];
                } else {
                    dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
                }
            }
        }

        return dp[m][n];
    }
};

class Solution {
  public:
    vector<int> dijkstra(vector<vector<vector<int>>> &adj, int src) {
        // Code here
        int V = adj.size();
        // make a priority queue for min heap
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>> > pq;
        
        vector<int> result(V, INT_MAX);
        
        result[src] = 0;
        pq.push({0, src});
        
        while(!pq.empty()) {
            int d = pq.top().first;
            int node = pq.top().second;
            pq.pop();
            
            for(auto &vec : adj[node]) {
                int adjNode = vec[0];
                int wt = vec[1];
                
                if(d + wt < result[adjNode]) {
                    result[adjNode] = d + wt;
                    pq.push({d+wt, adjNode});
                }
            }
        }
        
        return result;
    }
};

class Solution {
public:
    vector<int> parent;
    vector<int> rank;

    int find(int i) {
        if(i == parent[i]) {
            return i;
        }

        return parent[i] = find(parent[i]);
    }

    void Union(int x, int y) {
        int parent_x = find(x);
        int parent_y = find(y);

        if(parent_x == parent_y) {
            return;
        }

        if(rank[parent_x] > rank[parent_y]) {
            parent[parent_y] = parent_x;
        } else if(rank[parent_x] < rank[parent_y]) {
            parent[parent_x] = parent_y;
        } else {
            parent[parent_x] = parent_y;
            rank[parent_y]++;
        }
    }

    long long countPairs(int n, vector<vector<int>>& edges) { // by using DSU
        parent.resize(n);
        rank.resize(n, 0);

        for(int i=0; i<n; i++) {
            parent[i] = i;
        }

        // step-2 -- making components
        for(auto &vec : edges) {
            int u = vec[0];
            int v = vec[1];

            Union(u, v);
        }

        // step-3 (map banalo for storing "parent(component)" -> size of component)
        unordered_map<int, int> mp;

        for(int i=0; i<n; i++) {
            int parent = find(i); // parent/representative
            mp[parent]++;
        }

        // step-4 find results from top

        long long result = 0;
        long long remainingNodes = n;

        for(auto &it : mp) {
            long long size = it.second;

            result += (size) * (remainingNodes - size);

            remainingNodes -= size;
        }

        return result;
    }
};

class Solution {
public:
    vector<int> parent;
    vector<int> rank;

    int find(int x) {
        if(x == parent[x]) {
            return x;
        }

        return parent[x] = find(parent[x]);
    }

    void Union(int x, int y) {
        int parent_x = find(x);
        int parent_y = find(y);

        if(parent_x == parent_y) {
            return;
        }

        if(rank[parent_x] > rank[parent_y]) {
            parent[parent_y] = parent_x;
        } else if(rank[parent_x] < rank[parent_y]) {
            parent[parent_x] = parent_y;
        } else {
            parent[parent_x] = parent_y;
            rank[parent_y] += 1;
        }
    }

    int makeConnected(int n, vector<vector<int>>& connections) { // by using DSU
        int components = n;

        if(connections.size() < n-1) {
            return -1;
        }

        parent.resize(n);
        rank.resize(n, 0);

        for(int i=0; i<n; i++) {
            parent[i] = i;
        }

        for(vector<int> &v : connections) {
            int x = v[0];
            int y = v[1];

            if(find(x) != find(y)) {
                Union(x, y);
                components--;
            }
        }

        return components-1;  // components
    }
};


class Solution {
public:
    vector<int> parent;
    vector<int> rank;

    int find(int x) {
        if(x == parent[x]) {
            return x;
        }

        return parent[x] = find(parent[x]);
    }

    void Union(int x, int y) {
        int parent_x = find(x);
        int parent_y = find(y);

        if(parent_x == parent_y) {
            return;
        }

        if(rank[parent_x] > rank[parent_y]) {
            parent[parent_y] = parent_x;
        } else if(rank[parent_x] < rank[parent_y]) {
            parent[parent_x] = parent_y;
        } else {
            parent[parent_x] = parent_y;
            rank[parent_y] += 1;
        }
    }

    bool equationsPossible(vector<string>& equations) { // by using DSU
        parent.resize(26);
        rank.resize(26, 0);

        for(int i=0; i<26; i++) {
            parent[i] = i;
        }

        //first do union of equal chars
        for(string &s : equations) {
            if(s[1] == '=') { // ex  a==b
                Union(s[0]-'a', s[3]-'a'); // s[0] is a char to -'0' number me convert kiya
            }
        }

        // find != waale cases and check validity
        for(string &s : equations) {
            char first = s[0]; // a
            char second = s[3]; // b

            if(s[1] == '!') { // ex a!=b
                int parent_x = find(first-'a');
                int parent_y = find(second-'a');

                if(parent_x == parent_y) {
                    return false;
                }
            }
        }

        return true;
    }
};

class Solution {
public:
    int n;

    int solve(vector<int>& nums, vector<bool> &visited, int op, unordered_map<vector<bool>, int> &mp) { // recc + memo

        if(mp.find(visited) != mp.end()) {
            return mp[visited];
        }

        int maxScore = 0;

        for(int i=0; i<=n-2; i++) {
            if(visited[i] == true) continue;

            for(int j=i+1; j<n; j++) {
                if(visited[j] == true) continue;

                // Mark visited
                visited[i] = true;
                visited[j] = true;

                int currScore = op * __gcd(nums[i], nums[j]);

                int remainScore = solve(nums, visited, op+1, mp);

                maxScore = max(maxScore, (currScore + remainScore));

                // backtracking
                visited[i] = false;
                visited[j] = false;
            }
        }

        return mp[visited] = maxScore;
    }

    int maxScore(vector<int>& nums) {
        n = nums.size();

        unordered_map<vector<bool>, int> mp;

        vector<bool> visited(n, false);

        return solve(nums, visited, 1, mp); // operation 1 at starting
    }

};

class Solution {
public:

    int t[103][103];

    int solve(vector<int>& cuts, int l, int r) {
        if( r - l < 2)  {
            return 0;
        }

        if(t[l][r] != -1) {
            return t[l][r];
        }

        int result = INT_MAX;
        
        //lth index = starting value of stick
        //nth index = ending value of stick
        for(int index = l+1; index <= r-1; index++) {
            int cost = ( cuts[r] - cuts[l] ) + solve(cuts, l, index) + solve(cuts, index, r);

            result = min(result, cost);
        }

        return t[l][r] = result;
    }

    int minCost(int n, vector<int>& cuts) { // Rec + memo
        sort(begin(cuts), end(cuts));

        // memset(t, -1, sizeof(t));

        cuts.insert(begin(cuts), 0); // 0 = starting point of stick
        cuts.push_back(n); // n = ending point of stick
        //length of stick = cuts[r] - cuts[l]; = n-0

        return solve(cuts, 0, cuts.size()-1);
    }
};

class Solution {
public:
    string stoneGameIII(vector<int>& stones) { // Bottom up (space optimization)
        int n = stones.size();

        int a = 0; // t[i+1]
        int b = 0; // t[i+2]
        int c = 0; // t[i+3]

        for(int i=n-1; i>=0; i--) {
            int result = INT_MIN;

            result = max(result, stones[i] - a);
            if(i+2 <= n) {
                result = max(result, stones[i] + stones[i+1] - b);
            }

            if(i+3 <= n) {
                result = max(result, stones[i] + stones[i+1] + stones[i+2] - c);
            }

            c = b;
            b = a;
            a = result;
        }

        int diff = a;

        if(diff > 0) {
            return "Alice";
        } else if(diff < 0) {
            return "Bob";
        }

        return "Tie";
    }
};

class Solution {
public:
    string stoneGameIII(vector<int>& stones) { // Bottom up
        int n = stones.size();

        vector<int> t(n+1);

        for(int i=n-1; i>=0; i--) {
            t[i] = stones[i] - t[i+1];
            if(i+2 <= n) {
                t[i] = max(t[i], stones[i] + stones[i+1] - t[i+2]);
            }

            if(i+3 <= n) {
                t[i] = max(t[i], stones[i] + stones[i+1] + stones[i+2] - t[i+3]);
            }
        }

        int diff = t[0];

        if(diff > 0) {
            return "Alice";
        } else if(diff < 0) {
            return "Bob";
        }

        return "Tie";
    }
};

class Solution {
public:
    int n;

    int t[50001];

    int solveForAlice(vector<int>& stones, int i) {
        if(i >= n) {
            return 0;
        }

        if(t[i] != -1) {
            return t[i];
        }

        int result = stones[i] - solveForAlice(stones, i+1);

        if(i+1 < n) {
            result = max(result, stones[i] + stones[i+1] - solveForAlice(stones, i+2));
        }

        if(i+2 < n) {
            result = max(result, stones[i] + stones[i+1] + stones[i+2] - solveForAlice(stones, i+3));
        }

        return t[i] = result;
    }

    string stoneGameIII(vector<int>& stones) { // Rec + Memo
        n = stones.size();
        // memset(t, -1, sizeof(t));

        int diff = solveForAlice(stones, 0);  // 0-> because alice start from index 0

        if(diff > 0) {
            return "Alice";
        } else if(diff < 0) {
            return "Bob";
        }

        return "Tie";
    }
};

class Solution {
public:
    int n;

    int t[2][101][101];

    int solveForAlice(vector<int>& piles, int person, int i, int M) {
        if(i >= n) {
            return 0;
        }

        if(t[person][i][M] != -1) {
            return t[person][i][M];
        } 

        int stones = 0;
        int result = person == 1 ? 0 : INT_MAX;

        for(int x=1; x <= min(2*M, n-i); x++) {
            stones += piles[i+x-1];

            if(person == 1) { // Alice
                result = max(result, stones + solveForAlice(piles, 0, i+x, max(M, x)));
            } else { // bob
                result = min(result, solveForAlice(piles, 1, i+x, max(M, x)));
            }
        }

        return t[person][i][M] = result;
    }

    int stoneGameII(vector<int>& piles) { // rec + memo
        n = piles.size();

        // memset(t, -1, sizeof(t));

        return solveForAlice(piles, 1, 0, 1);
    }
};

class Solution {
public:
    map<pair<int, int>, int> mp;

    int solve(vector<int>& arr1, vector<int>& arr2, int idx, int prev) {
        if(idx >= arr1.size()) {
            return 0;
        }

        if(mp.find({idx, prev}) != mp.end()) {
            return mp[{idx, prev}];
        }

        int result1 = 1e9+1;
        if(arr1[idx] > prev) {
            result1 = solve(arr1, arr2, idx+1, arr1[idx]); // no operation
        }

        int result2 = 1e9+1;

        auto it = upper_bound(begin(arr2), end(arr2), prev);

        if(it != end(arr2)) {
            int j = it - begin(arr2);
            //arr1[i] = arr2[j]

            result2 = 1 + solve(arr1, arr2, idx+1, arr2[j]);
        }

        return mp[{idx, prev}] = min(result1, result2);
    }

    int makeArrayIncreasing(vector<int>& arr1, vector<int>& arr2) {
        mp.clear();
        sort(begin(arr2), end(arr2));

        int result = solve(arr1, arr2, 0, INT_MIN);

        if(result == 1e9+1) {
            return -1;
        }

        return result;
    }
};