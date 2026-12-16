#ifndef TREND_ANALYZER_H
#define TREND_ANALYZER_H

#include <string>
#include <vector>
#include "Post.h"
#include "DataStructures.h"

using namespace std;

struct HashtagStats
{
    string hashtag;
    int postCount = 0;
    long long totalLikes = 0;
    long long totalComments = 0;
    long long totalShares = 0;
    long long totalEngagement = 0;
    double avgEngagement = 0;
};

enum SortKey { BY_POSTS, BY_ENGAGEMENT, BY_AVG_ENGAGEMENT };

class TrendAnalyzer
{
private:
    HashMap<HashtagStats> stats;   // hashtag -> statistics

    vector<HashtagStats> toVector() const;

public:
    // Count posts/likes/comments/shares per hashtag using the hash map
    void analyze(const vector<Post>& posts);

    // Top K hashtags using a min-heap of size K: O(U log K)
    vector<HashtagStats> topK(int k, SortKey key) const;

    // All hashtags ranked using merge sort: O(U log U)
    vector<HashtagStats> fullRanking(SortKey key) const;

    // Hash map lookup: O(1) average
    bool search(const string& hashtag, HashtagStats& out) const;

    int uniqueHashtags() const { return stats.size(); }

    void writeCSV(const string& filename) const;
};

#endif
