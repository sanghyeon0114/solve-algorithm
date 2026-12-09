#include <iostream>
#include <vector>

using namespace std;

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    string str;
    cin >> str;
    
    string result;
    
    for(int i = 0; i < str.length(); i++) {
        if((int)str.at(i) >= 65 && (int)str.at(i) <= 90) {
            cout << (char)(str.at(i)+32);   
        } else {
            cout << (char)(str.at(i)-32);  
        }
    }
    
    return 0;
}