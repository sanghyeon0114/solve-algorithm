#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int N;
    cin >> N;

    int result = 1;
    for (int i = 2; i <= N; i++) {
        result *= i;
    }
    cout << result << "\n";

    return 0;
}