#include <iostream>
#include <vector>
#include <map>

using namespace std;

int checkDistance(string MBTI_1, string MBTI_2) {
    return (MBTI_1[0] != MBTI_2[0]) + (MBTI_1[1] != MBTI_2[1]) + (MBTI_1[2] != MBTI_2[2]) + (MBTI_1[3] != MBTI_2[3]);
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    
    int T;
    cin >> T;
    vector<int> input(T);
    for(int i = 0; i < T; i++) {
        cin >> input[i];
        vector<string> MBTI(input[i]);
        for(int j = 0; j < input[i]; j++) {
            cin >> MBTI[j];
        }
        if(input[i] > 32 || input[i] == 1) {
            cout << "0\n";
        } else if(input[i] == 2) {
            cout << checkDistance(MBTI[0], MBTI[1]) << "\n";
        } else {
            int result = 100;
            for(int j = 0; j < input[i]; j++) {
                for(int k = j+1; k < input[i]; k++) {
                    for(int l = k+1; l < input[i]; l++) {
                        int tmp = 0;
                        tmp += checkDistance(MBTI[j], MBTI[k]);
                        tmp += checkDistance(MBTI[j], MBTI[l]);
                        tmp += checkDistance(MBTI[k], MBTI[l]);
                        if(result > tmp) {
                            result = tmp;
                        }
                    }
                }
            }
            cout << result << "\n";
        }
    }
    
    
    return 0;
}