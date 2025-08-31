# Zombie Land - Console Survival Game

## Overview

**Zombie Land** is a console-based survival game written in C++. Navigate through zombie-infested mazes, collect coins and hearts, avoid zombies, and reach the exit to survive. The game features multiple levels, manual and AI modes, user accounts, and a scoring system.

---

## Features

- **Multiple Levels:** Three difficulty levels (Easy, Medium, Hard) with unique mazes and zombie counts.
- **Game Modes:** 
  - Manual: Control the survivor using arrow keys.
  - Computer: Watch AI navigate the maze automatically.
- **User Accounts:** Login/Signup system with persistent stats (high score, zombies killed, hearts collected, games played).
- **Scoring System:** Earn points for surviving, collecting hearts, and avoiding zombies.
- **Colorful Console UI:** Uses Windows console colors and ASCII art for immersive experience.
- **Statistics & Leaderboard:** View top scores and personal achievements.
- **Extra Lives:** Collect hearts for extra lives and bonus coins.
- **Detailed End-of-Game Reports:** See breakdown of your performance after each game.

---

## Gameplay

### Objective

- Reach the exit (`E`) before your coins run out or zombies catch you.

### Controls

- **Manual Mode:** Use arrow keys to move (`@`).
  - Each move costs 1 coin.
  - Collect hearts (`♥`) for extra lives (+25 coins).
- **Computer Mode:** AI automatically finds the safest path to the exit.

### Scoring

- +40 points per zombie avoided
- +25 points per heart collected
- -10 points per life used
- +100 bonus for reaching exit
- Remaining coins add to score

---

## Installation

### Prerequisites

- Windows OS (uses `<windows.h>` and console APIs)
- C++ Compiler (e.g., MSVC, MinGW)
- Console window with minimum size 50x20

### Build & Run

1. **Clone or Download the Repository**
2. **Compile the Code**
   - Using g++:
     ```
     g++ -o ZombieLand game1.cpp -std=c++11
     ```
   - Or use your preferred C++ IDE.
3. **Run the Executable**
   ```
   ZombieLand.exe
   ```

---

## Usage

1. **Start the Game**
   - Loading and title screens will appear.
2. **Login or Sign Up**
   - Create a new account or login to existing one.
3. **View Rules & Project Info**
   - Read game rules and credits.
4. **Choose Game Mode**
   - Manual or Computer (AI).
5. **Select Level**
   - Outbreak Zone (Easy), Contaminated District (Medium), Dead City Center (Hard).
6. **Play**
   - Navigate the maze, collect coins/hearts, avoid zombies, reach the exit.
7. **View Score**
   - See detailed breakdown and leaderboard.
8. **Replay or Quit**
   - Play again, return to menu, or exit.

---

## File Structure

- `game1.cpp` : Main source code (game logic, UI, account management)
- `accounts.txt` : User account data (created at runtime)
- `README.md` : Project documentation

---

## Credits

- **Developers:**
  - Tamheed (SU92-BScbm-F24-083)
  - Abdul Rehman (SU92-BScbm-F24-059)
  - Ali Abbas (SU92-BScbm-F24-063)
- **Supervisor:** Sir Ilyas
- **Course:** Object Oriented Programming
- **University:** Superior University

---

## Screenshots


**Game Mode**

![alt text](image.png)


**Score Compartion with other player**

![alt text](image-2.png)


**Map Layout**

![alt text](image-3.png)


**Score report**

![alt text](image-1.png)


**Good Bye with different Motivation line according to game**

![alt text](image-4.png)

---

## Customization

- **Levels:** Modify or add new maze layouts in the `Level1`, `Level2`, `Level3` classes.
- **Scoring:** Adjust scoring rules in the `ScreenManager::showScoreScreen` and main loop.
- **Account System:** Extend `PlayerAccount` struct for more stats.

---

## Troubleshooting

- **Console Too Small:** Resize your console window to at least 50x20.
- **Windows Only:** The game uses Windows-specific APIs; not compatible with Linux/Mac.

---

## License

This project is for educational purposes. Contact the authors for reuse or modification permissions.

---

## Contact

For questions or contributions, reach out to the development team of Tamheed Tariq.

