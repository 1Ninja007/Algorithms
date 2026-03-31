#include <bits/stdc++.h>

class Solution {
    struct node {
        std::string word;
        std::vector<std::string> previous;
        int distance = -1;
    };
    
public:
    std::map<std::string, std::vector<std::string>> graph;
    std::map<std::string, node> nodes;

    std::vector<std::vector<std::string>> findLadders(std::string beginWord, std::string endWord, std::vector<std::string>& wordList) {
        std::unordered_set<std::string> dictionary(wordList.begin(), wordList.end());
        dictionary.insert(beginWord);

        createGraph(dictionary);

        std::vector<std::vector<std::string>> paths;

        if (dictionary.find(endWord) == dictionary.end()) {
            return paths;
        }

        bfs(beginWord, endWord, paths);
        std::vector<std::string> newPath;

        if(!nodes[endWord].previous.empty()) {
            dfs(endWord, beginWord, newPath, paths);
        }

        return paths;
    }

private:
    void bfs(std::string beginWord, std::string endWord, std::vector<std::vector<std::string>>& paths) {
        std::queue<std::string> q;
        q.push(beginWord);
        nodes[beginWord].distance = 0;
        bool found = false;

        while(!q.empty() and !found) {
            int nexts = q.size();

            for(int i = 0; i < nexts; i++) {
                std::string current = q.front();
                q.pop();

                if(current == endWord) {
                    found = true;
                }

                for(const auto& next : graph[current]) {
                    if(nodes[next].distance == -1) {
                        nodes[next].distance = nodes[current].distance + 1;
                        nodes[next].previous.push_back(current);
                        q.push(next);
                    }
                    else if(nodes[next].distance == nodes[current].distance + 1) {
                        nodes[next].previous.push_back(current);
                    }
                }
            }
        }
    }

    void createGraph(std::unordered_set<std::string> dictionary) {
        for(std::string word : dictionary) {
            nodes[word] = {word, {}, -1};
            for(int i = 0; i < word.size(); i++) {
                for(char temp = 'a'; temp <= 'z'; temp++) { 
                    if(temp != word[i]) {
                        std::string toCheck = word;
                        toCheck[i] = temp;

                        if(dictionary.find(toCheck) != dictionary.end()) {
                            graph[word].push_back(toCheck);
                        }
                    }
                }
            }
        }
    }

    void dfs(std::string current, std::string beginWord, std::vector<std::string>& currentPath, std::vector<std::vector<std::string>>& allPaths) {
        currentPath.push_back(current) ;

        if(current == beginWord) {
            std::vector<std::string> correctPath = currentPath;
            std::reverse(correctPath.begin(), correctPath.end());
            
            allPaths.push_back(correctPath);
        } 
        else {
            for(const std::string& prev : nodes[current].previous) {
                dfs(prev, beginWord, currentPath, allPaths);
            }
        }

        currentPath.pop_back();
    }
};