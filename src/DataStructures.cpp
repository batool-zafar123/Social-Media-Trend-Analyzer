#include "../include/DataStructures.h"

// djb2 string hash
unsigned long hashString(const string& s)
{
    unsigned long h = 5381;
    for (size_t i = 0; i < s.size(); i++)
        h = ((h << 5) + h) + (unsigned char)s[i];
    return h;
}
