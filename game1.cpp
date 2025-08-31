//v
#include <iostream>
#include <vector>
#include <string>
#include <conio.h>
#include <windows.h>
#include <queue>
#include <map>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <mutex>
#include <atomic>
#include <iomanip>

using namespace std;

// ====================== CONSTANTS & GLOBALS ======================
// PlayerAccount struct holds user profile and stats
struct PlayerAccount {
    string id;                // Unique player ID
    string name;              // Player name
    int age;                  // Player age
    string password;          // Account password
    int highScore = 0;        // Highest score achieved
    int zombiesKilled = 0;    // Total zombies killed
    int heartsCollected = 0;  // Total hearts collected
    int gamesPlayed = 0;      // Number of games played
};

// Color definitions for console output
const WORD HUMAN_COLOR    = FOREGROUND_RED | FOREGROUND_INTENSITY;
const WORD ZOMBIE_COLOR   = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
const WORD WALL_COLOR     = FOREGROUND_BLUE | FOREGROUND_INTENSITY;
const WORD DEFAULT_COLOR  = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
const WORD COIN_COLOR     = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
const WORD HEART_COLOR    = FOREGROUND_RED | FOREGROUND_INTENSITY;
const WORD EXIT_COLOR     = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
const WORD TEXT_COLOR     = FOREGROUND_INTENSITY;
const WORD BLACK          = 0;
const WORD BLUE           = FOREGROUND_BLUE;
const WORD GREEN          = FOREGROUND_GREEN;
const WORD CYAN           = FOREGROUND_GREEN | FOREGROUND_BLUE;
const WORD RED            = FOREGROUND_RED;
const WORD MAGENTA        = FOREGROUND_RED | FOREGROUND_BLUE;
const WORD YELLOW         = FOREGROUND_RED | FOREGROUND_GREEN;
const WORD WHITE          = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
const WORD INTENSITY      = FOREGROUND_INTENSITY;
const WORD BRIGHT_BLUE    = BLUE | INTENSITY;
const WORD BRIGHT_GREEN   = GREEN | INTENSITY;
const WORD BRIGHT_CYAN    = CYAN | INTENSITY;
const WORD BRIGHT_RED     = RED | INTENSITY;
const WORD BRIGHT_MAGENTA = MAGENTA | INTENSITY;
const WORD BRIGHT_YELLOW  = YELLOW | INTENSITY;
const WORD BRIGHT_WHITE   = WHITE | INTENSITY;
const WORD GRAY           = INTENSITY;
const WORD GOLD           = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
const WORD SILVER         = FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
const WORD PLATINUM       = FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY;

// Game mode enumeration
enum GameMode { MANUAL, COMPUTER };
GameMode currentGameMode = MANUAL;

// ====================== UTILITY FUNCTIONS ======================
// Get current console size (width, height)
pair<int, int> getConsoleSize() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    return {
        csbi.srWindow.Right - csbi.srWindow.Left + 1,
        csbi.srWindow.Bottom - csbi.srWindow.Top + 1
    };
}

// Adjust width based on percentage of console size
int getAdjustedWidth(int desiredPercentage) {
    auto [width, _] = getConsoleSize();
    return max(30, min(width * desiredPercentage / 100, width - 4));
}

// Set console text color
void setColor(WORD color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// Hide console cursor for better UI
void hideCursor() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hOut, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &cursorInfo);
}

// Move cursor to (x, y) position
void gotoXY(int x, int y) {
    static const HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    x = max(0, x);
    y = max(0, y);
    COORD coord = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(hOut, coord);
}

// Clear the console screen
void clearScreen() {
    system("cls");
}

// Sleep for ms milliseconds
void sleep(int ms) {
    Sleep(ms);
}

// Get key press (non-blocking)
int getKeyPress() {
    if (_kbhit()) {
        return _getch();
    }
    return 0;
}

// Draw text centered at y position
void drawCenteredText(const string& text, int y, WORD color = DEFAULT_COLOR) {
    auto [consoleWidth, _] = getConsoleSize();
    int x = max(0, (int)((consoleWidth - text.length()) / 2));  // Cast to int
    gotoXY(x, y);
    setColor(color);
    cout << text;
    setColor(DEFAULT_COLOR);
}

// Draw text right-aligned at y position
void drawRightAlignedText(const string& text, int y, WORD color = DEFAULT_COLOR, int margin = 5) {
    auto [consoleWidth, _] = getConsoleSize();
    int x = consoleWidth - text.length() - margin;
    gotoXY(x, y);
    setColor(color);
    cout << text;
    setColor(DEFAULT_COLOR);
}

// Draw a simple box at y position
void drawBox(int y, int widthPercent, int height, WORD color = BRIGHT_WHITE) {
    auto [consoleWidth, _] = getConsoleSize();
    int width = getAdjustedWidth(widthPercent);
    int x = max(0, (consoleWidth - width) / 2);

    setColor(color);

    // Draw top border
    gotoXY(x, y);
    cout << char(201);
    for (int i = 0; i < width - 2; i++) cout << char(205);
    cout << char(187);

    // Draw sides
    for (int i = 1; i < height - 1; i++) {
        gotoXY(x, y + i);
        cout << char(186);
        gotoXY(x + width - 1, y + i);
        cout << char(186);
    }

    // Draw bottom border
    gotoXY(x, y + height - 1);
    cout << char(200);
    for (int i = 0; i < width - 2; i++) cout << char(205);
    cout << char(188);

    setColor(DEFAULT_COLOR);
}

// Draw a fancy box with colored corners
void drawFancyBox(int y, int widthPercent, int height, WORD color = BRIGHT_YELLOW) {
    auto [consoleWidth, _] = getConsoleSize();
    int width = getAdjustedWidth(widthPercent);
    int x = max(0, (consoleWidth - width) / 2);

    setColor(color);

    // Draw top border
    gotoXY(x, y);
    cout << char(201);
    for (int i = 0; i < width - 2; i++) cout << char(205);
    cout << char(187);

    // Draw sides
    for (int i = 1; i < height - 1; i++) {
        gotoXY(x, y + i);
        cout << char(186);
        gotoXY(x + width - 1, y + i);
        cout << char(186);
    }

    // Draw bottom border
    gotoXY(x, y + height - 1);
    cout << char(200);
    for (int i = 0; i < width - 2; i++) cout << char(205);
    cout << char(188);

    // Draw corner decorations
    setColor(BRIGHT_RED);
    gotoXY(x, y); cout << char(219);
    gotoXY(x + width - 1, y); cout << char(219);
    gotoXY(x, y + height - 1); cout << char(219);
    gotoXY(x + width - 1, y + height - 1); cout << char(219);

    setColor(DEFAULT_COLOR);
}

// Draw a horizontal line at y position
void drawHorizontalLine(int y, int widthPercent, WORD color = BRIGHT_WHITE) {
    auto [consoleWidth, _] = getConsoleSize();
    int width = getAdjustedWidth(widthPercent);
    int x = max(0, (consoleWidth - width) / 2);

    setColor(color);
    gotoXY(x, y);
    for (int i = 0; i < width; i++) cout << char(196);
    setColor(DEFAULT_COLOR);
}

// ====================== ACCOUNT MANAGER ======================
// Handles user account creation, login, and stats
class AccountManager {
private:
    const string FILENAME = "accounts.txt"; // File to store accounts
    const char DELIMITER = '|';             // Delimiter for fields

    // Generate a random player ID
    string generatePlayerID() {
        return "P" + to_string(10000 + rand() % 90000);
    }

public:
    PlayerAccount currentAccount; // Currently logged-in account

    // Save account to file
    void saveAccount(const PlayerAccount& acc) {
        ofstream file(FILENAME, ios::app);
        if (file.is_open()) {
            file << acc.id << DELIMITER
                << acc.name << DELIMITER
                << acc.age << DELIMITER
                << acc.password << DELIMITER
                << acc.highScore << DELIMITER
                << acc.zombiesKilled << DELIMITER
                << acc.heartsCollected << DELIMITER
                << acc.gamesPlayed << endl;
            file.close();
        }
    }

    // Find account by name and password
    bool findAccount(const string& name, const string& password, PlayerAccount& result) {
        ifstream file(FILENAME);
        if (!file.is_open()) return false;

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string token;
            vector<string> tokens;

            while (getline(ss, token, DELIMITER)) {
                tokens.push_back(token);
            }

            if (tokens.size() >= 4 && tokens[1] == name && tokens[3] == password) {
                result.id = tokens[0];
                result.name = tokens[1];
                result.age = stoi(tokens[2]);
                result.password = tokens[3];
                if (tokens.size() > 4) result.highScore = stoi(tokens[4]);
                if (tokens.size() > 5) result.zombiesKilled = stoi(tokens[5]);
                if (tokens.size() > 6) result.heartsCollected = stoi(tokens[6]);
                if (tokens.size() > 7) result.gamesPlayed = stoi(tokens[7]);
                file.close();
                return true;
            }
        }
        file.close();
        return false;
    }

    // Check if account exists by name
    bool accountExists(const string& name) {
        ifstream file(FILENAME);
        if (!file.is_open()) return false;

        string line;
        while (getline(file, line)) {
            size_t pos = line.find(DELIMITER);
            if (pos != string::npos) {
                string storedName = line.substr(pos + 1, line.find(DELIMITER, pos + 1) - pos - 1);
                if (storedName == name) {
                    file.close();
                    return true;
                }
            }
        }
        file.close();
        return false;
    }

    // Update stats for current account
    void updateAccountStats(int score, int zombies, int hearts) {
        currentAccount.highScore = max(score, currentAccount.highScore);
        currentAccount.zombiesKilled += zombies;
        currentAccount.heartsCollected += hearts;
        currentAccount.gamesPlayed++;

        ifstream inFile(FILENAME);
        if (!inFile.is_open()) return;

        vector<string> lines;
        string line;

        while (getline(inFile, line)) {
            if (line.find(currentAccount.id + DELIMITER) == 0) {
                stringstream ss(line);
                string token;
                vector<string> tokens;

                while (getline(ss, token, DELIMITER)) {
                    tokens.push_back(token);
                }

                if (tokens.size() >= 8) {
                    tokens[4] = to_string(currentAccount.highScore);
                    tokens[5] = to_string(currentAccount.zombiesKilled);
                    tokens[6] = to_string(currentAccount.heartsCollected);
                    tokens[7] = to_string(currentAccount.gamesPlayed);

                    line = "";
                    for (size_t i = 0; i < tokens.size(); i++) {
                        line += tokens[i];
                        if (i < tokens.size() - 1) line += DELIMITER;
                    }
                }
            }
            lines.push_back(line);
        }
        inFile.close();

        ofstream outFile(FILENAME, ios::trunc);
        if (outFile.is_open()) {
            for (const string& l : lines) {
                outFile << l << endl;
            }
            outFile.close();
        }
    }

    // Get top scoring accounts
    vector<PlayerAccount> getTopScores(int count = 3) {
        vector<PlayerAccount> allAccounts;
        ifstream file(FILENAME);
        if (!file.is_open()) return allAccounts;

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string token;
            vector<string> tokens;

            while (getline(ss, token, DELIMITER)) {
                tokens.push_back(token);
            }

            if (tokens.size() >= 5) {
                PlayerAccount acc;
                acc.id = tokens[0];
                acc.name = tokens[1];
                acc.highScore = stoi(tokens[4]);
                allAccounts.push_back(acc);
            }
        }
        file.close();

        // Sort by score descending
        sort(allAccounts.begin(), allAccounts.end(),
            [](const PlayerAccount& a, const PlayerAccount& b) {
                return a.highScore > b.highScore;
            });

        // Return top results
        if (allAccounts.size() > count) {
            allAccounts.resize(count);
        }
        return allAccounts;
    }

    // Show login/signup menu
    void showLoginSignup() {
        while (true) {
            clearScreen();
            auto [width, height] = getConsoleSize();

            if (width < 50 || height < 20) {
                clearScreen();
                drawCenteredText("Console too small!", height/2, BRIGHT_RED);
                drawCenteredText("Please resize to at least 50x20", height/2+1, BRIGHT_WHITE);
                _getch();
                continue;
            }

            drawFancyBox(5, 30, 11, BRIGHT_YELLOW);
            drawCenteredText("ZOMBIE LAND", 2, BRIGHT_RED);
            drawCenteredText("===========", 3, BRIGHT_YELLOW);

            drawCenteredText("1. LOGIN", 7, BRIGHT_GREEN);
            drawCenteredText("2. SIGN UP", 9, BRIGHT_CYAN);
            drawCenteredText("3. EXIT", 11, BRIGHT_RED);
            drawCenteredText("CHOICE: ", 13, BRIGHT_YELLOW);

            char choice = _getch();

            if (choice == '1') {
                if (loginScreen()) return;
            }
            else if (choice == '2') {
                signupScreen();
            }
            else if (choice == '3') {
                exit(0);
            }
        }
    }

    // Login screen logic
    bool loginScreen() {
        clearScreen();
        auto [width, height] = getConsoleSize();

        if (width < 50 || height < 15) {
            drawCenteredText("Console too small for login!", height/2, BRIGHT_RED);
            Sleep(1500);
            return false;
        }

        drawFancyBox(5, 30, 10, BRIGHT_YELLOW);
        drawCenteredText("LOGIN", 2, BRIGHT_YELLOW);
        drawCenteredText("=====", 3, BRIGHT_YELLOW);

        string name, password;

        drawCenteredText("Name: ", 9, BRIGHT_WHITE);
        gotoXY(width/2 - 10, 7);
        cout<<"\t";cin >> name;

        drawCenteredText("Password: ", 9, BRIGHT_WHITE);
        gotoXY(width/2 - 10, 10);
        cout<<"\t";
        char ch;
        password = "";
        while ((ch = _getch()) != '\r') {
            if (ch == '\b') {
                if (!password.empty()) {
                    password.pop_back();
                    cout << "\b \b";
                }
            }
            else {
                password.push_back(ch);
                cout << '*';
            }
        }

        PlayerAccount acc;
        if (findAccount(name, password, acc)) {
            currentAccount = acc;
            clearScreen();
            drawFancyBox(5, 30, 10, BRIGHT_GREEN);
            drawCenteredText("WELCOME BACK, " + name + "!", 7, BRIGHT_GREEN);
            drawCenteredText("High Score: " + to_string(acc.highScore), 9, BRIGHT_YELLOW);
            drawCenteredText("Press any key to continue...", 11, BRIGHT_WHITE);
            _getch();
            return true;
        }

        clearScreen();
        drawFancyBox(5, 30, 5, BRIGHT_RED);
        drawCenteredText("INVALID CREDENTIALS!", 7, BRIGHT_RED);
        Sleep(1500);
        return false;
    }

    // Signup screen logic
    void signupScreen() {
        clearScreen();
        auto [width, height] = getConsoleSize();

        if (width < 50 || height < 20) {
            drawCenteredText("Console too small for signup!", height/2, BRIGHT_RED);
            Sleep(1500);
            return;
        }

        drawFancyBox(5, 30, 12, BRIGHT_YELLOW);
        drawCenteredText("SIGN UP", 2, BRIGHT_YELLOW);
        drawCenteredText("=======", 3, BRIGHT_YELLOW);

        PlayerAccount newAcc;
        string confirmPassword;

        drawCenteredText("Name: ", 7, BRIGHT_WHITE);
        gotoXY(width/2 - 10, 7);
        cin >> newAcc.name;

        drawCenteredText("Age: ", 9, BRIGHT_WHITE);
        gotoXY(width/2 - 10, 9);
        cin >> newAcc.age;

        drawCenteredText("Password: ", 11, BRIGHT_WHITE);
        gotoXY(width/2 - 10, 11);

        char ch;
        newAcc.password = "";
        while ((ch = _getch()) != '\r') {
            if (ch == '\b') {
                if (!newAcc.password.empty()) {
                    newAcc.password.pop_back();
                    cout << "\b \b";
                }
            }
            else {
                newAcc.password.push_back(ch);
                cout << '*';
            }
        }

        drawCenteredText("Confirm Password: ", 13, BRIGHT_WHITE);
        gotoXY(width/2 - 10, 13);

        confirmPassword = "";
        while ((ch = _getch()) != '\r') {
            if (ch == '\b') {
                if (!confirmPassword.empty()) {
                    confirmPassword.pop_back();
                    cout << "\b \b";
                }
            }
            else {
                confirmPassword.push_back(ch);
                cout << '*';
            }
        }

        if (newAcc.password != confirmPassword) {
            clearScreen();
            drawFancyBox(5, 30, 5, BRIGHT_RED);
            drawCenteredText("PASSWORDS DON'T MATCH!", 7, BRIGHT_RED);
            Sleep(1500);
            return;
        }

        if (accountExists(newAcc.name)) {
            clearScreen();
            drawFancyBox(5, 30, 5, BRIGHT_RED);
            drawCenteredText("ACCOUNT ALREADY EXISTS!", 7, BRIGHT_RED);
            Sleep(1500);
            return;
        }

        newAcc.id = generatePlayerID();
        saveAccount(newAcc);
        currentAccount = newAcc;

        clearScreen();
        drawFancyBox(5, 30, 10, BRIGHT_GREEN);
        drawCenteredText("ACCOUNT CREATED!", 7, BRIGHT_GREEN);
        drawCenteredText("ID: " + newAcc.id, 9, BRIGHT_YELLOW);
        drawCenteredText("Press any key to continue...", 11, BRIGHT_WHITE);
        _getch();
    }
};


// ====================== GAME CLASSES ======================
// Represents a zombie in the maze
class Zombie {
    int x, y;           // Position
    int speed;          // Move delay in ms
    time_t lastMoveTime;// Last move timestamp
public:
    Zombie(int startX, int startY, int moveDelay)
        :x(startX), y(startY), speed(moveDelay), lastMoveTime(clock()) {}
    int getX() const { return x; }
    int getY() const { return y; }
    // Draw zombie at position
    void draw(int offsetX = 0, int offsetY = 0)const {
        COORD coord = { (SHORT)(x + offsetX),(SHORT)(y + offsetY) };
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
        setColor(ZOMBIE_COLOR);
        cout << "Z";
        setColor(DEFAULT_COLOR);
    }
    // Erase zombie from position, restore underlying character
    void erase(char underneath, int offsetX = 0, int offsetY = 0)const {
        COORD coord = { (SHORT)(x + offsetX), (SHORT)(y + offsetY) };
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
        if (underneath != '@' && underneath != 'E') {
            if (underneath == '.') {
                setColor(COIN_COLOR);
            }
            else if (underneath == '#') {
                setColor(WALL_COLOR);
            }
            else if (underneath == char(3)) {
                setColor(HEART_COLOR);
            }
            else {
                setColor(DEFAULT_COLOR);
            }
            cout << underneath;
            setColor(DEFAULT_COLOR);
        }
    }
    // Check if zombie should move based on speed
    bool shouldMove() {
        return (clock() - lastMoveTime) * 1000 / CLOCKS_PER_SEC >= speed;
    }
    // Update last move time
    void updateMoveTime() {
        lastMoveTime = clock();
    }

    // Move zombie towards human using simple distance logic
    void moveTowards(int humanX, int humanY, const vector<string>& maze) {
        int rows = maze.size();
        int cols = maze[0].length();

        // Simple distance-based movement instead of BFS
        int bestDist = INT_MAX;
        int bestX = x;
        int bestY = y;

        int dirX[] = {1, -1, 0, 0};
        int dirY[] = {0, 0, -1, 1};

        for (int i = 0; i < 4; i++) {
            int newX = x + dirX[i];
            int newY = y + dirY[i];

            // Check bounds and walls
            if (newY >= 0 && newY < rows && newX >= 0 && newX < cols &&
                maze[newY][newX] != '#') {
                int dist = abs(newX - humanX) + abs(newY - humanY);
                if (dist < bestDist) {
                    bestDist = dist;
                    bestX = newX;
                    bestY = newY;
                }
            }
        }

        x = bestX;
        y = bestY;
    }
};

// Base class for a survival level
class SurvivalLevel {
protected:
    vector<string> frame;           // Level layout
    vector<string> maze;            // Current maze state
    int humanX, humanY;             // Human position
    int exitX, exitY;               // Exit position
    int coins = 0;                  // Coins remaining
    int heartsCollected = 0;        // Hearts collected
    int zombiesKilled = 0;          // Zombies killed
    int extraLives = 0;             // Extra lives
    vector<Zombie*> zombies;        // Zombies in level
    vector<pair<int, int>> hearts;  // Heart positions
    int offsetX = 0, offsetY = 0;   // Maze offset for centering

    // Check if human can move to (x, y)
    bool canMoveTo(int x, int y) {
        if (y < 0 || y >= (int)maze.size()) return false;
        if (x < 0 || x >= (int)maze[y].length()) return false;
        if (maze[y][x] == '#') return false;
        return true;
    }
    // Set cursor for drawing
    void setCursor(int x, int y) {
        static const HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        int finalX = max(0, x + offsetX);
        int finalY = max(0, y + offsetY);
        COORD coord = { (SHORT)finalX, (SHORT)finalY };
        SetConsoleCursorPosition(hOut, coord);
    }
    // Calculate maze offset for centering
    virtual void calculateOffset() {
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        if (GetConsoleScreenBufferInfo(hOut, &csbi)) {
            int consoleWidth = csbi.srWindow.Right - csbi.srWindow.Left + 1;
            int consoleHeight = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

            int frameWidth = maze.empty() ? 0 : maze[0].length();
            int frameHeight = maze.size();

            // Center the maze with a margin of 10
            offsetX = max(0, (consoleWidth - frameWidth) / 2);
            offsetY = max(0, (consoleHeight - frameHeight) / 2);
        }
    }

    // Find path to exit (BFS)
    vector<pair<int, int>> findPathToExit() {
        vector<pair<int, int>> path;
        int rows = maze.size();
        int cols = maze[0].size();
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
        map<pair<int, int>, pair<int, int>> parent;
        queue<pair<int, int>> q;

        q.push({humanX, humanY});
        visited[humanY][humanX] = true;
        bool found = false;

        int dirX[] = {1, -1, 0, 0};
        int dirY[] = {0, 0, 1, -1};

        while (!q.empty()) {
            auto [x, y] = q.front(); q.pop();
            if (x == exitX && y == exitY) {
                found = true;
                break;
            }
            for (int d = 0; d < 4; d++) {
                int nx = x + dirX[d];
                int ny = y + dirY[d];
                if (ny >= 0 && ny < rows && nx >= 0 && nx < cols &&
                    !visited[ny][nx] && maze[ny][nx] != '#') {
                    visited[ny][nx] = true;
                    parent[{nx, ny}] = {x, y};
                    q.push({nx, ny});
                }
            }
        }

        if (found) {
            pair<int, int> cur = {exitX, exitY};
            vector<pair<int, int>> revPath;
            while (cur != make_pair(humanX, humanY)) {
                revPath.push_back(cur);
                cur = parent[cur];
            }
            reverse(revPath.begin(), revPath.end());
            path = revPath;
        }
        return path;
    }

    // Get all zombie positions
    vector<pair<int, int>> getZombiePositions() const {
        vector<pair<int, int>> positions;
        for (auto z : zombies) {
            positions.push_back({z->getX(), z->getY()});
        }
        return positions;
    }

    // Find path to exit avoiding zombies
    vector<pair<int, int>> findPathToExitAvoidingZombies() {
        vector<pair<int, int>> path;
        int rows = maze.size();
        int cols = maze[0].size();
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
        map<pair<int, int>, pair<int, int>> parent;
        queue<pair<int, int>> q;

        // Mark zombie positions as visited (treated as walls)
        vector<pair<int, int>> zombiePositions = getZombiePositions();
        for (auto& pos : zombiePositions) {
            if (pos.second >= 0 && pos.second < rows && pos.first >= 0 && pos.first < cols)
                visited[pos.second][pos.first] = true;
        }

        q.push({humanX, humanY});
        visited[humanY][humanX] = false; // Allow starting position even if zombie is there
        bool found = false;

        int dirX[] = {1, -1, 0, 0};
        int dirY[] = {0, 0, 1, -1};

        while (!q.empty()) {
            auto [x, y] = q.front(); q.pop();
            if (x == exitX && y == exitY) {
                found = true;
                break;
            }
            for (int d = 0; d < 4; d++) {
                int nx = x + dirX[d];
                int ny = y + dirY[d];
                if (ny >= 0 && ny < rows && nx >= 0 && nx < cols &&
                    !visited[ny][nx] && maze[ny][nx] != '#') {
                    visited[ny][nx] = true;
                    parent[{nx, ny}] = {x, y};
                    q.push({nx, ny});
                }
            }
        }

        if (found) {
            pair<int, int> cur = {exitX, exitY};
            vector<pair<int, int>> revPath;
            while (cur != make_pair(humanX, humanY)) {
                revPath.push_back(cur);
                cur = parent[cur];
            }
            reverse(revPath.begin(), revPath.end());
            path = revPath;
        }
        return path;
    }

public:
    int getCoins() const { return coins; }
    int getHeartsCollected() const { return heartsCollected; }
    int getZombiesKilled() const { return zombiesKilled; }
    int getExtraLives() const { return extraLives; }
    virtual int getInitialCoins() const = 0;

    virtual void loadFrame() = 0;
    virtual void setupZombies() = 0;

    // Initialize level state
    void initLevel() {
        maze = frame;
        humanX = 2;
        humanY = 1;
        coins = getInitialCoins();
        heartsCollected = 0;
        zombiesKilled = 0;
        extraLives = 0;

        // Find exit position
        exitX = -1;
        exitY = -1;
        for (int y = 0; y < maze.size(); y++) {
            for (int x = 0; x < maze[y].size(); x++) {
                if (maze[y][x] == 'E') {
                    exitX = x;
                    exitY = y;
                    break;
                }
            }
            if (exitX != -1) break;
        }

        // Add hearts to the maze (3 per level)
        hearts.clear();
        for (int i = 0; i < 3; i++) {
            int x, y;
            do {
                y = rand() % maze.size();
                x = rand() % maze[0].size();
            } while (maze[y][x] != ' ' ||
                (x == humanX && y == humanY) ||
                (x == exitX && y == exitY) ||
                find(hearts.begin(), hearts.end(), make_pair(x, y)) != hearts.end());

            hearts.push_back(make_pair(x, y));
            maze[y][x] = char(3);
        }

        setupZombies();
    }
    // Display maze and human
    void displayFrameWithHuman() {
        calculateOffset();
        for (int y = 0; y < maze.size(); y++) {
            for (int x = 0; x < maze[y].length(); x++) {
                if (x == humanX && y == humanY) {
                    setColor(HUMAN_COLOR);
                    setCursor(x, y);
                    cout << "@";
                    setColor(DEFAULT_COLOR);
                }
                else if (maze[y][x] == '#') {
                    setColor(WALL_COLOR);
                    setCursor(x, y);
                    cout << maze[y][x];
                    setColor(DEFAULT_COLOR);
                }
                else if (maze[y][x] == '.') {
                    setColor(COIN_COLOR);
                    setCursor(x, y);
                    cout << maze[y][x];
                    setColor(DEFAULT_COLOR);
                }
                else if (maze[y][x] == char(3)) {
                    setColor(HEART_COLOR);
                    setCursor(x, y);
                    cout << char(3);
                    setColor(DEFAULT_COLOR);
                }
                else if (maze[y][x] == 'E') {
                    setColor(EXIT_COLOR);
                    setCursor(x, y);
                    cout << 'E';
                    setColor(DEFAULT_COLOR);
                }
                else {
                    setCursor(x, y);
                    cout << maze[y][x];
                }
            }
            cout << endl;
        }

        // Display stats centered below the maze
        setCursor(0, maze.size() + 1);
        setColor(YELLOW);
        cout << string((offsetX + maze[0].length() / 2) - 10, ' ') << "Coins: " << coins;
        cout << "  Hearts: " << heartsCollected;
        cout << "  Lives: " << extraLives + 1;
        cout << "  Zombies: " << zombiesKilled;
        setColor(DEFAULT_COLOR);
    }
    // Erase human from maze
    void eraseHuman() {
        setCursor(humanX, humanY);
        if (maze[humanY][humanX] == '.') {
            setColor(COIN_COLOR);
        }
        else if (maze[humanY][humanX] == '#') {
            setColor(WALL_COLOR);
        }
        else if (maze[humanY][humanX] == char(3)) {
            setColor(HEART_COLOR);
        }
        else if (maze[humanY][humanX] == 'E') {
            setColor(EXIT_COLOR);
        }
        cout << maze[humanY][humanX];
        setColor(DEFAULT_COLOR);
        for (auto z : zombies) z->draw(offsetX, offsetY);
    }
    // Draw human at current position
    void drawHuman() {
        setCursor(humanX, humanY);
        if (zombieCaughtHuman()) {
            setColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
            cout << "X";
        }
        else {
            setColor(HUMAN_COLOR);
            cout << "@";
        }
    }
    // Draw stats below maze
    void drawStats() {
        setColor(DEFAULT_COLOR);
        setCursor(0, maze.size() + 1);
        setColor(YELLOW);
        cout << string((offsetX + maze[0].length() / 2) - 10, ' ') << "Coins: " << coins << "      ";
        setCursor(0, maze.size() + 2);
        cout << string((offsetX + maze[0].length() / 2) - 10, ' ') << "Hearts: " << heartsCollected;
        cout << "  Lives: " << extraLives + 1;
        cout << "  Zombies: " << zombiesKilled;
        setColor(DEFAULT_COLOR);
    }
    // Move human based on key input
    void moveHuman(int key) {
        int newX = humanX, newY = humanY;
        switch (key) {
        case 72: newY--; break; // Up
        case 80: newY++; break; // Down
        case 75: newX -= 2; break; // Left
        case 77: newX += 2; break; // Right
        default: return;
        }
        if (canMoveTo(newX, newY)) {
            coins--;  // Deduct coin for each move

            if (maze[newY][newX] == char(3)) {
                maze[newY][newX] = ' ';
                heartsCollected++;
                coins += 25;  // +25 coins for collecting heart
                extraLives++; // Gain an extra life

                // Remove heart from vector
                auto it = find(hearts.begin(), hearts.end(), make_pair(newX, newY));
                if (it != hearts.end()) {
                    hearts.erase(it);
                }
            }
            humanX = newX;
            humanY = newY;
        }
    }
    // Check if human reached exit
    bool reachedExit() {
        return (humanX == exitX && humanY == exitY);
    }
    // Move all zombies
    void moveZombies() {
        for (int i = 0; i < zombies.size(); i++) {
            if (zombies[i]->shouldMove()) {
                int gx = zombies[i]->getX();
                int gy = zombies[i]->getY();
                char under = maze[gy][gx];
                zombies[i]->erase(under, offsetX, offsetY);
                zombies[i]->moveTowards(humanX, humanY, maze);
                zombies[i]->updateMoveTime();
                zombies[i]->draw(offsetX, offsetY);
            }
        }
    }
    int getMazeHeight() {
        return maze.size();
    }
    bool zombieCaughtHuman() {
        for (int i = 0; i < zombies.size(); i++) {
            if (zombies[i]->getX() == humanX && zombies[i]->getY() == humanY) {
                return true;
            }
        }
        return false;
    }

    // Computer mode: move human automatically
    void moveHumanComputerMode() {
        static vector<pair<int, int>> path;
        static int pathIndex = 0;

        // Always recalculate path if blocked or at end
        if (path.empty() || pathIndex >= path.size()) {
            path = findPathToExitAvoidingZombies();
            pathIndex = 0;
        }

        // If still no path, do nothing
        if (path.empty() || pathIndex >= path.size())
            return;

        auto [nextX, nextY] = path[pathIndex];

        // If a zombie is now at the next step, recalc path
        for (auto& z : zombies) {
            if (z->getX() == nextX && z->getY() == nextY) {
                path = findPathToExitAvoidingZombies();
                pathIndex = 0;
                return;
            }
        }

        if (canMoveTo(nextX, nextY)) {
            eraseHuman();
            humanX = nextX;
            humanY = nextY;
            coins--;
            pathIndex++;

            // Check for heart collection
            if (maze[humanY][humanX] == char(3)) {
                maze[humanY][humanX] = ' ';
                heartsCollected++;
                coins += 25;
                extraLives++;

                auto it = find(hearts.begin(), hearts.end(), make_pair(humanX, humanY));
                if (it != hearts.end()) {
                    hearts.erase(it);
                }
            }
        }
    }

    // Destructor: clean up zombies
    virtual ~SurvivalLevel() {
        for (int i = 0; i < (int)zombies.size(); i++) {
            delete zombies[i];
        }
        zombies.clear();
    }
};

// Level1: Easy level
class Level1 : public SurvivalLevel {
public:
    void loadFrame() override {
        frame = {
            "# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #",
            "#                                                                                         #",
            "#   # # #   # #   #   # # #     # # #   #   #   #   # # #   # # # # #   # # #   # #   #",
            "#   #         #   #   #               #       #   #         #           #             #   #",
            "#   #   # #   #   #   #   # # # # #   # # #   #   #   # #   #   # #   #   # # #   # #     #",
            "#                             #                         # #               # #E            #",
            "#   # # #   # # #   # # #   #   # # #   # # #   # # # # # #   # # # # #   # # #   # # #   #",
            "#                                                                                         #",
            "# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #"
        };
    }
    void setupZombies() override {
        for (auto z : zombies) delete z;
        zombies.clear();
        zombies.push_back(new Zombie(18, 7, 500));
        zombies.push_back(new Zombie(70, 4, 700));
    }
    int getInitialCoins() const override { return 150; }
};

// Level2: Medium level
class Level2 : public SurvivalLevel {
public:
    void loadFrame() override {
        frame = {
            "# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #",
            "#                                         #                            #                  #",
            "#   # # #   # #   #   # # #     # # #           #   # # #   # # # # #   # # #   # #   #   #",
            "#   #         #   #   #               #       #   #         #           #             #   #",
            "#   #   # #   #   #   #   # # # # #   # # #   #   #   # #   #   # #   #   # # #   # #     #",
            "#                             #                         # #               # #E            #",
            "#   # # #   # # #   # # #   #   # # #   # # #   # # # # # #   # # # # #   # # #   # # #   #",
            "#                 #                       #                                             # #",
            "#   # # #   # #   #   # # #     # # #   #       #   # # #   # # # # #   # # #   # #   #   #",
            "#   #         #   #   #                       #   #         #           #             #   #",
            "#   #   # #   #   #   #   # # # # #   # # #   #   #   # #   #   # #   #   # # #   # #     #",
            "#                             #                         # #               # #             #",
            "#   # # #   # # #   # # #   #   # # #   # # #   # # # # # #   # # # # #   # # #   # # #   #",
            "#                                                                                         #",
            "# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #"
        };
    }
    void setupZombies() override {
        for (auto z : zombies) delete z;
        zombies.clear();
        zombies.push_back(new Zombie(18, 9, 300));
        zombies.push_back(new Zombie(70, 6, 700));
        zombies.push_back(new Zombie(88, 2, 400));
    }
    int getInitialCoins() const override { return 120; }
};

// Level3: Hard level
class Level3 : public SurvivalLevel {
public:
    void loadFrame() override {
        frame = {
            "# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #",
            "#                 #                       #                           #                 E #",
            "#   # # #   # #   #   # # #     # # #   #       #     # #   # # #   #   #   #   # #   #   #",
            "#   #         #   #   #                       #   #         #           #                 #",
            "#   #   # #   #   #   #   # # # # #   # # #   #   #   # #   #   # #   #   #   #   # #   # #",
            "#                             #                         # #                               #",
            "#   #   # #   #   #   #   # # # # #   # # #   #   #   #         # #   #     # #   # #     #",
            "#                             #                           #                 #             #",
            "#   # # #   # # #     # #   #   # # #   # # #   # #   #   #   # #   # #           #   #   #",
            "#   # # #   # #       # # #     # # #   #   #   #     #     #       #   # # #     #   #   #",
            "#   #         #   #   #                                     #           #             #   #",
            "#   #   # #   #   #   #   # # # #         #   #   #   # #   #   # #   #   #   #   # #     #",
            "#   # # #   # # #     # #   #   #         # #   # #   # #       # #   #   #   #   # # #   #",
            "#                                         #                                               #",
            "#   #   #   # #   #   # # #     #   #   #   #   #   # # #   # # # # #   # # #   # #   #   #",
            "#   #         #   #   #                       #             #           #             #   #",
            "#   #   # #   #   #   #   # # # # #   # # #   #   #   # #   #   # #   #   # # #   # #     #",
            "#                             #                         #                 # #             #",
            "#   #   #     # #     # #   #   # # #   #   #   #   # # #     # # # #     # # #   #   #   #",
            "#   #   #     #   #   # # #     # # #   #   #   #   # # #   # # # # #   # # #   # #   #   #",
            "#   #         #   #   #               #       #             #           #             #   #",
            "#   #   # #   #       #   # # # # #   # # #   #   #   # #   #   # #   #     # #   # #     #",
            "#                             #                         # #               # #             #",
            "#   # # #   # # #   # # #   #   # # #   # # #   # # # # # #   # # # # #   # # #   # # #   #",
            "#                                                                                         #",
            "# # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # # #"
        };
    }
    void setupZombies() override {
        for (auto z : zombies) delete z;
        zombies.clear();
        zombies.push_back(new Zombie(4, 15, 250));
        zombies.push_back(new Zombie(74, 8, 400));
        zombies.push_back(new Zombie(46, 1, 500));
        zombies.push_back(new Zombie(88, 13, 300));
    }
    int getInitialCoins() const override { return 100; }
};

// ====================== SCREEN MANAGEMENT ======================
// Handles all UI screens and prompts
class ScreenManager {
private:
    AccountManager& accountManager; // Reference to account manager
    vector<string> goodbyeMessages = {
        "In the apocalypse, every exit is a new beginning...",
        "Survival isn't about the destination, but the journey through the darkness.",
        "Zombies may end your journey, but never your spirit!",
        "The real victory is in the hearts you save, not the zombies you kill.",
        "In the face of terror, courage is your most powerful weapon.",
        "Survival isn't about coins - it's about choices and resilience.",
        "The real exit was inside you all along - the will to survive.",
        "Every zombie avoided is a battle won in the war for survival.",
        "In the darkness, hope is the light that guides us to safety.",
        "The strongest survivors are forged in the crucible of fear."
    };

public:
    ScreenManager(AccountManager& am) : accountManager(am) {}

    // Show rules and summary screen
    void showRulesScreen() {
        clearScreen();

        auto [width, height] = getConsoleSize();
        int yPos = 2;

        drawCenteredText("ZOMBIE LAND - RULES & GAME SUMMARY", yPos++, BRIGHT_YELLOW);
        drawCenteredText("=================================", yPos++, BRIGHT_YELLOW);
        yPos++;

        drawFancyBox(yPos, 80, height - yPos - 3, BRIGHT_CYAN);
        yPos += 2;

        vector<string> rules = {
            "GAME OBJECTIVE:",
            "Navigate through zombie-infested areas to reach the exit (E) before",
            "your coins run out or zombies catch you!",
            "",
            "CONTROLS:",
            "- Arrow keys to move (Manual Mode)",
            "- Each move costs 1 coin",
            "- Collect hearts (" + string(1, char(3)) + ") for extra lives (+25 coins)",
            "",
            "SCORING:",
            "- +40 points per zombie avoided",
            "- +25 points per heart collected",
            "- -10 points per life used",
            "- +100 bonus for reaching exit",
            "",
            "GAME MODES:",
            "1. MANUAL: You control the survivor (@)",
            "2. COMPUTER: Watch AI navigate automatically",
            "",
            "LEVELS:",
            "1. Outbreak Zone (Easy): 2 zombies, 150 coins",
            "2. Contaminated District (Medium): 3 zombies, 120 coins",
            "3. Dead City Center (Hard): 4 zombies, 100 coins"
        };

        for (const auto& rule : rules) {
            if (rule.empty()) {
                yPos++;
                continue;
            }
            if (rule.find(':') != string::npos) {
                drawCenteredText(rule, yPos++, BRIGHT_GREEN);
            } else {
                drawCenteredText(rule, yPos++, BRIGHT_WHITE);
            }
        }

        yPos += 2;
        drawCenteredText("Press any key to continue...", yPos, BRIGHT_YELLOW);
        _getch();
    }

    // Show loading animation
    void showLoadingScreen() {
        clearScreen();
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
            int consoleWidth = csbi.srWindow.Right - csbi.srWindow.Left + 1;
            int consoleHeight = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

            int y = consoleHeight / 2 - 2;
            drawCenteredText("PREPARING ZOMBIE LAND", y, BRIGHT_YELLOW);

            // Draw progress bar
            int barWidth = 50;
            int barX = (consoleWidth - barWidth) / 2;
            int barY = y + 2;

            gotoXY(barX, barY);
            setColor(BRIGHT_YELLOW);
            cout << "[";
            for (int i = 0; i < barWidth - 2; i++) {
                cout << " ";
            }
            cout << "]";

            // Animate progress
            for (int i = 0; i < barWidth - 2; i++) {
                gotoXY(barX + 1 + i, barY);
                setColor(BRIGHT_GREEN);
                cout << char(219);
                setColor(DEFAULT_COLOR);
                Sleep(100); // 100ms per segment
            }
            Sleep(500);
        }
    }

    // Show title screen
    void showTitleScreen() {
        clearScreen();
        setColor(BRIGHT_GREEN);
        cout << R"(
  ______   ____   __  __  ____  ____  ___    _   _  ____
 |__  / | |  _ \ |  \/  |/ ___||  _ \|_ _|  | \ | |/ ___|
   / /| | | | | || |\/| | |  _ | | | || |   |  \| | |  _
  / /_| |_| |_| || |  | | |_| || |_| || |   | |\  | |_| |
 /____|____|____/ |_|  |_|\____||____/|___| |_| \_|\____|
    )" << endl;

        setColor(BRIGHT_YELLOW);
        cout << R"(
   __    __   ___   _   _   ____   ____
  / /   / _\ / _ \ | \ | | / ___| / ___|
 / /   | | | | | | |  \| | \___ \| |
/ /___ | |_| | |_| | |\  |  ___) | |___
\____/  \__  |\___/ |_| \_| |____/ \____|
    )" << endl;

        setColor(BRIGHT_RED);
        cout << R"(
  /\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\
  |                                                    |
  |                Z O M B I E   L A N D               |
  |                                                    |
  \/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/
    )" << endl;

        drawCenteredText("Press any key to enter the apocalypse...", 20, BRIGHT_GREEN);
        _getch();
    }

    // Show project summary and team
    void showProjectSummary() {
        clearScreen();
        setColor(BRIGHT_CYAN);
        cout << R"(
          _____           _           _      _____
         |  __ \         (_)         | |    / ____|
         | |__) | __ ___  _  ___  ___| |_  | (___  _   _ _ __ ___  _ __ ___   __ _ _ __ _   _
         |  ___/ '__/ _ \| |/ _ \/ __| __|  \___ \| | | | '_ ` _ \| '_ ` _ \ / _` | '__| | | |
         | |   | | | (_) | |  __/ (__| |_   ____) | |_| | | | | | | | | | | | (_| | |  | |_| |
         |_|   |_|  \___/| |\_ \___|\__| |_____/ \__,_|_| |_| |_|_| |_| |_|\__,_|_|   \__, |
                         _/ |                                                             __/ |
                        |__/                                                             |___/
        )" << endl;

        setColor(WHITE);
        drawCenteredText("================================= DEVELOPMENT TEAM ================================", 10);

        drawCenteredText("Tamheed      (SU92-BScbm-F24-083)", 12, BRIGHT_GREEN);
        drawCenteredText("Abdul Rehman (SU92-BScbm-F24-059)", 14, BRIGHT_CYAN);
        drawCenteredText("Ali Abbas    (SU92-BScbm-F24-063)", 16, BRIGHT_YELLOW);

        drawCenteredText("================================== PROJECT DETAILS =================================", 18);
        drawCenteredText("- Course: Object Oriented Programming", 20, BRIGHT_WHITE);
        drawCenteredText("- University: Superior University", 21, BRIGHT_WHITE);

        drawCenteredText("Supervisor: Sir Ilyas", 23, BRIGHT_MAGENTA | FOREGROUND_INTENSITY);

        drawCenteredText("Press any key to continue...", 25, BRIGHT_GREEN);
        _getch();
    }

    // Show game mode selection screen
    void showModeScreen() {
        while (true) {
            clearScreen();
            drawFancyBox(5, 30, 15, BRIGHT_YELLOW);
            drawCenteredText("ZOMBIE LAND", 2, BRIGHT_RED);
            drawCenteredText("===========", 3, BRIGHT_YELLOW);

            drawCenteredText("1. MANUAL MODE (Control the survivor)", 7, BRIGHT_GREEN);
            drawCenteredText("2. COMPUTER MODE (Watch AI survival)", 9, BRIGHT_CYAN);
            drawCenteredText("3. TOP SCORES", 11, BRIGHT_YELLOW);
            drawCenteredText("4. BACK", 13, BRIGHT_RED);
            drawCenteredText("CHOICE: ", 15, BRIGHT_YELLOW);

            char choice = _getch();

            if (choice == '1') {
                currentGameMode = MANUAL;
                return;
            }
            else if (choice == '2') {
                currentGameMode = COMPUTER;
                return;
            }
            else if (choice == '3') {
                showTopScores();
            }
            else if (choice == '4') {
                return;
            }
        }
    }

    // Show top scores screen
    void showTopScores() {
        clearScreen();
        vector<PlayerAccount> topScores = accountManager.getTopScores(5);

        drawFancyBox(5,30, 20, BRIGHT_YELLOW);
        drawCenteredText("TOP SURVIVORS", 2, BRIGHT_YELLOW);
        drawCenteredText("==============", 3, BRIGHT_YELLOW);

        if (topScores.empty()) {
            drawCenteredText("No scores yet! Be the first survivor!", 10, BRIGHT_WHITE);
        }
        else {
            drawCenteredText("Rank  Player          Score", 6, BRIGHT_GREEN);
            drawCenteredText("----  --------------  -----", 7, BRIGHT_GREEN);

            for (int i = 0; i < topScores.size(); i++) {
                string rank = to_string(i + 1) + ".";
                string name = topScores[i].name;
                string score = to_string(topScores[i].highScore);

                string entry = rank + "    " + name + string(15 - name.length(), ' ') + score;

                WORD color;
                if (i == 0) color = BRIGHT_YELLOW | FOREGROUND_INTENSITY;
                else if (i == 1) color = SILVER | FOREGROUND_INTENSITY;
                else if (i == 2) color = BRIGHT_RED | FOREGROUND_INTENSITY;
                else color = BRIGHT_WHITE;

                drawCenteredText(entry, 9 + i, color);
            }
        }

        drawCenteredText("Press any key to continue...", 20, BRIGHT_GREEN);
        _getch();
    }

    // Show level selection screen
    void showLevelScreen(char& currentLevelChar) {
        clearScreen();
        drawFancyBox( 5, 30, 20, BRIGHT_YELLOW);
        drawCenteredText("CHOOSE YOUR APOCALYPSE", 2, BRIGHT_RED);
        drawCenteredText("======================", 3, BRIGHT_YELLOW);

        drawCenteredText("1. OUTBREAK ZONE (Easy)", 7, BRIGHT_GREEN);
        drawCenteredText("   - 150 coins to start", 8, BRIGHT_WHITE);
        drawCenteredText("   - 2 zombies", 9, BRIGHT_WHITE);

        drawCenteredText("2. CONTAMINATED DISTRICT (Medium)", 11, BRIGHT_YELLOW);
        drawCenteredText("   - 120 coins to start", 12, BRIGHT_WHITE);
        drawCenteredText("   - 3 zombies", 13, BRIGHT_WHITE);

        drawCenteredText("3. DEAD CITY CENTER (Hard)", 15, BRIGHT_RED);
        drawCenteredText("   - 100 coins to start", 16, BRIGHT_WHITE);
        drawCenteredText("   - 4 zombies", 17, BRIGHT_WHITE);

        drawCenteredText("4. BACK", 19, BRIGHT_CYAN);
        drawCenteredText("CHOICE: ", 21, BRIGHT_YELLOW);

        char choice = _getch();
        if (choice >= '1' && choice <= '3') {
            currentLevelChar = choice;
        }
    }

    // Show game end screen (win/lose)
    void showGameEndScreen(bool won, int levelScore) {
        clearScreen();

        if (won) {
            setColor(BRIGHT_GREEN);
            cout << R"(
                  __   _____  _   _  __        _____ _   _ _
                  \ \ / / _ \| | | | \ \      / /_ _| \ | | |
                   \ V / | | | | | |  \ \ /\ / / | ||  \| | |
                    | || |_| | |_| |   \ V  V /  | || |\  |_|
                    |_| \___/ \___/     \_/\_/  |___|_| \_(_)
            )" << endl;

            drawCenteredText("YOU ESCAPED THE INFECTION!", 10, BRIGHT_GREEN);
            drawCenteredText("Survival Bonus: +100 coins!", 12, BRIGHT_YELLOW);
        }
        else {
            setColor(BRIGHT_RED);
            cout << R"(
                  __   _____  _   _   _  ___  ____  _____ _
                  \ \ / / _ \| | | | | |/ _ \/ ___|| ____| |
                   \ V / | | | | | | | | | | \___ \|  _| | |
                    | || |_| | |_| | | | |_| |___) | |___|_|
                    |_| \___/ \___/  |_|\___/|____/|_____(_)
            )" << endl;

            drawCenteredText("THE INFECTION HAS TAKEN YOU!", 10, BRIGHT_RED);
        }

        // Automatically progress after 5 seconds
        sleep(5000);
    }

    // Show score breakdown screen
    void showScoreScreen(int remainingCoins, int zombiesKilled,
                         int heartsCollected, int heartsUsed, bool reachedExit,
                         int levelScore, int totalScore) {
        clearScreen();

        // Draw main box
        drawFancyBox(2, 30, 22, BRIGHT_YELLOW);

        // Title
        drawCenteredText("SURVIVAL REPORT", 4, BRIGHT_YELLOW);
        drawCenteredText("================", 5, BRIGHT_YELLOW);

        // Calculate components
        int zombiesScore = zombiesKilled * 40;
        int heartsScore = heartsCollected * 25;
        int heartsPenalty = heartsUsed * 10;
        int exitBonus = reachedExit ? 100 : 0;

        // Display breakdown - properly aligned columns
        int yPos = 7;
        gotoXY(20, yPos); setColor(BRIGHT_WHITE); cout << " \t\t\t\t\t\t\t\t\t REMAINING COINS:";
        gotoXY(45, yPos); setColor(BRIGHT_YELLOW); cout << "\t\t\t\t\t\t\t\t\t+" << remainingCoins;
        yPos += 2;

        gotoXY(20, yPos); setColor(BRIGHT_WHITE); cout << "\t\t\t\t\t\t\t\t\tZOMBIES ELIMINATED:";
        gotoXY(45, yPos); setColor(BRIGHT_YELLOW); cout << "\t\t\t\t\t\t\t\t\t+" << zombiesScore << " (" << zombiesKilled << " x 40)";
        yPos += 2;

        gotoXY(20, yPos); setColor(BRIGHT_WHITE); cout << "\t\t\t\t\t\t\t\t\tHEARTS COLLECTED:";
        gotoXY(45, yPos); setColor(BRIGHT_YELLOW); cout << "\t\t\t\t\t\t\t\t\t+" << heartsScore << " (" << heartsCollected << " x 25)";
        yPos += 2;

        gotoXY(20, yPos); setColor(BRIGHT_WHITE); cout << "\t\t\t\t\t\t\t\t\tHEARTS USED:";
        gotoXY(45, yPos); setColor(BRIGHT_RED); cout << "\t\t\t\t\t\t\t\t\t-" << heartsPenalty << " (" << heartsUsed << " x 10)";
        yPos += 2;

        if (reachedExit) {
            gotoXY(20, yPos); setColor(BRIGHT_WHITE); cout << "\t\t\t\t\t\t\t\t\tESCAPE BONUS:";
            gotoXY(45, yPos); setColor(BRIGHT_GREEN); cout << "\t\t\t\t\t\t\t\t\t+" << exitBonus;
            yPos += 2;
        }

        // Divider line
        drawHorizontalLine( yPos, 30, BRIGHT_WHITE);
        yPos += 2;

        // Scores
        gotoXY(20, yPos); setColor(BRIGHT_WHITE); cout << "\t\t\t\t\t\t\t\t\tLEVEL SCORE:";
        gotoXY(45, yPos); setColor(BRIGHT_YELLOW); cout <<"\t\t\t\t\t\t\t\t\t" <<levelScore;
        yPos += 2;

        gotoXY(20, yPos); setColor(BRIGHT_WHITE); cout << "\t\t\t\t\t\t\t\t\tTOTAL SCORE:";
        gotoXY(45, yPos); setColor(BRIGHT_GREEN); cout <<"\t\t\t\t\t\t\t\t\t"<< totalScore;
        yPos += 3;

        // Wait for key press before continuing
        drawCenteredText("Press any key to continue...", yPos, BRIGHT_WHITE);
        _getch();
    }

    // Prompt to play again or quit
    void showPlayAgainPrompt(bool& playAgain, bool& returnToMenu) {
        clearScreen();
        drawFancyBox( 5, 30, 15, BRIGHT_YELLOW);
        drawCenteredText("SURVIVAL COMPLETE", 2, BRIGHT_YELLOW);
        drawCenteredText("=================", 3, BRIGHT_YELLOW);

        drawCenteredText("1. Fight another outbreak", 7, BRIGHT_GREEN);
        drawCenteredText("2. Return to main camp", 9, BRIGHT_CYAN);
        drawCenteredText("3. Quit the fight", 11, BRIGHT_RED);
        drawCenteredText("CHOICE: ", 13, BRIGHT_YELLOW);

        char choice = _getch();

        if (choice == '1') {
            playAgain = true;
            returnToMenu = false;
        }
        else if (choice == '2') {
            playAgain = false;
            returnToMenu = true;
        }
        else if (choice == '3') {
            playAgain = false;
            returnToMenu = false;
        }
    }

    // Show goodbye screen with random message
    void showGoodbyeScreen() {
        clearScreen();

        // Select random message
        int index = rand() % goodbyeMessages.size();
        string message = goodbyeMessages[index];

        setColor(BRIGHT_CYAN);
        cout << R"(
            _____                 _       _           _
           |  __ \               | |     | |         | |
           | |  \/ ___   ___   __| | ___ | |__   ___ | |
           | | __ / _ \ / _ \ / _` |/ _ \| '_ \ / _ \| |
           | |_\ \ (_) | (_) | (_| | (_) | |_) | (_) |_|
            \____/\___/ \___/ \__,_|\___/|_.__/ \___/(_)
        )" << endl;

        drawCenteredText(message, 12, BRIGHT_YELLOW);
        drawCenteredText("Thank you for playing Zombie Land!", 15, BRIGHT_WHITE);

        sleep(5000);
    }
};

// ====================== MAIN GAME LOOP ======================
// Entry point for the game
int main() {
    // Set console size for game
    system("mode con: cols=100 lines=30");

    srand(time(0)); // Seed random
    AccountManager accountManager;
    ScreenManager screenManager(accountManager);

    // Check minimum console size
    auto [width, height] = getConsoleSize();
    if (width < 50 || height < 20) {
        clearScreen();
        drawCenteredText("Error: Console too small", height/2, BRIGHT_RED);
        drawCenteredText("Please resize to at least 50x20", height/2+1, BRIGHT_WHITE);
        _getch();
        return 1;
    }

    // Initial screens
    screenManager.showLoadingScreen();
    screenManager.showTitleScreen();
    screenManager.showProjectSummary();
    screenManager.showRulesScreen();  // Show rules
    accountManager.showLoginSignup(); // Login/signup

    // Main menu/game loop
    while (true) {
        char currentLevelChar = '1';
        int totalScore = 0;
        bool playAgain = true;
        bool returnToMenu = false;

        while (playAgain) {
            screenManager.showModeScreen();
            screenManager.showLevelScreen(currentLevelChar);

            if (currentLevelChar == '4') {
                returnToMenu = true;
                break;
            }

            SurvivalLevel* level = nullptr;
            int levelNumber = 0;
            switch (currentLevelChar) {
                case '1': level = new Level1(); levelNumber = 1; break;
                case '2': level = new Level2(); levelNumber = 2; break;
                case '3': level = new Level3(); levelNumber = 3; break;
                default: continue;
            }

            // Initialize level
            level->loadFrame();
            level->initLevel();

            // Show level intro
            clearScreen();
            drawFancyBox(5,30,10, BRIGHT_YELLOW);
            drawCenteredText("PREPARE FOR OUTBREAK LEVEL " + to_string(levelNumber), 7, BRIGHT_RED);
            drawCenteredText("Coins: " + to_string(level->getInitialCoins()), 9, BRIGHT_YELLOW);
            drawCenteredText("Press any key to start...", 11, BRIGHT_WHITE);
            _getch();

            // Game variables
            bool gameEnded = false;
            bool gameWon = false;
            int heartsUsed = 0;

            // Main game loop for the level
            level->displayFrameWithHuman();
            while (!gameEnded) {
                // Handle input or AI movement
                if (currentGameMode == MANUAL) {
                    int key = getKeyPress();
                    if (key == 224) { // Arrow key
                        key = getKeyPress();
                        level->eraseHuman();
                        level->moveHuman(key);
                        level->drawHuman();
                    }
                }
                else { // COMPUTER mode
                    level->eraseHuman();
                    level->moveHumanComputerMode();
                    level->drawHuman();
                }

                // Move zombies
                level->moveZombies();

                // Check for zombie encounter
                if (level->zombieCaughtHuman()) {
                    if (level->getExtraLives() > 0) {
                        // Use an extra life and restart level
                        level->eraseHuman();
                        heartsUsed++;
                        level->initLevel();
                        level->displayFrameWithHuman();

                        // Flash screen for effect
                        setColor(BACKGROUND_RED | BRIGHT_WHITE);
                        clearScreen();
                        sleep(200);
                        level->displayFrameWithHuman();
                    }
                    else {
                        gameEnded = true;
                        gameWon = false;
                    }
                }

                // Check exit condition
                if (level->reachedExit()) {
                    gameEnded = true;
                    gameWon = true;
                }

                // Check coin exhaustion
                if (level->getCoins() <= 0) {
                    gameEnded = true;
                    gameWon = false;
                }

                level->drawStats();
                sleep(100);
            }

            // Save level stats before deleting
            int remainingCoins = level->getCoins();
            int zombiesKilled = level->getZombiesKilled();
            int heartsCollected = level->getHeartsCollected();

            // Calculate level score
            int levelScore = remainingCoins +
                            (zombiesKilled * 40) +
                            (heartsCollected * 25) -
                            (heartsUsed * 10);

            if (gameWon) {
                levelScore += 100; // Escape bonus
            }

            totalScore += levelScore;

            // Show end screens
            screenManager.showGameEndScreen(gameWon, levelScore);
            screenManager.showScoreScreen(
                remainingCoins,
                zombiesKilled,
                heartsCollected,
                heartsUsed,
                gameWon,
                levelScore,
                totalScore
            );

            // Clean up level
            delete level;

            // Update account stats
            accountManager.updateAccountStats(
                totalScore,
                zombiesKilled,
                heartsCollected
            );

            // Ask to play again or quit
            screenManager.showPlayAgainPrompt(playAgain, returnToMenu);
        }

        if (returnToMenu) {
            continue;
        }

        // Show goodbye screen if not returning to menu
        screenManager.showGoodbyeScreen();
        break;
    }

    return 0;
}
