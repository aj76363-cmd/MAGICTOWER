// TowerOFSORCE.cpp : This file contains the 'main' function. Program execution begins and ends there.
//


#include <iostream>   
#include <vector>    
#include <string>    
#include <cctype>     
using namespace std;


class Hero {
public:
    int hp = 100;
    int str = 10;
    int def = 5;
    int key = 0;
    int r = 0, c = 0;
};

class Enemy {
public:
    int hp = 50;
    int str = 15;
    int def = 5;
};

bool battle(Hero& hero);

bool find0(vector<string>& board, Hero& h) {

    for (int r = 0; r < board.size(); r++) {
        for (int c = 0; c < board[r].size(); c++) {

            if (board[r][c] == '@') { //find hero sets to start 

                h.r = r;
                h.c = c;

                board[r][c] = '.';    //replaces @ with empty space

                return true;
            }
        }
    }
    return false;
}
void printb(const vector<string>& board, const Hero& h) {
    cout << endl;
    for (int r = 0; r < board.size(); r++) {   //checks rows then collums

        for (int c = 0; c < board[r].size(); c++) {


            if (r == h.r && c == h.c)   //if row and collum is hero space print hero symbol @

                cout << '@';

            else
                cout << board[r][c];

        }
        cout << endl;
    }
}

void prints(const Hero& h) { //stats

    cout << "\nHealth: " << h.hp;
    cout << " \tStrength: " << h.str;
    cout << "\tDefense: " << h.def;
    cout << "\tKEy: " << h.key << endl;
}


int move(vector<string>& board, Hero& hero, int dr, int dc) {

    int nr = hero.r + dr;

    int nc = hero.c + dc;
    char tile = board[nr][nc];

    if (tile == '#') { //cant move due to wall
        cout << "\nINVALID MOVE (WALL)\n";

        return 0;
    }
    if (tile == 'D') { //door
        if (hero.key == 0) {

            cout << "\nLOCKED\n";
            return 0;

        }
        hero.key--; //removes key if has
        board[nr][nc] = '.';
        cout << "\nUNLOCKED\n";
    }

    hero.r = nr;  //moves
    hero.c = nc;


    if (tile == 'K') {  //keys

        hero.key++;
        board[nr][nc] = '.';   //replaces with empty

        cout << "\nGOT A KEY\n";

    }
    else if (tile == 'H') {  //potion of health

        hero.hp += 20;
        board[nr][nc] = '.';
        cout << "\nBONUS HEALTH\n";
    }
    else if (tile == 'S') {  //potion of strength

        hero.str += 5;
        board[nr][nc] = '.';

        cout << "\nBONUS STRENGTH\n";
    }
    else if (tile == 'A') {   //potion of defense
        hero.def += 5;
        board[nr][nc] = '.';


        cout << "BONUS DEFENSE\n";
    }
    else if (tile == 'E') {     // Enemy
        if (!battle(hero)) return -1; // Player died
        board[nr][nc] = '.';


    }
    else if (tile == 'X') {     // Goal reached
        cout << "\nYAY END\n";

        return 1;
    }

    return 0;
}

bool battle(Hero& hero) {
    Enemy enemy;


    int heroDmg = hero.str - enemy.def;  //damage for hero and enemy

    int enemyDmg = enemy.str - hero.def;

    cout << "\nBATTLE\n";

    while (hero.hp > 0 && enemy.hp > 0) {
        enemy.hp -= heroDmg;



        if (enemy.hp <= 0) break;//DEAD
        hero.hp -= enemyDmg;
    }

    if (hero.hp <= 0) {

        cout << "\nGAME OVER\n";
        return false;
    }


    cout << "\nVICTORY\n";
    return true;
}
char getcoor() {
    cout << "Move (U[up]/D[down]/L[left]/R[right]): ";

    string s;

    getline(cin, s);

    if (s.empty()) return '?';
    return toupper(s[0]);

}
vector<string> buildbor() { 
    int rows, cols;

    cout << "\nNumber Of ROWS:";
    cin >> rows;

    cout << "\nNumber Of COLLUMS: ";

    cin >> cols;

    vector<string> board(rows, string(cols, '.'));

    cout << "\nBuild your OWN\n";

    int hr, hc;

    cout << "\nHero start row: ";
    cin >> hr;

    cout << "Hero start col: ";
    cin >> hc;
  

    board[hr][hc] = '@';

    int gr, gc;
    cout << "\nGoal row: ";
    cin >> gr;

    cout << "Goal col: ";
    cin >> gc;
  

    board[gr][gc] = 'X';

    while (true) {
        int cr, cc;

        int choice;
        cout << "\nEnter wall(1) potion(2) door(3) and key(4) or done (0):";
        cin >> choice;

        toupper(choice);
        if (choice == 1) {
            cout << "\n Enter Row";
            cin >> cr;
            cout << "\nEnter Collum";
            cin >> cc;
            board[cr][cc] = '#';
        }else if(choice==2){ // placeholder can add more option for strength and health etc
            cout << "\n Enter Row";
            cin >> cr;
            cout << "\nEnter Collum";
            cin >> cc;
            board[cr][cc] = 'P';
        }
        else if (choice == 3) {
            cout << "\n Enter Row";
            cin >> cr;
            cout << "\nEnter Collum";
            cin >> cc;
            board[cr][cc] = 'D';
        }
        else if (choice == 4) {
            cout << "\n Enter Row";
            cin >> cr;
            cout << "\nEnter Collum";
            cin >> cc;
            board[cr][cc] = 'K';
        }
        else if (choice == 0) {
            break;
        }
        else {
            cout << "\n WRONG";
        }


    }
    return board;
}


void Play(vector<string> board) {

    Hero hero;
    find0(board, hero); //finds starting position of @ and coords

    while (hero.hp > 0) {

        printb(board, hero);
        prints(hero);

        char m = getcoor();//get move
        int result = 0;

        if (m == 'U') {//moves up down left and right
            result = move(board, hero, -1, 0);
        } 
        else if (m == 'D') {
            result = move(board, hero, 1, 0);
        }
        else if (m == 'L') {
            result = move(board, hero, 0, -1);
        }
        else if (m == 'R') {
            result = move(board, hero, 0, 1);
        }
        else cout << "\n TRY AGAIN\n";

        if (result == 1) {
            cout << "\nYOU WIN\n";
            return;
        }
        if (result == -1) {
            cout << "\nGAME OVER\n";
            return;
        }
    }
}

void PlayDefault() {
    vector<string> board = {
        "########",
        "#@..K..#",
        "#.##D#E#",
        "#..H...#",
        "#.####.#",
        "#..S.A.#",
        "#..D..X#",
        "########"
    };

    Play(board);
}


int main() {

    while (true) {
        cout << "\nplay the game?";

        cout << "\n1-for play (default)";

        cout << "\n2-build grid (walls/empty)";

        cout << "\n3-for exit\n";


        string choice;
        getline(cin, choice);

        if (choice == "1") {
            PlayDefault();
        }
        else if (choice == "2") {
            vector<string> custom = buildbor();
            Play(custom);
        }
        else if (choice == "3") {
            break;
        }
        else cout << "\nWRONG\n";
    }

    return 0;
}


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file