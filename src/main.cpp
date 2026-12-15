
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <ctime>
#include "../include/Post.h"
#include "../include/HashtagGraph.h"

using namespace std;
struct HashtagAnalytics
{
    string hashtag;
    int postCount = 0;

    int totalLikes = 0;
    int totalComments = 0;
    int totalShares = 0;
    int totalEngagement = 0;

    double avgLikes = 0;
    double avgComments = 0;
    double avgShares = 0;
    double avgEngagement = 0;
};
// Convert Unix timestamp into readable date/time
string convertTimestamp(long long timestamp)
{
    time_t rawTime = static_cast<time_t>(timestamp);

    tm* timeInfo = gmtime(&rawTime);

    char buffer[25];

    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeInfo);

    return string(buffer);
}

// Remove duplicate hashtags from one post
void removeDuplicateHashtags(vector<string>& hashtags)
{
    vector<string> uniqueTags;

    for (int i = 0; i < hashtags.size(); i++)
    {
        bool found = false;

        for (int j = 0; j < uniqueTags.size(); j++)
        {
            if (hashtags[i] == uniqueTags[j])
            {
                found = true;
                break;
            }
        }

        if (!found)
        {
            uniqueTags.push_back(hashtags[i]);
        }
    }

    hashtags = uniqueTags;
}

// Split hashtags separated by commas or spaces

vector<string> splitHashtags(string input)
{
    vector<string> hashtags;
    string tag;
    stringstream ss(input);

    // Your original data uses semicolons
    while (getline(ss, tag, ';'))
    {
        // Remove leading and trailing spaces
        size_t start = tag.find_first_not_of(" \t");
        size_t end = tag.find_last_not_of(" \t");

        if (start != string::npos)
        {
            tag = tag.substr(start, end - start + 1);

            if (!tag.empty())
            {
                hashtags.push_back(tag);
            }
        }
    }

    return hashtags;
}


// Read original CSV
vector<Post> readCSV(string filename)
{
    vector<Post> posts;

    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Error opening input CSV!" << endl;
        return posts;
    }

    string line;

    // Skip header
    getline(file, line);

    while (getline(file, line))
    {
        stringstream ss(line);
        string field;

        Post p;

        getline(ss, p.id, ',');
        getline(ss, p.user, ',');
        getline(ss, field, ',');

        p.timestamp = stoll(field);

        getline(ss, field, ',');

        p.hashtags = splitHashtags(field);

        getline(ss, field, ',');
        p.likes = stoi(field);

        getline(ss, field, ',');
        p.comments = stoi(field);

        getline(ss, field, ',');
        p.shares = stoi(field);

        // Cleaning
        removeDuplicateHashtags(p.hashtags);

        p.datetime = convertTimestamp(p.timestamp);

        p.engagement = p.likes + p.comments + p.shares;

        posts.push_back(p);
    }

    file.close();

    return posts;
}

// Generate cleaned posts CSV
void generateCleanCSV(vector<Post>& posts)
{
    ofstream file("data/processed_data/posts_clean.csv");

    if (!file.is_open())
    {
        cout << "Error creating posts_clean.csv!" << endl;
        return;
    }

    file << "id,user,datetime,hashtags,likes,comments,shares,engagement\n";

    for (int i = 0; i < posts.size(); i++)
    {
        file << posts[i].id << ","
             << posts[i].user << ","
             << posts[i].datetime << ",\"";

        for (int j = 0; j < posts[i].hashtags.size(); j++)
        {
            file << posts[i].hashtags[j];

            if (j < posts[i].hashtags.size() - 1)
                file << ";";
        }

        file << "\","
             << posts[i].likes << ","
             << posts[i].comments << ","
             << posts[i].shares << ","
             << posts[i].engagement << "\n";
    }

    file.close();

    cout << "posts_clean.csv generated successfully!" << endl;
}

// Generate post-hashtags CSV
void generateHashtagCSV(vector<Post>& posts)
{
    ofstream file("data/processed_data/post_hashtags.csv");

    if (!file.is_open())
    {
        cout << "Error creating post_hashtags.csv!" << endl;
        return;
    }

    file << "post_id,hashtag\n";

    for (int i = 0; i < posts.size(); i++)
    {
        for (int j = 0; j < posts[i].hashtags.size(); j++)
        {
            file << posts[i].id << ","
                 << posts[i].hashtags[j] << "\n";
        }
    }

    file.close();

    cout << "post_hashtags.csv generated successfully!" << endl;
}

// Generate hashtag analytics CSV
void generateHashtagAnalyticsCSV(vector<Post>& posts)
{
    vector<HashtagAnalytics> analytics;

    // Find unique hashtags and calculate totals
    for (int i = 0; i < posts.size(); i++)
    {
        for (int j = 0; j < posts[i].hashtags.size(); j++)
        {
            string currentTag = posts[i].hashtags[j];

            int index = -1;

            // Check if hashtag already exists
            for (int k = 0; k < analytics.size(); k++)
            {
                if (analytics[k].hashtag == currentTag)
                {
                    index = k;
                    break;
                }
            }

            // If hashtag is new, add it
            if (index == -1)
            {
                HashtagAnalytics h;
                h.hashtag = currentTag;

                analytics.push_back(h);

                index = analytics.size() - 1;
            }

            // Update statistics using the current post
            analytics[index].postCount++;

            analytics[index].totalLikes += posts[i].likes;
            analytics[index].totalComments += posts[i].comments;
            analytics[index].totalShares += posts[i].shares;
            analytics[index].totalEngagement += posts[i].engagement;
        }
    }

    // Calculate averages
    for (int i = 0; i < analytics.size(); i++)
    {
        analytics[i].avgLikes =
            (double)analytics[i].totalLikes / analytics[i].postCount;

        analytics[i].avgComments =
            (double)analytics[i].totalComments / analytics[i].postCount;

        analytics[i].avgShares =
            (double)analytics[i].totalShares / analytics[i].postCount;

        analytics[i].avgEngagement =
            (double)analytics[i].totalEngagement / analytics[i].postCount;
    }

    // Write results to CSV
    ofstream file("data/processed_data/hashtag_analytics.csv");

    if (!file.is_open())
    {
        cout << "Error creating hashtag_analytics.csv!" << endl;
        return;
    }

    file << "hashtag,post_count,total_likes,total_comments,total_shares,"
         << "avg_likes,avg_comments,avg_shares,avg_engagement\n";

    for (int i = 0; i < analytics.size(); i++)
    {
        file << analytics[i].hashtag << ","
             << analytics[i].postCount << ","
             << analytics[i].totalLikes << ","
             << analytics[i].totalComments << ","
             << analytics[i].totalShares << ","
             << analytics[i].avgLikes << ","
             << analytics[i].avgComments << ","
             << analytics[i].avgShares << ","
             << analytics[i].avgEngagement << "\n";
    }

    file.close();

    cout << "hashtag_analytics.csv generated successfully!" << endl;
}

int main()
{
    vector<Post> posts;

    // Read original dataset
   posts = readCSV("data/raw_data/posts.csv");

    if (posts.empty())
    {
        cout << "No posts were loaded. Check the file path." << endl;
        return 1;
    }

    cout << "Total posts loaded: " << posts.size() << endl;
    int uniqueIDs = 0;

for (int i = 0; i < posts.size(); i++)
{
    bool duplicate = false;

    for (int j = 0; j < i; j++)
    {
        if (posts[i].id == posts[j].id)
        {
            duplicate = true;
            break;
        }
    }

    if (!duplicate)
        uniqueIDs++;
}

cout << "Unique Post IDs: " << uniqueIDs << endl;
    // Construct Post Graph
PostGraph graph(posts.size());

graph.buildGraph(posts);
graph.showTopConnectedPosts(posts, 10);
graph.dijkstra(0, 10);

// Test BFS and DFS
if (posts.size() > 0)
{
    graph.BFS(0);
    graph.DFS(0);
}

    // Generate output files
    generateCleanCSV(posts);
    generateHashtagCSV(posts);
    generateHashtagAnalyticsCSV(posts);

    cout << "\nData processing completed!" << endl;

    return 0;
}