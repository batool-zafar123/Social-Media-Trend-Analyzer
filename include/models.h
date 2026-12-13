// Shared by everyone: agree on changes before editing
#pragma once
#include <string>

struct Post {
    int id;
    std::string user;
    long time;              // Unix time in seconds
    std::string hashtags;   // separated by ';'
    int likes, comments, shares;
    int engagement() const { return likes + 2 * comments + 3 * shares; }
};

enum class Role { Analyst, Creator, Admin };

struct User {
    std::string name, password;
    Role role;
};
