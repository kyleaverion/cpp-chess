#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int boardsize = 8;
char board[boardsize][boardsize];

void initialize() 
{
    const char start[boardsize][boardsize] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {'.', '.', '.', '.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '.', '.', '.'},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };

    for (int i = 0; i < boardsize; i++) 
	{
        for (int j = 0; j < boardsize; j++) 
		{
            board[i][j] = start[i][j];
        }
    }
}

void print() 
{
    system("cls");
    
    cout << R"(
		 .----------------.  .----------------.  .----------------.  .----------------.  .----------------.   .----------------.  .----------------.  .----------------.  .----------------. 
		| .--------------. || .--------------. || .--------------. || .--------------. || .--------------. | | .--------------. || .--------------. || .--------------. || .--------------. |
		| |     ______   | || |  ____  ____  | || |  _________   | || |    _______   | || |    _______   | | | |    ______    | || |      __      | || | ____    ____ | || |  _________   | |
		| |   .' ___  |  | || | |_   ||   _| | || | |_   ___  |  | || |   /  ___  |  | || |   /  ___  |  | | | |  .' ___  |   | || |     /  \     | || ||_   \  /   _|| || | |_   ___  |  | |
		| |  / .'   \_|  | || |   | |__| |   | || |   | |_  \_|  | || |  |  (__ \_|  | || |  |  (__ \_|  | | | | / .'   \_|   | || |    / /\ \    | || |  |   \/   |  | || |   | |_  \_|  | |
		| |  | |         | || |   |  __  |   | || |   |  _|  _   | || |   '.___`-.   | || |   '.___`-.   | | | | | |    ____  | || |   / ____ \   | || |  | |\  /| |  | || |   |  _|  _   | |
		| |  \ `.___.'\  | || |  _| |  | |_  | || |  _| |___/ |  | || |  |`\____) |  | || |  |`\____) |  | | | | \ `.___]  _| | || | _/ /    \ \_ | || | _| |_\/_| |_ | || |  _| |___/ |  | |
		| |   `._____.'  | || | |____||____| | || | |_________|  | || |  |_______.'  | || |  |_______.'  | | | |  `._____.'   | || ||____|  |____|| || ||_____||_____|| || | |_________|  | |
		| |              | || |              | || |              | || |              | || |              | | | |              | || |              | || |              | || |              | |
		| '--------------' || '--------------' || '--------------' || '--------------' || '--------------' | | '--------------' || '--------------' || '--------------' || '--------------' |
		 '----------------'  '----------------'  '----------------'  '----------------'  '----------------'   '----------------'  '----------------'  '----------------'  '----------------' 
)" << endl;
	cout << endl;
	cout << setw(135) << "______________________________________________________" << endl;
	cout << setw(135) << "|                                                     |" << endl;
	cout << setw(135) << "|              ----- INSTRUCTIONS: -----              |" << endl;
	cout << setw(135) << "|_____________________________________________________|" << endl;
	cout << setw(135) << "|                                                     |" << endl;
    cout << setw(135) << "|  1. Players take turns making moves.                |" << endl;
    cout << setw(135) << "|  2. Enter your move in the format 'e2e4'.           |" << endl;
    cout << setw(135) << "|  3. White pieces are uppercase (P, R, N, B, Q, K).  |" << endl;
    cout << setw(135) << "|  4. Black pieces are lowercase (p, r, n, b, q, k).  |" << endl;
    cout << setw(135) << "|  5. To win, checkmate your opponent's King!         |" << endl;
    cout << setw(135) << "|  6. Enter 'exit' to quit the game.                  |" << endl;
	cout << setw(135) << "|_____________________________________________________|" << endl;
	cout << endl;
	cout << endl;
	cout << setw(125) << "________________________________" << endl;
    cout << setw(125) << "|                               |" << endl;
    cout << setw(125) << "|        a b c d e f g h        |" << endl;
    cout << setw(125) << "|      +-----------------+      |" << endl;
    
    for (int i = 0; i < boardsize; i++) 
    {
        cout << setw(97) << "|    " << 8 - i << " | ";
        for (int j = 0; j < boardsize; j++) 
        {
            char square = ((i + j) % 2 == 0) ? '*' : '.';
            if (board[i][j] != '.') 
            {
                cout << board[i][j] << " ";
            } 
			else 
            {
                cout << square << " ";
            }
        }
        cout << "| " << 8 - i << "    |" << endl;
    }
    cout << setw(125) << "|      +-----------------+      |" << endl;
    cout << setw(125) << "|        a b c d e f g h        |" << endl;
    cout << setw(125) << "|_______________________________|" << endl;
}

bool convert(const string& move, int& currow, int& curcol, int& newrow, int& newcol) 
{
    if (move.length() != 4)
        return false;

    curcol = move[0] - 'a';
    currow = 8 - (move[1] - '0');
    newcol = move[2] - 'a';
    newrow = 8 - (move[3] - '0');

    return ((curcol >= 0) && (curcol < boardsize) && (currow >= 0) && (currow < boardsize) && (newcol >= 0) && (newcol < boardsize) && (newrow >= 0) && (newrow < boardsize));
}

bool valid(int currow, int curcol, int newrow, int newcol, bool white) 
{
    char piece = board[currow][curcol];
    if ((piece == '.') || (white && islower(piece)) || (!white && isupper(piece)))
        return false;

    if ((piece == 'P') || (piece == 'p')) 
	{
        int direction = (piece == 'P') ? -1 : 1;
        int startrow = (piece == 'P') ? 6 : 1;

        // normal move
        if ((curcol == newcol) && (board[newrow][newcol] == '.') && (currow + direction == newrow))
            return true;

        // capture diagonally
        if ((abs(curcol - newcol) == 1) && (currow + direction == newrow) && (islower(board[newrow][newcol]) != islower(piece)))
            return true;

        // two-square move
        if ((curcol == newcol) && (currow == startrow) && (currow + 2 * direction == newrow) && (board[newrow][newcol] == '.') && (board[currow + direction][curcol] == '.'))
            return true;
    }

    if ((piece == 'R') || (piece == 'r')) 
	{
        if (currow == newrow) 
		{
            for (int i = min(curcol, newcol) + 1; i < max(curcol, newcol); i++)
            {
                if (board[currow][i] != '.')
				return false;
			}
            return true;
        }
        
        if (curcol == newcol) 
		{
            for (int i = min(currow, newrow) + 1; i < max(currow, newrow); i++)
            {
                if (board[i][curcol] != '.')
				return false;
			}
            return true;
        }
    }

    if ((piece == 'N') || (piece == 'n')) 
	{
        if ((abs(currow - newrow) == 2) && (abs(curcol - newcol) == 1) || (abs(currow - newrow) == 1) && (abs(curcol - newcol) == 2))
            return true;
    }

    if ((piece == 'B') || (piece == 'b')) 
	{
        if (abs(currow - newrow) == abs(curcol - newcol)) 
		{
            int rowstep = (newrow > currow) ? 1 : -1;
            int colstep = (newcol > curcol) ? 1 : -1;
            int r = currow + rowstep, c = curcol + colstep;
            
            while (r != newrow && c != newcol) 
			{
                if (board[r][c] != '.') 
				return false;
				
                r += rowstep;
                c += colstep;
            }
            return true;
        }
    }

    if ((piece == 'Q') || (piece == 'q'))
    {
        if (currow == newrow) //hori
        {
            for (int i = min(curcol, newcol) + 1; i < max(curcol, newcol); i++)
            {
                if (board[currow][i] != '.')
                return false;
            }
            return true;
        }

        if (curcol == newcol) //verti
        {
            for (int i = min(currow, newrow) + 1; i < max(currow, newrow); i++)
            {
                if (board[i][curcol] != '.')
                return false;
            }
            return true;
        }

        if (abs(currow-newrow) == abs(curcol-newcol)) //diag
        {
            int rowstep = (newrow > currow) ? 1 : - 1;
            int colstep = (newcol > curcol) ? 1 : - 1;
            int r = currow + rowstep, c = curcol + colstep;

            while ((r != newrow) && (c != newcol))
            {
                if (board[r][c] != '.')
                return false;
                    
                r += rowstep;
                c += colstep;
            }
            return true;
        }
    }

    if ((piece == 'K') || (piece == 'k')) 
	{
        if ((abs(currow - newrow) <= 1) && (abs(curcol - newcol) <= 1))
        return true;
    }
    return false;
}

void moves(int currow, int curcol, int newrow, int newcol) 
{
    board[newrow][newcol] = board[currow][curcol];
    board[currow][curcol] = '.';
}

pair<int, int> findking(char king) 
{
    for (int i = 0; i < boardsize; i++) 
    {
        for (int j = 0; j < boardsize; j++) 
        {
            if (board[i][j] == king) 
                return {i, j};
        }
    }
    return {-1, -1};
}

bool checkking(bool white) 
{
    pair<int, int> kingpos = findking(white ? 'K' : 'k');
    int kingrow = kingpos.first;
    int kingcol = kingpos.second;

    if ((kingrow == -1) || (kingcol == -1))
    return false; 

    for (int i = 0; i < boardsize; i++) 
	{
        for (int j = 0; j < boardsize; j++) 
		{
            char piece = board[i][j];
            
            if ((white && islower(piece)) || (!white && isupper(piece))) 
			{
                if (valid(i, j, kingrow, kingcol, !white))
                return true; 
                
            }
        }
    }
    return false;
}

bool kingcaptured() 
{
    bool whiteking = false, blackking = false;
    for (int i = 0; i < boardsize; i++) 
	{
        for (int j = 0; j < boardsize; j++) 
		{
            if (board[i][j] == 'K') whiteking = true;
            
            if (board[i][j] == 'k') blackking = true;
        }
    }
    return !(whiteking && blackking);
}

void result(string winner) 
{
	system ("cls");
	
    if ((winner == "white") || (winner == "White")) 
	{
        cout << R"(
 .----------------.  .----------------.  .----------------.  .----------------.  .----------------.   .----------------.  .----------------.  .-----------------. .----------------.  .----------------.  
| .--------------. || .--------------. || .--------------. || .--------------. || .--------------. | | .--------------. || .--------------. || .--------------. || .--------------. || .--------------. |
| | _____  _____ | || |  ____  ____  | || |     _____    | || |  _________   | || |  _________   | | | | _____  _____ | || |     _____    | || | ____  _____  | || |    _______   | || |              | |
| ||_   _||_   _|| || | |_   ||   _| | || |    |_   _|   | || | |  _   _  |  | || | |_   ___  |  | | | ||_   _||_   _|| || |    |_   _|   | || ||_   \|_   _| | || |   /  ___  |  | || |      _       | |
| |  | | /\ | |  | || |   | |__| |   | || |      | |     | || | |_/ | | \_|  | || |   | |_  \_|  | | | |  | | /\ | |  | || |      | |     | || |  |   \ | |   | || |  |  (__ \_|  | || |     | |      | |
| |  | |/  \| |  | || |   |  __  |   | || |      | |     | || |     | |      | || |   |  _|  _   | | | |  | |/  \| |  | || |      | |     | || |  | |\ \| |   | || |   '.___`-.   | || |     | |      | |
| |  |   /\   |  | || |  _| |  | |_  | || |     _| |_    | || |    _| |_     | || |  _| |___/ |  | | | |  |   /\   |  | || |     _| |_    | || | _| |_\   |_  | || |  |`\____) |  | || |     | |      | |
| |  |__/  \__|  | || | |____||____| | || |    |_____|   | || |   |_____|    | || | |_________|  | | | |  |__/  \__|  | || |    |_____|   | || ||_____|\____| | || |  |_______.'  | || |     |_|      | |
| |              | || |              | || |              | || |              | || |              | | | |              | || |              | || |              | || |              | || |     (_)      | |
| '--------------' || '--------------' || '--------------' || '--------------' || '--------------' | | '--------------' || '--------------' || '--------------' || '--------------' || '--------------' |
 '----------------'  '----------------'  '----------------'  '----------------'  '----------------'   '----------------'  '----------------'  '----------------'  '----------------'  '----------------' 
        )" << endl;
    } 
	else if ((winner == "black") || (winner == "Black")) 
	{
        cout << R"(
 .----------------.  .----------------.  .----------------.  .----------------.  .----------------.   .----------------.  .----------------.  .-----------------. .----------------.  .----------------. 
| .--------------. || .--------------. || .--------------. || .--------------. || .--------------. | | .--------------. || .--------------. || .--------------. || .--------------. || .--------------. |
| |   ______     | || |   _____      | || |      __      | || |     ______   | || |  ___  ____   | | | | _____  _____ | || |     _____    | || | ____  _____  | || |    _______   | || |              | |
| |  |_   _ \    | || |  |_   _|     | || |     /  \     | || |   .' ___  |  | || | |_  ||_  _|  | | | ||_   _||_   _|| || |    |_   _|   | || ||_   \|_   _| | || |   /  ___  |  | || |      _       | |
| |    | |_) |   | || |    | |       | || |    / /\ \    | || |  / .'   \_|  | || |   | |_/ /    | | | |  | | /\ | |  | || |      | |     | || |  |   \ | |   | || |  |  (__ \_|  | || |     | |      | |
| |    |  __'.   | || |    | |   _   | || |   / ____ \   | || |  | |         | || |   |  __'.    | | | |  | |/  \| |  | || |      | |     | || |  | |\ \| |   | || |   '.___`-.   | || |     | |      | |
| |   _| |__) |  | || |   _| |__/ |  | || | _/ /    \ \_ | || |  \ `.___.'\  | || |  _| |  \ \_  | | | |  |   /\   |  | || |     _| |_    | || | _| |_\   |_  | || |  |`\____) |  | || |     | |      | |
| |  |_______/   | || |  |________|  | || ||____|  |____|| || |   `._____.'  | || | |____||____| | | | |  |__/  \__|  | || |    |_____|   | || ||_____|\____| | || |  |_______.'  | || |     |_|      | |
| |              | || |              | || |              | || |              | || |              | | | |              | || |              | || |              | || |              | || |     (_)      | |
| '--------------' || '--------------' || '--------------' || '--------------' || '--------------' | | '--------------' || '--------------' || '--------------' || '--------------' || '--------------' |
 '----------------'  '----------------'  '----------------'  '----------------'  '----------------'   '----------------'  '----------------'  '----------------'  '----------------'  '----------------'  
        )" << endl;
    } 
	else 
	{
        cout << "Invalid input. Please enter 'white' or 'black'." << endl;
    }
}

bool game_over() 
{
    return false;
}

bool restart_game() 
{
    string choice;
    cout << setw(135) << "Would you like to play again? (y/n): ";
    cin >> choice;
    return (choice == "y" || choice == "Y");
}

int main() 
{
	char play;
	
	cout << "\n\n\n\n\n\n\n" << endl;
	cout << setw (118) << "Are you ready to play the" << endl;
	cout << R"(
		 .----------------.  .----------------.  .----------------.  .----------------.  .----------------.   .----------------.  .----------------.  .----------------.  .----------------. 
		| .--------------. || .--------------. || .--------------. || .--------------. || .--------------. | | .--------------. || .--------------. || .--------------. || .--------------. |
		| |     ______   | || |  ____  ____  | || |  _________   | || |    _______   | || |    _______   | | | |    ______    | || |      __      | || | ____    ____ | || |  _________   | |
		| |   .' ___  |  | || | |_   ||   _| | || | |_   ___  |  | || |   /  ___  |  | || |   /  ___  |  | | | |  .' ___  |   | || |     /  \     | || ||_   \  /   _|| || | |_   ___  |  | |
		| |  / .'   \_|  | || |   | |__| |   | || |   | |_  \_|  | || |  |  (__ \_|  | || |  |  (__ \_|  | | | | / .'   \_|   | || |    / /\ \    | || |  |   \/   |  | || |   | |_  \_|  | |
		| |  | |         | || |   |  __  |   | || |   |  _|  _   | || |   '.___`-.   | || |   '.___`-.   | | | | | |    ____  | || |   / ____ \   | || |  | |\  /| |  | || |   |  _|  _   | |
		| |  \ `.___.'\  | || |  _| |  | |_  | || |  _| |___/ |  | || |  |`\____) |  | || |  |`\____) |  | | | | \ `.___]  _| | || | _/ /    \ \_ | || | _| |_\/_| |_ | || |  _| |___/ |  | |
		| |   `._____.'  | || | |____||____| | || | |_________|  | || |  |_______.'  | || |  |_______.'  | | | |  `._____.'   | || ||____|  |____|| || ||_____||_____|| || | |_________|  | |
		| |              | || |              | || |              | || |              | || |              | | | |              | || |              | || |              | || |              | |
		| '--------------' || '--------------' || '--------------' || '--------------' || '--------------' | | '--------------' || '--------------' || '--------------' || '--------------' |
		 '----------------'  '----------------'  '----------------'  '----------------'  '----------------'   '----------------'  '----------------'  '----------------'  '----------------' 
)" << endl;
	cout << endl;
	cout << endl;
	cout << setw (110) << "Y/N? ";
	cin >> play;
	
	system ("cls");
	
	if ((play == 'Y') || (play == 'y'))
	{
		bool turn = true;
		do
		{
			initialize();
		    while (true) 
			{
		        print();
				
				if (checkking(true))
				{
					cout << endl;
					cout << setw(120) << "White King is in check" << endl;
				}
				
				if (checkking(false))
				{
					cout << endl;
					cout << setw(120) << "Black King is in check" << endl;
				}
				
				if (kingcaptured()) 
				{
		            result(turn ? "Black" : "White");
		            break;
		        }
				
		        cout << endl;
				cout << setw(100) << (turn ? "White" : "Black") << "'s turn: ";
		        string move;
		        cin >> move;
		        
		        
		        if (move == "exit") 
				break;
		
		        int currow, curcol, newrow, newcol;
		        
		        if ((convert(move, currow, curcol, newrow, newcol)) && (valid(currow, curcol, newrow, newcol, turn))) 
				{
		            moves(currow, curcol, newrow, newcol);
		            turn = !turn;
		        } 
				else 
				{
		            cout << "Invalid move, try again!" << endl;
		        }
		    }
		} while (restart_game());
	}
	else
	{
		cout << "\n\n\n\n\n\n\n" << endl;
		cout << setw (143) << "\"Dont look at me, Im not the one whos supposed to be playing chess.\"" << endl;
		cout << setw (118) << " - Ronald Bilius Weasley" << endl;
		cout << setw (127) << "(Harry Potter and the Philosophers Stone)" << endl;
		cout << "\n\n\n\n\n\n\n" << endl;
	}

    return 0;
}
