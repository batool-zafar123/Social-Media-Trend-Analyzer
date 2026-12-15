
#include <algorithm>
#include "Post.h"
#ifndef POST_GRAPH_H
#define POST_GRAPH_H

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <map>
#include <unordered_map>
#include <string>

using namespace std;

class PostGraph
{
private:
    // Each index represents a post node
    vector<vector<pair<int, int>>> adj;

    int nodes;

public:

    PostGraph(int n)
    {
        nodes = n;
        adj.resize(n);
    }

    // Build connections using shared hashtags
    void buildGraph(vector<Post>& posts)
    {
        map<pair<int, int>, int> weights;

        // Hashtag -> list of posts containing it
        unordered_map<string, vector<int>> hashtagPosts;

        for (int i = 0; i < posts.size(); i++)
        {
            for (int j = 0; j < posts[i].hashtags.size(); j++)
            {
                hashtagPosts[posts[i].hashtags[j]].push_back(i);
            }
        }

        // Find pairs of posts sharing hashtags
        for (auto it = hashtagPosts.begin();
             it != hashtagPosts.end(); it++)
        {
            vector<int>& list = it->second;

            for (int i = 0; i < list.size(); i++)
            {
                for (int j = i + 1; j < list.size(); j++)
                {
                    int u = list[i];
                    int v = list[j];

                    weights[{u, v}]++;
                }
            }
        }

        // Create adjacency list
        for (auto it = weights.begin();
             it != weights.end(); it++)
        {
            int u = it->first.first;
            int v = it->first.second;
            int weight = it->second;

            adj[u].push_back({v, weight});
            adj[v].push_back({u, weight});
        }

        cout << "\nGraph constructed successfully!";
        cout << "\nTotal nodes: " << nodes;
        cout << "\nTotal edges: " << weights.size() << endl;
    }

    // Breadth First Search
    void BFS(int start)
    {
        if (start < 0 || start >= nodes)
            return;

        vector<bool> visited(nodes, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "\nBFS Traversal: ";

        while (!q.empty())
        {
            int current = q.front();
            q.pop();

            cout << current << " ";

            for (int i = 0; i < adj[current].size(); i++)
            {
                int neighbour = adj[current][i].first;

                if (!visited[neighbour])
                {
                    visited[neighbour] = true;
                    q.push(neighbour);
                }
            }
        }

        cout << endl;
    }

    // Depth First Search
    void DFS(int start)
    {
        if (start < 0 || start >= nodes)
            return;

        vector<bool> visited(nodes, false);
        stack<int> st;

        st.push(start);

        cout << "\nDFS Traversal: ";

        while (!st.empty())
        {
            int current = st.top();
            st.pop();

            if (visited[current])
                continue;

            visited[current] = true;

            cout << current << " ";

            for (int i = adj[current].size() - 1; i >= 0; i--)
            {
                int neighbour = adj[current][i].first;

                if (!visited[neighbour])
                    st.push(neighbour);
            }
        }

        cout << endl;
    }
void showTopConnectedPosts(vector<Post>& posts, int topN)
{
    vector<pair<int, int>> degreeList;

    // Calculate degree of every post
    for (int i = 0; i < nodes; i++)
    {
        int degree = adj[i].size();

        degreeList.push_back({degree, i});
    }

    // Sort posts by degree (highest first)
    sort(degreeList.begin(), degreeList.end(),
         greater<pair<int, int>>());

    cout << "\nTop " << topN << " Connected Posts:\n";

    if (topN > nodes)
        topN = nodes;

    for (int i = 0; i < topN; i++)
    {
        int degree = degreeList[i].first;
        int index = degreeList[i].second;

        cout << "Post ID: " << posts[index].id
             << " | Connections: " << degree << endl;
    }
}
    int getNodeCount()
    {
        return nodes;
    }
};

#endif
