/* Debjyoti Ghosh*/
#pragma GCC optimize("Ofast")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,fma")
#pragma GCC optimize("unroll-loops")
#include<bits/stdc++.h>
#include <shared_mutex>
using namespace std;

#define fastio() ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL)
#define ll long long
#define INF 2e18
#define PI 3.1415926535897932384626
#define mod 998244353
#define f first
#define s second 

double eps = 1e-12;

ll gcd(ll a, ll b) {if (b > a) {return gcd(b, a);} if (b == 0) {return a;} return gcd(b, a % b);}
void google(int t) {cout << "Case #" << t << ": ";}


// Asked by Rippling
/*
Problem Statement: Design a Song Play Analytics System

Design a system to track song plays and generate analytics based on the number of unique listeners per song. Implement the SongAnalytics class with the following methods:

1. SongAnalytics()
Initializes the system.

2. int add_song(string name)
Adds a song to the system, assigns it a unique auto-incrementing ID starting from 1, and returns the assigned ID.

3. void play_song(int song_id, int user_id)
Records a play event for a song by a user.

- If song_id does not exist, output: Error: Song ID <song_id> does not exist. (replace <song_id> with the invalid ID).
- Each user is counted once per song, even if they play it multiple times.

4. void print_analytics()
Prints a summary of all songs sorted by the number of unique listeners in descending order.

- If two songs have the same number of unique listeners, sort them lexicographically by name in ascending order.
- Each line in the output should follow the format: <song_name> (<count> unique listeners).

Example
Input:
add_song("Song A") → returns 1  
add_song("Song B") → returns 2  
add_song("Song C") → returns 3  
play_song(1, 1)  
play_song(1, 2)  
play_song(2, 1)  
play_song(3, 3)  
play_song(3, 3)  
print_analytics()  

Output:
Song A (2 unique listeners)  
Song B (1 unique listeners)  
Song C (1 unique listeners)

Explanation:
"Song A" has 2 unique listeners.
"Song B" and "Song C" both have 1 unique listener. They are sorted lexicographically by name ("Song B" before "Song C").

Note:
Ensure the solution efficiently handles multiple calls to play_song and print_analytics.

Use below when print_analytics() is called frequently
ordered_map<freq, ordered_set<song_name>>
*/

class SongAnalytics
{
public:
    SongAnalytics() : lastId(0) {}

    // O(1) time 
    int add_song(string name)
    {
        songMap[++lastId] = std::move(name);
        return lastId;
    }

    // O(1) avg time as we are using set
    void play_song(int song_id, int user_id)
    {
        if (!songMap.contains(song_id))
        {
            std::cout << "Error: Song ID " << song_id << " does not exist." << std::endl;
            // std::cout << std::format("Error: Song ID {} does not exist.", song_id) <<  std::endl;
            return;
        }

        songUsers[song_id].insert(user_id);
    }

    // O(nlogn) time
    void print_analytics()
    {
        vector<pair<int, string>> songFreq; // freq, song name

        // Iterate on songMap instead to include songs with no listeners till now
        for (const auto& [songId, users] : songUsers)
        {
            int userCount = users.size();
            songFreq.emplace_back(userCount, songMap[songId]);
        }

        std::ranges::sort(songFreq, [&](const pair<int, string>& a, const pair<int,string>& b)
                                        {
                                            if (a.first != b.first)
                                                return a.first > b.first;
                                            return a.second < b.second;
                                        });

        for (const auto& [freq, song] : songFreq)
            std::cout << song << " (" << freq << " unique listeners)" << std::endl;
            // std::cout << std::format("{} ({} unique listeners)", song, freq);
    }

private:
    size_t lastId; // songId counter
    unordered_map<int, string> songMap; // songId -> songName
    unordered_map<int, unordered_set<int>> songUsers; // songId -> unique_users
};



/*
Making the class thread safe :

Best tool: std::shared_mutex (C++17)

std::unique_lock → writers
std::shared_lock → readers

Allows multiple readers concurrently
Writers block readers and writers
This is much better than a single std::mutex.
---
All shared state is protected by a shared mutex.
Writers (add_song, play_song) take exclusive locks.
Analytics uses a shared lock and releases it early before sorting to minimize contention.
*/

class SongAnalyticsThreadSafe
{
public:
    SongAnalyticsThreadSafe() : lastId(0) {}

    int add_song(string name)
    {
        std::unique_lock lock(mtx);   // exclusive
        int id = ++lastId;
        songMap[id] = std::move(name);
        songUsers[id];               // ensure entry exists
        return id;
    }

    void play_song(int song_id, int user_id)
    {
        std::unique_lock lock(mtx);   // exclusive

        if (!songMap.contains(song_id))
        {
            std::cout << "Error: Song ID " << song_id << " does not exist.\n";
            return;
        }

        songUsers[song_id].insert(user_id);
    }

    void print_analytics()
    {
        std::shared_lock lock(mtx);   // shared read lock

        vector<pair<int, string>> songFreq;
        // iterate over songMap to include zero-listener songs
        for (const auto& [songId, name] : songMap)
        {
            int cnt = songUsers[songId].size();
            songFreq.emplace_back(cnt, name);
        }

        lock.unlock(); // release early before sorting

        std::ranges::sort(songFreq, [](auto& a, auto& b) {
            if (a.first != b.first)
                return a.first > b.first;
            return a.second < b.second;
        });

        for (const auto& [freq, song] : songFreq)
            std::cout << song << " (" << freq << " unique listeners)\n";
    }

private:
    size_t lastId;
    unordered_map<int, string> songMap;
    unordered_map<int, unordered_set<int>> songUsers;
    mutable std::shared_mutex mtx;
};


int main()
{
    fastio();

    SongAnalytics sa;
    sa.add_song("Song A");
    sa.add_song("Song B");
    sa.add_song("Song C");

    sa.play_song(1, 1);
    sa.play_song(1, 2);
    sa.play_song(2, 1);
    sa.play_song(3, 3);
    sa.play_song(3, 3);

    sa.print_analytics();

    return 0;
}
