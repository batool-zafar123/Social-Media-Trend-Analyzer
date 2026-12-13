
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <ctime>

using namespace std;

// Structure to store each post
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
    ofstream file("../data/posts_clean.csv");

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
    ofstream file("../data/post_hashtags.csv");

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

int main()
{
    vector<Post> posts;

    // Read original dataset
    posts = readCSV("../data/posts.csv");

    if (posts.empty())
    {
        cout << "No posts were loaded. Check the file path." << endl;
        return 1;
    }

    cout << "Total posts loaded: " << posts.size() << endl;

    // Generate output files
    generateCleanCSV(posts);
    generateHashtagCSV(posts);

    cout << "\nData processing completed!" << endl;

    return 0;
}
