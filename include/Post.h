
#ifndef POST_H
#define POST_H

#include <string>
#include <vector>

using namespace std;

struct Post
{
    string id;
    string user;
    long long timestamp;
    string datetime;
    vector<string> hashtags;

    int likes;
    int comments;
    int shares;
    int engagement;
};

#endif
