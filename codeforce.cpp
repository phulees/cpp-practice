#include <iostream>
#include <vector>
#include <queue>

struct Edg
{
    /* data */
};




int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int s, v1, v2, t1, t2;
    std::cin >> s >> v1 >> v2 >> t1 >> t2;

    int sum1 = t1 + s * v1 + t1, sum2 = t2 + s * v2 + t2;

    if (sum1 < sum2) std::cout << "First";
    else if (sum2 < sum1) std::cout << "Second";
    else std::cout << "Friendship";

    return 0;
}