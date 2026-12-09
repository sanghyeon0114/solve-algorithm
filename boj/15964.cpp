#include <iostream>
#include <vector>
#include <map>

using namespace std;

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    long long A, B;
    cin >> A >> B;
    
    long long result = A*A-B*B;
    
    cout << result << "\n";
    
    return 0;
}