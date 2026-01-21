#include <iostream>
#include <vector>

using namespace std;

const int BOARD_SIZE = 15;

const vector<pair<int, int>> directions = {
    {1, 0},
    {0, 1},
    {1, 1},
    {1, -1}
};

void printBoard(vector<vector<char>>& board);
void printBoard(vector<vector<char>>& board, int x, int y);
void inputBoard(vector<vector<char>>& board);

bool isValidPosition(int x, int y);
bool isBlack(vector<vector<char>>& board, int x, int y);
bool isBlank(vector<vector<char>>& board, int x, int y);

bool _isFive(vector<vector<char>>& board, int x, int y, int direction_index);
bool isFive(vector<vector<char>>& board, int x, int y);
bool _isSixOver(vector<vector<char>>& board, int x, int y, int direction_index);
bool isSixOver(vector<vector<char>>& board, int x, int y);
bool isOpenFour(vector<vector<char>>& board, int x, int y, int direction_index);
bool isDoubleFour(vector<vector<char>>& board, int x, int y);
bool isOpenThree(vector<vector<char>>& board, int x, int y, int direction_index);
bool isDoubleOpenThree(vector<vector<char>>& board, int x, int y);

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); 
    cout.tie(0);

    vector<vector<char>> board(BOARD_SIZE+1, vector<char>(BOARD_SIZE+1, 'X'));
    inputBoard(board);

    int x, y;
    cin >> x >> y;

    string label;
    cin >> label;

    string result = "X";
    if(isFive(board, x, y)) {
        result = "X";
    } else if(isSixOver(board, x, y)) {
        result = "6";
    } else if(isDoubleFour(board, x, y)) {
        result = "44";
    } else if(isDoubleOpenThree(board, x, y)) {
        result = "33";
    }

    if(label.compare(result) == 0) {
        cout << "AC\n";
    } else {
        cout << "WA\n";
    }

    return 0;
}

/*
debug code
*/
void printBoard(vector<vector<char>>& board) {
    for(int i = 1; i <= BOARD_SIZE; i++) {
        for(int j = 1; j <= BOARD_SIZE; j++) {
            cout << board[i][j];
        }
        cout << "\n";
    }
}
void printBoard(vector<vector<char>>& board, int x, int y) {
    for(int i = 1; i <= BOARD_SIZE; i++) {
        for(int j = 1; j <= BOARD_SIZE; j++) {
            if(i == x && j == y) {
                cout << " ";
            } else {
                cout << board[i][j];
            }
        }
        cout << "\n";
    }
}
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
/*
execute code
*/
void inputBoard(vector<vector<char>>& board) {
    for(int i = 1; i <= BOARD_SIZE; i++) {
        for(int j = 1; j <= BOARD_SIZE; j++) {
            cin >> board[i][j];
        }
    }
}
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
/*
basic validation functions
*/
bool isValidPosition(int x, int y) {
    return (x >= 1 && x <= BOARD_SIZE) && (y >= 1 && y <= BOARD_SIZE);
}

bool isBlack(vector<vector<char>>& board, int x, int y) {
    return board[x][y] == 'B';
}
bool isWhite(vector<vector<char>>& board, int x, int y) {
    return board[x][y] == 'W';
}
bool isBlank(vector<vector<char>>& board, int x, int y) {
    return board[x][y] == 'X';
}

////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
bool _isFive(vector<vector<char>>& board, int x, int y, int direction_index) {
    auto [dx, dy] = directions[direction_index];

    char tmp = board[x][y];
    board[x][y] = 'B';
    int stone_count = 1;

    int current_x = x;
    int current_y = y;
    while(isValidPosition(current_x = current_x+dx, current_y = current_y+dy)) {
        if(isBlack(board, current_x, current_y)) {
            stone_count++;
        } else {
            break;
        }
    }

    current_x = x;
    current_y = y;
    while(isValidPosition(current_x = current_x-dx, current_y = current_y-dy)) {
        if(isBlack(board, current_x, current_y)) {
            stone_count++;
        } else {
            break;
        }
    }

    board[x][y] = tmp;
    return stone_count == 5;
}
bool isFive(vector<vector<char>>& board, int x, int y) {
    return _isFive(board, x, y, 0) || _isFive(board, x, y, 1) || _isFive(board, x, y, 2) || _isFive(board, x, y, 3);
}
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
bool _isSixOver(vector<vector<char>>& board, int x, int y, int direction_index) {
    auto [dx, dy] = directions[direction_index];

    char tmp = board[x][y];
    board[x][y] = 'B';
    int stone_count = 1;

    int current_x = x;
    int current_y = y;
    while(isValidPosition(current_x = current_x+dx, current_y = current_y+dy)) {
        if(isBlack(board, current_x, current_y)) {
            stone_count++;
        } else {
            break;
        }
    }

    current_x = x;
    current_y = y;                                                                                                                                            
    while(isValidPosition(current_x = current_x-dx, current_y = current_y-dy)) {
        if(isBlack(board, current_x, current_y)) {
            stone_count++;
        } else {
            break;
        }
    }

    board[x][y] = tmp;
    return stone_count > 5;
}
bool isSixOver(vector<vector<char>>& board, int x, int y) {
    return _isSixOver(board, x, y, 0) || _isSixOver(board, x, y, 1) || _isSixOver(board, x, y, 2) || _isSixOver(board, x, y, 3);
}
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
int isFour(vector<vector<char>>& board, int x, int y, int direction_index) {
    if(isFive(board, x, y) || isSixOver(board, x, y)) {
        return 0;
    }
    auto [dx, dy] = directions[direction_index];
    char tmp = board[x][y];
    board[x][y] = 'B';

    int fiveCount = 0;

    int current_x = x;
    int current_y = y;
    while(isValidPosition(current_x = current_x+dx, current_y = current_y+dy)) {
        if(isWhite(board, current_x, current_y)) {
            break;
        } else if(isBlank(board, current_x, current_y)) {
            if(_isFive(board, current_x, current_y, direction_index)) {
                fiveCount++;
            }
            break;
        }
    }

    current_x = x;
    current_y = y;                                                                                                                                            
    while(isValidPosition(current_x = current_x-dx, current_y = current_y-dy)) {
        if(isWhite(board, current_x, current_y)) {
            break;
        } else if(isBlank(board, current_x, current_y)) {
            if(_isFive(board, current_x, current_y, direction_index)) {
                fiveCount++;
            }
            break;
        }
    }

    board[x][y] = tmp;
    if(fiveCount == 2 && isOpenFour(board, x, y, direction_index)) {
        return 1;
    }
    return fiveCount;
}

bool isOpenFour(vector<vector<char>>& board, int x, int y, int direction_index) {
    if(isFive(board, x, y) || isSixOver(board, x, y)) {
        return false;
    }
    auto [dx, dy] = directions[direction_index];
    char tmp = board[x][y];
    board[x][y] = 'B';

    int fiveCount = 0;
    int stoneCount = 1;

    int current_x = x;
    int current_y = y;
    while(isValidPosition(current_x = current_x+dx, current_y = current_y+dy)) {
        if(isWhite(board, current_x, current_y)) {
            board[x][y] = tmp;
            return false;
        } else if(isBlank(board, current_x, current_y)) {
            if(_isFive(board, current_x, current_y, direction_index)) {
                fiveCount++;
                break;
            } else {
                board[x][y] = tmp;
                return false;
            }
        } else if(isBlack(board, current_x, current_y)){
            stoneCount++;
        }
    }
    current_x = x;
    current_y = y;                                                                                                                                            
    while(isValidPosition(current_x = current_x-dx, current_y = current_y-dy)) {
        if(isWhite(board, current_x, current_y)) {
            board[x][y] = tmp;
            return false;
        } else if(isBlank(board, current_x, current_y)) {
            if(_isFive(board, current_x, current_y, direction_index)) {
                fiveCount++;
                break;
            } else {
                board[x][y] = tmp;
                return false;
            }
        } else if(isBlack(board, current_x, current_y)){
            stoneCount++;
        }
    }
    board[x][y] = tmp;
    return fiveCount == 2 && stoneCount == 4;
}

bool isDoubleFour(vector<vector<char>>& board, int x, int y) {
    int fiveCount = 0;
    for(int d = 0; d < directions.size(); d++) {
        fiveCount += isFour(board, x, y, d);
    }
    return fiveCount >= 2;
}
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
/*
check open three
*/
bool isOpenThree(vector<vector<char>>& board, int x, int y, int direction_index) {
    if(isFive(board, x, y) || isSixOver(board, x, y) || isDoubleFour(board, x, y)) {
        return false;
    }
    auto [dx, dy] = directions[direction_index];

    char tmp = board[x][y];
    board[x][y] = 'B';

    int current_x = x;
    int current_y = y;
    while(isValidPosition(current_x = current_x+dx, current_y = current_y+dy)) {
        if(isWhite(board, current_x, current_y)) {
            board[x][y] = tmp;
            return false;
        } else if(isBlank(board, current_x, current_y)) {
            if(isOpenFour(board, current_x, current_y, direction_index)) {
                if(!isFive(board, current_x, current_y) && 
                !isSixOver(board, current_x, current_y) &&
                !isDoubleFour(board, current_x, current_y) &&
                !isDoubleOpenThree(board, current_x, current_y)) {
                    board[x][y] = tmp;
                    return true;
                }
            }
            break;
        }
    }

    current_x = x;
    current_y = y;                                                                                                                                            
    while(isValidPosition(current_x = current_x-dx, current_y = current_y-dy)) {
        if(isWhite(board, current_x, current_y)) {
            board[x][y] = tmp;
            return false;
        } else if(isBlank(board, current_x, current_y)) {
            if(isOpenFour(board, current_x, current_y, direction_index)) {
                if(!isFive(board, current_x, current_y) && 
                !isSixOver(board, current_x, current_y) &&
                !isDoubleFour(board, current_x, current_y) &&
                !isDoubleOpenThree(board, current_x, current_y)) {
                    board[x][y] = tmp;
                    return true;
                }
            }
            break;
        }
    }

    board[x][y] = tmp;
    return false;
}
bool isDoubleOpenThree(vector<vector<char>>& board, int x, int y) {
    int openThreeCount = 0;
    for(int d = 0; d < directions.size(); d++) {
        if(isOpenThree(board, x, y, d)) {
            openThreeCount++;
        }
    }
    return openThreeCount >= 2;
}
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////

