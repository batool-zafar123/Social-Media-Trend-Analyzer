#include <iostream>
#include <fstream>
#include "../include/TrendAnalyzer.h"

using namespace std;

static double keyValue(const HashtagStats& h, SortKey key)
{
    if (key == BY_POSTS)      return h.postCount;
    if (key == BY_ENGAGEMENT) return (double)h.totalEngagement;
    return h.avgEngagement;
}

// "a ranks lower than b" (ties broken by name so output is deterministic)
struct LowerRank
{
    SortKey key;
    bool operator()(const HashtagStats& a, const HashtagStats& b) const
    {
        double x = keyValue(a, key), y = keyValue(b, key);
        if (x != y) return x < y;
        return a.hashtag > b.hashtag;
    }
};

// "a ranks higher than b" (used for descending merge sort)
struct HigherRank
{
    SortKey key;
    bool operator()(const HashtagStats& a, const HashtagStats& b) const
    {
        return LowerRank{key}(b, a);
    }
};

void TrendAnalyzer::analyze(const vector<Post>& posts)
{
    for (size_t i = 0; i < posts.size(); i++)
    {
        for (size_t j = 0; j < posts[i].hashtags.size(); j++)
        {
            HashtagStats& h = stats.getOrCreate(posts[i].hashtags[j]);
            h.hashtag = posts[i].hashtags[j];
            h.postCount++;
            h.totalLikes += posts[i].likes;
            h.totalComments += posts[i].comments;
            h.totalShares += posts[i].shares;
            h.totalEngagement += posts[i].engagement;
            h.avgEngagement = (double)h.totalEngagement / h.postCount;
        }
    }
}

vector<HashtagStats> TrendAnalyzer::toVector() const
{
    vector<HashtagStats> all;
    stats.forEach([&](const string&, const HashtagStats& h) { all.push_back(h); });
    return all;
}

vector<HashtagStats> TrendAnalyzer::topK(int k, SortKey key) const
{
    MinHeap<HashtagStats, LowerRank> heap(LowerRank{key});

    // Keep only the best K seen so far; the weakest of them sits on top
    stats.forEach([&](const string&, const HashtagStats& h)
    {
        heap.push(h);
        if (heap.size() > k)
            heap.pop();
    });

    // Popping gives weakest -> strongest, so fill the result from the back
    vector<HashtagStats> result(heap.size());
    for (int i = (int)result.size() - 1; i >= 0; i--)
        result[i] = heap.pop();

    return result;
}

vector<HashtagStats> TrendAnalyzer::fullRanking(SortKey key) const
{
    vector<HashtagStats> all = toVector();
    mergeSort(all, HigherRank{key});
    return all;
}

bool TrendAnalyzer::search(const string& hashtag, HashtagStats& out) const
{
    HashtagStats* p = stats.find(hashtag);
    if (p == nullptr) return false;
    out = *p;
    return true;
}

void TrendAnalyzer::writeCSV(const string& filename) const
{
    ofstream file(filename);
    if (!file.is_open())
    {
        cout << "Error creating " << filename << "!" << endl;
        return;
    }

    file << "hashtag,post_count,total_likes,total_comments,total_shares,"
         << "total_engagement,avg_engagement\n";

    vector<HashtagStats> ranked = fullRanking(BY_ENGAGEMENT);
    for (size_t i = 0; i < ranked.size(); i++)
    {
        file << ranked[i].hashtag << "," << ranked[i].postCount << ","
             << ranked[i].totalLikes << "," << ranked[i].totalComments << ","
             << ranked[i].totalShares << "," << ranked[i].totalEngagement << ","
             << ranked[i].avgEngagement << "\n";
    }
    file.close();
    cout << filename << " generated successfully!" << endl;
}
