#ifndef POST_GRAPH_H
#define POST_GRAPH_H

#include <limits>
#include <algorithm>
#include "Post.h"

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

        for (size_t i = 0; i < posts.size(); i++)
        {
            for (size_t j = 0; j < posts[i].hashtags.size(); j++)
            {
                hashtagPosts[posts[i].hashtags[j]].push_back((int)i);
            }
        }

        // Find pairs of posts sharing hashtags
        for (auto it = hashtagPosts.begin();
             it != hashtagPosts.end(); it++)
        {
            vector<int>& list = it->second;

            for (size_t i = 0; i < list.size(); i++)
            {
                for (size_t j = i + 1; j < list.size(); j++)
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
    void BFS(int start, const vector<Post>& posts, int maxPrint = 25)
    {
        if (start < 0 || start >= nodes)
            return;

        vector<bool> visited(nodes, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        int visitedCount = 0;
        cout << "\nBFS Traversal (first " << maxPrint << " posts): ";

        while (!q.empty())
        {
            int current = q.front();
            q.pop();

            if (visitedCount < maxPrint)
                cout << posts[current].id << " ";
            visitedCount++;

            for (size_t i = 0; i < adj[current].size(); i++)
            {
                int neighbour = adj[current][i].first;

                if (!visited[neighbour])
                {
                    visited[neighbour] = true;
                    q.push(neighbour);
                }
            }
        }

        if (visitedCount > maxPrint)
            cout << "... (total reachable: " << visitedCount << ")";
        cout << endl;
    }

    // Depth First Search
    void DFS(int start, const vector<Post>& posts, int maxPrint = 25)
    {
        if (start < 0 || start >= nodes)
            return;

        vector<bool> visited(nodes, false);
        stack<int> st;

        st.push(start);

        int visitedCount = 0;
        cout << "\nDFS Traversal (first " << maxPrint << " posts): ";

        while (!st.empty())
        {
            int current = st.top();
            st.pop();

            if (visited[current])
                continue;

            visited[current] = true;

            if (visitedCount < maxPrint)
                cout << posts[current].id << " ";
            visitedCount++;

            for (int i = (int)adj[current].size() - 1; i >= 0; i--)
            {
                int neighbour = adj[current][i].first;

                if (!visited[neighbour])
                    st.push(neighbour);
            }
        }

        if (visitedCount > maxPrint)
            cout << "... (total reachable: " << visitedCount << ")";
        cout << endl;
    }

    void showTopConnectedPosts(vector<Post>& posts, int topN)
    {
        if (topN <= 0)
        {
            cout << "Please enter a positive number." << endl;
            return;
        }

        vector<pair<int, int>> degreeList;

        // Calculate degree of every post
        for (int i = 0; i < nodes; i++)
        {
            int degree = (int)adj[i].size();
            degreeList.push_back({degree, i});
        }

        // Sort posts by degree (highest first)
        sort(degreeList.begin(), degreeList.end(),
             greater<pair<int, int>>());

        if (topN > nodes)
            topN = nodes;

        cout << "\nTop " << topN << " Connected Posts:\n";

        for (int i = 0; i < topN; i++)
        {
            int degree = degreeList[i].first;
            int index = degreeList[i].second;

            cout << "Post ID: " << posts[index].id
                 << " | Connections: " << degree << endl;
        }
    }

    void dijkstra(int start, int destination, const vector<Post>& posts)
    {
        if (start < 0 || start >= nodes ||
            destination < 0 || destination >= nodes)
            return;

        vector<double> distance(nodes, numeric_limits<double>::max());
        vector<int> parent(nodes, -1);
        vector<bool> visited(nodes, false);

        priority_queue<
            pair<double, int>,
            vector<pair<double, int>>,
            greater<pair<double, int>>
        > pq;

        distance[start] = 0;
        pq.push({0, start});

        while (!pq.empty())
        {
            int current = pq.top().second;
            pq.pop();

            if (visited[current])
                continue;

            visited[current] = true;

            for (size_t i = 0; i < adj[current].size(); i++)
            {
                int neighbour = adj[current][i].first;
                int weight = adj[current][i].second;

                double cost = 1.0 / weight;

                if (distance[current] + cost < distance[neighbour])
                {
                    distance[neighbour] = distance[current] + cost;
                    parent[neighbour] = current;

                    pq.push({distance[neighbour], neighbour});
                }
            }
        }

        if (distance[destination] == numeric_limits<double>::max())
        {
            cout << "\nNo path exists between these posts.\n";
            return;
        }

        vector<int> path;
        int current = destination;

        while (current != -1)
        {
            path.push_back(current);
            current = parent[current];
        }

        cout << "\nShortest path: ";

        for (int i = (int)path.size() - 1; i >= 0; i--)
        {
            cout << posts[path[i]].id;

            if (i > 0)
                cout << " -> ";
        }

        cout << "\nTotal path cost: " << distance[destination] << endl;
    }
    int getNodeCount()
    {
        return nodes;
    }
};

#endif
