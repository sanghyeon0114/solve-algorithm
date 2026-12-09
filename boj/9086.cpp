#include <iostream>
#include <vector>

using namespace std;

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    int T;
    cin >> T;
    
    for(int i = 0; i < T; i++) {
        string str;
        cin >> str;
        cout << str.at(0) << str.at(str.size()-1) << "\n";
    }
    
    return 0;
}