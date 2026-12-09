#include <iostream>
#include <vector>

using namespace std;

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int N, M;
    cin >> N >> M;
    
    vector<vector<int>> arr1(N, vector<int>(M));
    
    for (int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            cin >> arr1[i][j];
        }
    }
    
    for (int i = 0; i < N; i++) {
        for(int j = 0; j < M; j++) {
            int num;
            cin >> num;
            cout << arr1[i][j] + num << " ";
        }
        cout << "\n";
    }
    
    
    

    return 0;
}