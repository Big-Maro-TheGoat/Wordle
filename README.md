<div align="center">

# WORDLE

**A desktop Wordle game built in C++ and Raylib for our Data Structures & Algorithms (DSA) course at MIU.**

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Raylib](https://img.shields.io/badge/GUI-Raylib-000000?style=for-the-badge&logo=raylib&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Windows%20x64-0078D6?style=for-the-badge&logo=windows&logoColor=white)
![IDE](https://img.shields.io/badge/IDE-Visual%20Studio-5C2D91?style=for-the-badge&logo=visualstudio&logoColor=white)

<br />

### [Download & Play (Windows EXE)](https://drive.google.com/file/d/1lt7G3_j6s95gme50KrEfYBqURTjmnwBb/view?usp=sharing)

</div>

> [!CAUTION]
> **FOR FELLOW STUDENTS: DO NOT COPY THIS REPOSITORY FOR YOUR COURSE PROJECT.**
> Plagiarism checks are enforced on submissions, and copying any part of this code will get you flagged.
>
> Instead, use this only as a reference for ideas and try building your own implementation from scratch. If you get stuck or want help understanding how any of the data structures work, feel free to reach out to me—I am happy to help.

<!-- Optional: Drop a screenshot in an images/ folder and uncomment the line below -->
<!-- ![Gameplay Screenshot](images/screenshot.png) -->

---

## Play Directly (No Setup Required)

1. Download the ZIP archive from the **[Google Drive link](https://drive.google.com/file/d/1lt7G3_j6s95gme50KrEfYBqURTjmnwBb/view?usp=sharing)**.
2. Extract **all files** into a folder (keep `words.txt` and `icon.png` in the same folder as the `.exe`).
3. Double-click **`Wordle.exe`** to launch.

> [!NOTE]
> Because the executable is unsigned, Windows Defender SmartScreen may display *"Windows protected your PC"* on the first launch. Click **More info → Run anyway** to start the game.

---

## Features

- **Classic 5-Letter Wordle:** 2,309 curated words with standard green, yellow, and gray feedback rules.
- **Interactive UI:** Supports both physical keyboard typing and a clickable on-screen keyboard with live color tracking.
- **Built-In Hint System:** Generates top-ranked 5-letter word suggestions based on your current board clues—click any hint to auto-fill it.
- **Live Leaderboard & Persistence:** Tracks player scores and displays the Top 10 leaderboard, automatically saved locally in `leaderboard.txt`.
- **Auto-Scaling Fullscreen:** Resizable window with borderless fullscreen (`F11`) that scales cleanly to any monitor aspect ratio.

---

## Data Structures & Architecture

This project separates the pure C++ game engine from the Raylib GUI, using custom-built data structures under the hood:

| Data Structure | File | Role in the Game |
| :--- | :--- | :--- |
| **Hash Table** | `HashTable.cpp` | Fast $O(1)$ average-time dictionary lookup and guess validation |
| **Trie** | `Trie.cpp` | Prefix tree traversal and constraint filtering for candidate hint words |
| **Max-Heap** | `MaxHeap.cpp` | Priority queue ranking candidate words to surface the best hints |
| **AVL Tree** | `AVLTree.cpp` | Self-balancing BST maintaining sorted player scores and Top-10 rankings |
| **Game Controller** | `GameController.cpp` | Coordinates game state, scoring rules, and file I/O |
| **Raylib GUI** | `Main.cpp` | 60 FPS immediate-mode UI, scaled `Camera2D` layout, and screen navigation |

---

## Controls & Scoring

- **Type / Click Keys:** Enter letters, `Enter` to submit a guess, `Backspace` / `DEL` to erase.
- **`F11` (or `FULL` button):** Toggle borderless fullscreen anytime.
- **`ESC`:** Return from the Leaderboard or Credits screen.
- **Scoring:** Win on guess 1 for **600 pts** (`-100 pts` per additional guess, `-25 pts` per hint used).

---

## Build from Source (Visual Studio)

Want to explore or modify the code? Clone the repository directly into Visual Studio:

1. Clone the repository:
   ```bash
   git clone [https://github.com/YOUR_USERNAME/YOUR_REPO.git](https://github.com/YOUR_USERNAME/YOUR_REPO.git)
   ```
2. Open the `.sln` file in **Visual Studio**.
3. Set the top toolbar platform to **`x64`** (`Debug` for development, `Release` for exporting an `.exe`).
4. Press **`F5`** to build and run.

> [!TIP]
> Make sure the platform dropdown is set to **`x64`** (not `x86`), as the bundled `raylib.lib` targets 64-bit Windows.

---

## Project Structure

```text
├── Main.cpp              # Raylib GUI & 60 FPS game loop
├── GameController.cpp/h  # Core game logic & state management
├── Models.h              # Shared structs, enums, and constants
├── HashTable.cpp/h       # Dictionary lookup & validation
├── Trie.cpp/h            # Word matching engine
├── MaxHeap.cpp/h         # Hint ranking priority queue
├── AVLTree.cpp/h         # Live leaderboard storage
├── words.txt             # 2,309-word dictionary
├── icon.png / icon.ico   # Window and executable icons
└── raylib/               # Bundled Raylib headers & x64 library
```

---

## Team

| Member | Contribution |
| :--- | :--- |
| **Marwan** | Team Lead, Game Controller, GUI & Integration |
| **Mokhtar** | Hash Table — Dictionary & Validation |
| **Nour** | Trie — Word Matching Engine |
| **Ismail** | Max-Heap — Hint Ranking System |
| **Ali** | AVL Tree — Live Leaderboard & Rankings |
