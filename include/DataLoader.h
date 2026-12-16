#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include <string>
#include <vector>
#include "Post.h"

using namespace std;

class DataLoader
{
private:
    string convertTimestamp(long long timestamp) const;
    void removeDuplicateHashtags(vector<string>& hashtags) const;
    vector<string> splitHashtags(const string& input) const;

public:
    vector<Post> readCSV(const string& filename) const;
    void generateCleanCSV(const vector<Post>& posts, const string& filename) const;
    void generateHashtagCSV(const vector<Post>& posts, const string& filename) const;
};

#endif
