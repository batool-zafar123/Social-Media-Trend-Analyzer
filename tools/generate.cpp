// Creates a large sample dataset: ./generate 10000
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    int n = argc > 1 ? std::atoi(argv[1]) : 10000;
    const std::string topics[] = {"ai","cricket","tech","education","music",
                                  "food","travel","gaming","health","news"};
    std::ofstream out("data/posts.csv");
    if (!out) { std::cerr << "Run from the project folder\n"; return 1; }
    std::srand(42);                              // same data for everyone
    auto tag = [&]() {
        int a = std::rand() % 10, b = std::rand() % 10;
        int t = a < b ? a : b;                   // some topics trend more
        int v = std::rand() % 30;                // 300 unique tags
        return v ? topics[t] + std::to_string(v) : topics[t];
    };
    out << "id,user,time,hashtags,likes,comments,shares\n";
    long time = 1797000000;
    for (int i = 1; i <= n; i++) {
        time += std::rand() % 120;
        out << i << ",user" << std::rand() % 500 + 1 << ',' << time << ','
            << tag() << ';' << tag() << ',' << std::rand() % 5000 << ','
            << std::rand() % 500 << ',' << std::rand() % 200 << '\n';
    }
    std::cout << n << " posts written\n";
}
