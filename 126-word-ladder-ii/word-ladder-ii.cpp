class Solution {
public:
    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
          unordered_set<string> dict(wordList.begin(), wordList.end());
        vector<vector<string>> ans;

        // If endWord isn't in wordList, no valid sequence exists.
        if (dict.find(endWord) == dict.end()) {
            return ans;
        }

        // Tracks shortest step count from beginWord to each reachable word.
        unordered_map<string, int> steps;
        queue<string> q;

        q.push(beginWord);
        steps[beginWord] = 1;

        int wordLen = static_cast<int>(beginWord.size());
        bool found = false;

        // Step 1: BFS to find shortest path levels
        while (!q.empty() && !found) {
            int levelSize = static_cast<int>(q.size());
            for (int i = 0; i < levelSize; ++i) {
                string curr = q.front();
                q.pop();
                int currStep = steps[curr];

                string next = curr;
                for (int pos = 0; pos < wordLen; ++pos) {
                    char originalChar = next[pos];
                    for (char ch = 'a'; ch <= 'z'; ++ch) {
                        if (ch == originalChar) continue;
                        next[pos] = ch;

                        if (next == endWord) {
                            found = true;
                        }

                        if (dict.count(next) && steps.find(next) == steps.end()) {
                            steps[next] = currStep + 1;
                            q.push(next);
                        }
                    }
                    next[pos] = originalChar;
                }
            }
        }

        // Step 2: Backtrack from endWord to beginWord using step counts
        if (found) {
            vector<string> path = {endWord};
            dfs(endWord, beginWord, steps, path, ans);
        }

        return ans;
    }

private:
    void dfs(const string& word,
             const string& beginWord,
             unordered_map<string, int>& steps,
             vector<string>& path,
             vector<vector<string>>& ans) {
        if (word == beginWord) {
            vector<string> validSeq(path.rbegin(), path.rend());
            ans.push_back(validSeq);
            return;
        }

        int currStep = steps[word];
        string prev = word;

        for (int pos = 0; pos < static_cast<int>(prev.size()); ++pos) {
            char originalChar = prev[pos];
            for (char ch = 'a'; ch <= 'z'; ++ch) {
                if (ch == originalChar) continue;
                prev[pos] = ch;

                // Only step to words that are one level closer to beginWord
                if (steps.find(prev) != steps.end() && steps[prev] == currStep - 1) {
                    path.push_back(prev);
                    dfs(prev, beginWord, steps, path, ans);
                    path.pop_back();
                }
            }
            prev[pos] = originalChar;
        }
        
    }
};