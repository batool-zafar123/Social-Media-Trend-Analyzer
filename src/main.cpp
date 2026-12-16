#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <ctime>
#include "../include/Post.h"
#include "../include/HashtagGraph.h"
#include "../include/DataStructures.h"
#include "../include/TrendAnalyzer.h"

using namespace std;

// ---- File paths (program is run from the src/ folder) ----
const string RAW_CSV       = "../data/raw_data/posts.csv";
const string CLEAN_CSV     = "../data/processed_data/posts_clean.csv";
const string HASHTAGS_CSV  = "../data/processed_data/post_hashtags.csv";
const string ANALYTICS_CSV = "../data/processed_data/hashtag_analytics.csv";

string convertTimestamp(long long timestamp)
{
    time_t rawTime = static_cast<time_t>(timestamp);
    tm* timeInfo = gmtime(&rawTime);
    char buffer[25];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeInfo);
    return string(buffer);
}

void removeDuplicateHashtags(vector<string>& hashtags)
{
    vector<string> uniqueTags;
    for (int i = 0; i < hashtags.size(); i++)
    {
        bool found = false;
        for (int j = 0; j < uniqueTags.size(); j++)
            if (hashtags[i] == uniqueTags[j]) { found = true; break; }
        if (!found) uniqueTags.push_back(hashtags[i]);
    }
    hashtags = uniqueTags;
}

vector<string> splitHashtags(string input)
{
    vector<string> hashtags;
    string tag;
    stringstream ss(input);
    while (getline(ss, tag, ';'))
    {
        size_t start = tag.find_first_not_of(" \t");
        size_t end = tag.find_last_not_of(" \t");
        if (start != string::npos)
        {
            tag = tag.substr(start, end - start + 1);
            if (!tag.empty()) hashtags.push_back(tag);
        }
    }
    return hashtags;
}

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
        removeDuplicateHashtags(p.hashtags);
        p.datetime = convertTimestamp(p.timestamp);
        p.engagement = p.likes + p.comments + p.shares;
        posts.push_back(p);
    }
    file.close();
    return posts;
}

void generateCleanCSV(const vector<Post>& posts, const string& filename)
{
    ofstream file(filename);
    if (!file.is_open())
    {
        cout << "Error creating " << filename << "!" << endl;
        return;
    }

    file << "id,user,datetime,hashtags,likes,comments,shares,engagement\n";

    for (int i = 0; i < posts.size(); i++)
    {
        file << posts[i].id << "," << posts[i].user << ","
             << posts[i].datetime << ",\"";

        for (int j = 0; j < posts[i].hashtags.size(); j++)
        {
            file << posts[i].hashtags[j];
            if (j < posts[i].hashtags.size() - 1)
                file << ";";
        }

        file << "\"," << posts[i].likes << "," << posts[i].comments << ","
             << posts[i].shares << "," << posts[i].engagement << "\n";
    }

    file.close();
    cout << filename << " generated successfully!" << endl;
}

void generateHashtagCSV(const vector<Post>& posts, const string& filename)
{
    ofstream file(filename);
    if (!file.is_open())
    {
        cout << "Error creating " << filename << "!" << endl;
        return;
    }

    file << "post_id,hashtag\n";

    for (int i = 0; i < posts.size(); i++)
        for (int j = 0; j < posts[i].hashtags.size(); j++)
            file << posts[i].id << "," << posts[i].hashtags[j] << "\n";

    file.close();
    cout << filename << " generated successfully!" << endl;
}

void printStats(const HashtagStats& h, int rank)
{
    cout << rank << ". " << h.hashtag
         << " | posts: " << h.postCount
         << " | engagement: " << h.totalEngagement
         << " | avg: " << h.avgEngagement << endl;
}

bool readInt(int& value)
{
    if (cin >> value)
        return true;

    cin.clear();
    cin.ignore(10000, '\n');
    return false;
}

void showTop(TrendAnalyzer& analyzer, SortKey key)
{
    int k;
    cout << "How many hashtags? ";
    if (!readInt(k) || k <= 0)
    {
        cout << "Please enter a positive number." << endl;
        return;
    }

    vector<HashtagStats> top = analyzer.topK(k, key);
    for (int i = 0; i < (int)top.size(); i++)
        printStats(top[i], i + 1);
}

// Post id (as typed by the user) -> node number used by the graph
int askPost(const HashMap<int>& idIndex, const string& label)
{
    string id;
    cout << label;
    cin >> id;
    int* node = idIndex.find(id);
    if (node == nullptr)
    {
        cout << "Post not found." << endl;
        return -1;
    }
    return *node;
}

int main()
{
    vector<Post> posts = readCSV(RAW_CSV);
    if (posts.empty())
    {
        cout << "No posts were loaded. Check the file path." << endl;
        return 1;
    }
    cout << "Total posts loaded: " << posts.size() << endl;

    TrendAnalyzer analyzer;
    analyzer.analyze(posts);
    cout << "Unique hashtags: " << analyzer.uniqueHashtags() << endl;

    generateCleanCSV(posts, CLEAN_CSV);
    generateHashtagCSV(posts, HASHTAGS_CSV);
    analyzer.writeCSV(ANALYTICS_CSV);

    // Hash map: post id -> node number in the graph
    HashMap<int> idIndex;
    for (int i = 0; i < (int)posts.size(); i++)
        idIndex.getOrCreate(posts[i].id) = i;

    PostGraph graph(posts.size());
    graph.buildGraph(posts);

    int choice = -1;
    do
    {
        cout << "\n===== Social Media Trend Analyzer =====\n"
             << "--- Hashtag trends ---\n"
             << "1. Top K hashtags by total engagement\n"
             << "2. Top K hashtags by number of posts\n"
             << "3. Top K hashtags by average engagement\n"
             << "4. Search a hashtag\n"
             << "5. Save full ranking to CSV\n"
             << "--- Post graph ---\n"
             << "6. BFS / DFS from a post\n"
             << "7. Most connected posts\n"
             << "8. Strongest path between two posts (Dijkstra)\n"
             << "0. Exit\nChoice: ";

        if (!readInt(choice))
        {
            cout << "Invalid input. Please enter a number from 0 to 8." << endl;
            choice = -1;
            continue;
        }

        if (choice == 1) showTop(analyzer, BY_ENGAGEMENT);
        else if (choice == 2) showTop(analyzer, BY_POSTS);
        else if (choice == 3) showTop(analyzer, BY_AVG_ENGAGEMENT);
        else if (choice == 4)
        {
            string tag;
            cout << "Enter hashtag: ";
            cin >> tag;
            HashtagStats h;
            if (analyzer.search(tag, h)) printStats(h, 1);
            else cout << "Hashtag not found." << endl;
        }
        else if (choice == 5)
            analyzer.writeCSV(ANALYTICS_CSV);
        else if (choice == 6)
        {
            int node = askPost(idIndex, "Start from post id: ");
            if (node >= 0)
            {
                graph.BFS(node, posts);
                graph.DFS(node, posts);
            }
        }
        else if (choice == 7)
        {
            int k;
            cout << "How many posts? ";
            if (!readInt(k) || k <= 0)
            {
                cout << "Please enter a positive number." << endl;
                continue;
            }
            graph.showTopConnectedPosts(posts, k);
        }
        else if (choice == 8)
        {
            int a = askPost(idIndex, "From post id: ");
            int b = (a >= 0) ? askPost(idIndex, "To post id: ") : -1;
            if (a >= 0 && b >= 0) graph.dijkstra(a, b, posts);
        }
        else if (choice != 0)
        {
            cout << "Invalid choice. Please enter a number from 0 to 8." << endl;
        }
    } while (choice != 0);

    return 0;
}
