# Social Media Trend Analyzer

A C++ console application that reads 10,000 simulated social media posts, cleans the data, ranks trending hashtags, and connects posts that share hashtags into a network so you can explore how they relate.

## What the Program Does

When you run it, the program automatically:
1. Loads raw posts from `data/raw_data/posts.csv` (10,000 posts, 500 users, 300 unique hashtags).
2. Cleans timestamps, removes duplicate hashtags per post, and calculates each post's **engagement** (`likes + comments + shares`).
3. Saves three processed CSV files inside `data/processed_data/`:
   - `posts_clean.csv` — cleaned posts with readable dates and engagement totals
   - `post_hashtags.csv` — one row per `(post_id, hashtag)` pair
   - `hashtag_analytics.csv` — every hashtag ranked by total engagement
4. Builds a post connection network (two posts are connected if they share at least one hashtag).

Then it opens an interactive menu:

### Hashtag Trends
1. **Top K hashtags by total engagement** — hashtags with the highest combined likes, comments, and shares.
2. **Top K hashtags by number of posts** — hashtags used in the most posts.
3. **Top K hashtags by average engagement** — hashtags that perform best per post.
4. **Search a hashtag** — look up exact stats for any hashtag (e.g., `ai3`, `cricket`).
5. **Save full ranking to CSV** — exports all hashtags sorted from highest to lowest engagement.

### Post Network (Graph)
6. **BFS / DFS from a post** — starts at one post and walks through connected posts (shows the first 25 visited posts and total reachable).
7. **Most connected posts** — lists posts that share hashtags with the highest number of other posts.
8. **Strongest path between two posts (Dijkstra)** — finds the strongest chain of shared-hashtag posts connecting Post A to Post B (more shared hashtags = stronger link).

## Data Structures Used (Plain English)

| Structure | Where | What it does | Speed |
|---|---|---|---|
| **Hash Map** | `DataStructures.h/.cpp` | Like a dictionary: finds a hashtag's stats or a post by ID almost instantly | `O(1)` average |
| **Min-Heap** | `DataStructures.h` | Keeps only the Top K hashtags without sorting the whole list | `O(U log K)` |
| **Merge Sort** | `DataStructures.h` | Sorts all hashtags from highest to lowest when exporting to CSV | `O(U log U)` |
| **Graph (Adjacency List)** | `HashtagGraph.h` | Connects posts that share hashtags; edge weight = number of shared hashtags | `O(V + E)` space |
| **BFS & DFS** | `HashtagGraph.h` | Explores connected posts level-by-level (BFS) or branch-by-branch (DFS) | `O(V + E)` |
| **Dijkstra's Algorithm** | `HashtagGraph.h` | Finds the strongest path between two posts using `cost = 1 / shared_hashtags` | `O((V + E) log V)` |

## Folder Structure

```text
Social-Media-Trend-Analyzer/
├── data/
│   ├── raw_data/posts.csv              # Original 10,000 synthetic posts
│   └── processed_data/                 # Generated cleaned & ranked CSVs
├── include/
│   ├── Post.h                          # Post data structure
│   ├── DataStructures.h                # Custom HashMap, MinHeap, MergeSort
│   ├── TrendAnalyzer.h                 # Hashtag stats & ranking
│   ├── HashtagGraph.h                  # Post network, BFS, DFS, Dijkstra
│   └── DataLoader.h                    # CSV loading/saving interface
├── src/
│   ├── main.cpp                        # Entry point and interactive menu
│   ├── DataStructures.cpp              # Hash function implementation
│   └── TrendAnalyzer.cpp               # Hashtag trend analysis logic
├── analysis.ipynb                      # Quick Python/pandas dataset check
└── README.md
```

## How to Build & Run

Compile from the project root folder:

```bash
g++ -std=c++17 -Wall -Iinclude src/DataStructures.cpp src/TrendAnalyzer.cpp src/main.cpp -o src/trend
```

Run from inside the `src/` folder (the program reads `../data/raw_data/posts.csv`):

```bash
cd src
./trend
```

*(On Windows PowerShell, run `.\trend.exe`.)*
