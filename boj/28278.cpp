#include <iostream>
#include <vector>
#include <stack>

using namespace std;

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    stack<int> s;
    
    int N;
    cin >> N;
    
    for(int i = 0; i < N; i++) {
        int command;
        cin >> command;
        if(command == 1) {
            int num;
            cin >> num;
            s.push(num);
        } else if(command == 2) {
            if(s.empty()) {
                cout << "-1\n";
            } else {
                cout << s.top() << "\n";
                s.pop();
            }
        } else if(command == 3) {
            cout << s.size() << "\n";
        } else if(command == 4) {
            cout << (int)(s.empty()) << "\n";
        } else if(command == 5) {
            if(s.empty()) {
                cout << "-1\n";
            } else {
                cout << s.top() << "\n";
            }
        }
    }
    
    return 0;
}