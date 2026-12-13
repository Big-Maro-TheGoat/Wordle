#include "raylib.h"
#undef GRAY
#undef YELLOW
#undef GREEN

#include "GameController.h"

#include <array>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>

using namespace std;


#ifdef _WIN32
#pragma comment(lib, "shell32.lib")
extern "C" void* __stdcall ShellExecuteA(void* hwnd, const char* lpOperation, const char* lpFile, const char* lpParameters, const char* lpDirectory, int nShowCmd);
#endif

static void openLinkFast(const string& url) {
#ifdef _WIN32
    ShellExecuteA(nullptr, "open", url.c_str(), nullptr, nullptr, 1);
#else
    OpenURL(url.c_str());
#endif
}

enum class Screen {
    LOGIN,
    PLAYING,
    LEADERBOARD,
    CREDITS 
};


struct CreditEntry {
    string name;
    string role;
    string linkLabel;
    string url;
};

const int WIN_W = 960;
const int WIN_H = 720;

const Color BG_DARK = { 18, 18, 19, 255 };
const Color PANEL_BG = { 27, 27, 30, 255 };
const Color PANEL_BORDER = { 52, 52, 58, 255 };
const Color BORDER_DIM = { 58, 58, 60, 255 };
const Color BORDER_ACTIVE = { 135, 136, 140, 255 };
const Color TILE_GREEN = { 83, 141, 78, 255 };
const Color TILE_YELLOW = { 181, 159, 59, 255 };
const Color TILE_GRAY = { 58, 58, 60, 255 };
const Color KEY_DEFAULT = { 115, 117, 120, 255 };
const Color ACCENT_BLUE = { 59, 130, 246, 255 };
const Color LOSS_RED = { 210, 75, 75, 255 };
const Color TEXT_WHITE = { 242, 242, 245, 255 };
const Color TEXT_MUTED = { 150, 152, 158, 255 };
const Color GOLD_COL = { 235, 195, 70, 255 };
const Color SILVER_COL = { 195, 200, 210, 255 };
const Color BRONZE_COL = { 205, 135, 80, 255 };

static Color brighten(Color c, int amount) {
    auto clampByte = [](int v) -> unsigned char {
        return static_cast<unsigned char>(v > 255 ? 255 : (v < 0 ? 0 : v));
        };
    return { clampByte(c.r + amount), clampByte(c.g + amount), clampByte(c.b + amount), c.a };
}

static Color tileToColor(TileColor tc) {
    if (tc == TileColor::GREEN)  return TILE_GREEN;
    if (tc == TileColor::YELLOW) return TILE_YELLOW;
    if (tc == TileColor::GRAY)   return TILE_GRAY;
    return BG_DARK;
}

static int colorPriority(TileColor tc) {
    if (tc == TileColor::GREEN)  return 3;
    if (tc == TileColor::YELLOW) return 2;
    if (tc == TileColor::GRAY)   return 1;
    return 0;
}

static string toUpperStr(const string& s) {
    string out = s;
    for (char& ch : out) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return out;
}

static void drawCenteredText(Font font, const string& text, Rectangle box, float fontSize, Color color) {
    Vector2 size = MeasureTextEx(font, text.c_str(), fontSize, 1.0f);
    Vector2 pos = {
        box.x + (box.width - size.x) * 0.5f,
        box.y + (box.height - size.y) * 0.5f
    };
    DrawTextEx(font, text.c_str(), pos, fontSize, 1.0f, color);
}

static bool drawButton(Font font, Rectangle rect, const string& label, Color bg, float fontSize, Vector2 mousePos, bool& anyHover, bool enabled = true) {
    bool hovered = enabled && CheckCollisionPointRec(mousePos, rect);
    if (hovered) anyHover = true;

    Color fill = !enabled ? Color{ 42, 42, 46, 255 } : (hovered ? brighten(bg, 18) : bg);
    Color textCol = enabled ? TEXT_WHITE : TEXT_MUTED;

    DrawRectangleRounded(rect, 0.2f, 8, fill);
    drawCenteredText(font, label, rect, fontSize, textCol);

    return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

static array<TileColor, ALPHABET_SIZE> computeKeyColors(const vector<GuessRow>& board) {
    array<TileColor, ALPHABET_SIZE> keyColors;
    keyColors.fill(TileColor::EMPTY);

    for (const auto& row : board) {
        for (int i = 0; i < WORD_LENGTH; i++) {
            int idx = row.word[i] - 'a';
            if (idx >= 0 && idx < ALPHABET_SIZE) {
                if (colorPriority(row.colors[i]) > colorPriority(keyColors[idx])) {
                    keyColors[idx] = row.colors[i];
                }
            }
        }
    }
    return keyColors;
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    // edit your team names, roles, and links here (leave url empty to hide a button)
    const vector<CreditEntry> credits = {
        { "Marwan", "Team Lead & Game Design & Interface",  "GITHUB", "https://github.com/Big-Maro-TheGoat" },
        { "Mokhtar",    "Dictionary & Validation",  "GITHUB", "https://github.com/mo5o" },
        { "Nour",      "Word Matching Engine",     "GITHUB", "https://github.com/Noureldin007" },
        { "Ismail",    "Hint Ranking System",      "GITHUB", "https://github.com/ismail-boomtakh" },
        { "Ali",       "Rankings & Leaderboard",   "GITHUB", "https://github.com/NulllTone" }
    };
    const string PROJECT_REPO_URL = "https://github.com/Big-Maro-TheGoat/Wordle";

    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(WIN_W, WIN_H, "WORDLE");
    if (FileExists("icon.png")) {
        Image icon = LoadImage("icon.png");
        ImageFormat(&icon, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8); // ensures 32-bit RGBA for Windows
        SetWindowIcon(icon);
        UnloadImage(icon);
    }
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    bool customFontLoaded = false;
    Font font = GetFontDefault();
    if (FileExists("C:/Windows/Fonts/segoeuib.ttf")) {
        font = LoadFontEx("C:/Windows/Fonts/segoeuib.ttf", 64, nullptr, 0);
        SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
        customFontLoaded = true;
    }
    else if (FileExists("C:/Windows/Fonts/arialbd.ttf")) {
        font = LoadFontEx("C:/Windows/Fonts/arialbd.ttf", 64, nullptr, 0);
        SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
        customFontLoaded = true;
    }

    GameController game("words.txt", "leaderboard.txt");
    bool initialized = game.initialize();

    Screen screen = Screen::LOGIN;
    Screen previousScreen = Screen::LOGIN;

    string usernameInput = "";
    string loginError = "";
    string currentGuess = "";
    vector<string> activeHints;

    string toastMessage = "";
    float toastTimer = 0.0f;

    auto showToast = [&](const string& msg) {
        toastMessage = msg;
        toastTimer = 2.0f;
        };

    auto submitCurrentGuess = [&]() {
        if (game.getStatus() != GameStatus::PLAYING) return;

        GuessResult res = game.submitGuess(currentGuess);
        if (res == GuessResult::ACCEPTED) {
            currentGuess.clear();
            activeHints.clear();
        }
        else if (res == GuessResult::INVALID_FORMAT) {
            showToast("ENTER A 5-LETTER WORD");
        }
        else if (res == GuessResult::NOT_IN_DICTIONARY) {
            showToast("NOT IN WORD LIST");
        }
        };

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_F11)) {
            ToggleBorderlessWindowed();
        }

        float dt = GetFrameTime();
        if (toastTimer > 0.0f) {
            toastTimer -= dt;
            if (toastTimer < 0.0f) toastTimer = 0.0f;
        }

        float scaleX = static_cast<float>(GetScreenWidth()) / WIN_W;
        float scaleY = static_cast<float>(GetScreenHeight()) / WIN_H;
        float scale = (scaleX < scaleY) ? scaleX : scaleY;

        Camera2D camera = { 0 };
        camera.zoom = scale;
        camera.offset = {
            (GetScreenWidth() - WIN_W * scale) * 0.5f,
            (GetScreenHeight() - WIN_H * scale) * 0.5f
        };

        Vector2 mousePos = GetScreenToWorld2D(GetMousePosition(), camera);
        bool isFullscreen = IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE);
        bool anyHover = false;

        if (initialized) {
            if (screen == Screen::LOGIN) {
                int key = GetCharPressed();
                while (key > 0) {
                    if (key >= 33 && key <= 125 && usernameInput.size() < 16) {
                        usernameInput += static_cast<char>(key);
                        loginError.clear();
                    }
                    key = GetCharPressed();
                }
                if (IsKeyPressed(KEY_BACKSPACE) && !usernameInput.empty()) {
                    usernameInput.pop_back();
                }
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
                    if (game.setUsername(usernameInput)) {
                        game.startNewRound();
                        currentGuess.clear();
                        activeHints.clear();
                        toastTimer = 0.0f;
                        screen = Screen::PLAYING;
                    }
                    else {
                        loginError = "Enter a valid player name (no spaces)";
                    }
                }
            }
            else if (screen == Screen::PLAYING) {
                if (game.getStatus() == GameStatus::PLAYING) {
                    int key = GetCharPressed();
                    while (key > 0) {
                        char ch = static_cast<char>(tolower(static_cast<unsigned char>(key)));
                        if (ch >= 'a' && ch <= 'z' && currentGuess.size() < WORD_LENGTH) {
                            currentGuess += ch;
                        }
                        key = GetCharPressed();
                    }
                    if (IsKeyPressed(KEY_BACKSPACE) && !currentGuess.empty()) {
                        currentGuess.pop_back();
                    }
                    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
                        submitCurrentGuess();
                    }
                }
                else if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
                    game.startNewRound();
                    currentGuess.clear();
                    activeHints.clear();
                }
            }
            else if (screen == Screen::LEADERBOARD) {
                if (IsKeyPressed(KEY_ESCAPE)) {
                    screen = previousScreen;
                }
            }
            else if (screen == Screen::CREDITS) {
                if (IsKeyPressed(KEY_ESCAPE)) {
                    screen = Screen::LOGIN;
                }
            }
        }

        BeginDrawing();
        ClearBackground(BG_DARK);
        BeginMode2D(camera);

        if (!initialized) {
            drawCenteredText(font, "ERROR: COULD NOT LOAD words.txt", { 0, 0, (float)WIN_W, (float)WIN_H }, 28, LOSS_RED);
        }
        else if (screen == Screen::LOGIN) {
            if (drawButton(font, { 812, 20, 120, 34 }, isFullscreen ? "WINDOW" : "FULLSCREEN", TILE_GRAY, 15, mousePos, anyHover)) {
                ToggleBorderlessWindowed();
            }

            Rectangle card = { 230, 130, 500, 460 };
            DrawRectangleRounded(card, 0.06f, 12, PANEL_BG);
            DrawRectangleRoundedLinesEx(card, 0.06f, 12, 1.5f, PANEL_BORDER);

            const char logoLetters[6] = { 'W', 'O', 'R', 'D', 'L', 'E' };
            const Color logoColors[6] = { TILE_GREEN, TILE_GRAY, TILE_YELLOW, TILE_GREEN, TILE_GRAY, TILE_GREEN };
            for (int i = 0; i < 6; i++) {
                Rectangle tile = { 304.0f + i * 60.0f, 170.0f, 52.0f, 52.0f };
                DrawRectangleRounded(tile, 0.16f, 8, logoColors[i]);
                drawCenteredText(font, string(1, logoLetters[i]), tile, 30, TEXT_WHITE);
            }

            drawCenteredText(font, "GUESS THE 5-LETTER WORD IN 6 TRIES", { 230, 236, 500, 24 }, 15, TEXT_MUTED);
            DrawTextEx(font, "PLAYER NAME", { 290, 284 }, 15, 1.0f, TEXT_MUTED);

            Rectangle inputBox = { 290, 308, 380, 50 };
            DrawRectangleRounded(inputBox, 0.16f, 8, BG_DARK);
            DrawRectangleRoundedLinesEx(inputBox, 0.16f, 8, 2.0f, BORDER_ACTIVE);

            bool showCursor = (static_cast<int>(GetTime() * 2.0) % 2) == 0;
            string displayText = usernameInput + (showCursor ? "|" : "");
            DrawTextEx(font, displayText.c_str(), { inputBox.x + 16, inputBox.y + 13 }, 24, 1.0f, TEXT_WHITE);

            if (!loginError.empty()) {
                drawCenteredText(font, loginError, { 290, 366, 380, 22 }, 15, LOSS_RED);
            }

            if (drawButton(font, { 290, 398, 380, 48 }, "PLAY", TILE_GREEN, 22, mousePos, anyHover)) {
                if (game.setUsername(usernameInput)) {
                    game.startNewRound();
                    currentGuess.clear();
                    activeHints.clear();
                    toastTimer = 0.0f;
                    screen = Screen::PLAYING;
                }
                else {
                    loginError = "Enter a valid player name (no spaces)";
                }
            }

            // leaderboard and credits buttons side-by-side
            if (drawButton(font, { 290, 460, 184, 44 }, "LEADERBOARD", TILE_GRAY, 17, mousePos, anyHover)) {
                previousScreen = Screen::LOGIN;
                screen = Screen::LEADERBOARD;
            }
            if (drawButton(font, { 486, 460, 184, 44 }, "CREDITS", TILE_GRAY, 17, mousePos, anyHover)) {
                screen = Screen::CREDITS;
            }

            drawCenteredText(font, "Press F11 anytime for fullscreen", { 230, 534, 500, 22 }, 14, TEXT_MUTED);
        }
        else if (screen == Screen::PLAYING) {
            DrawRectangle(-2000, 0, WIN_W + 4000, 64, PANEL_BG);
            DrawLine(-2000, 64, WIN_W + 2000, 64, PANEL_BORDER);

            int rank = game.getPlayerRank();
            string rankText = (rank != -1) ? ("#" + to_string(rank)) : "UNRANKED";
            string playerInfo = game.getUsername() + "  |  RANK " + rankText;
            DrawTextEx(font, playerInfo.c_str(), { 28, 23 }, 18, 1.0f, TEXT_MUTED);

            drawCenteredText(font, "WORDLE", { 0, 0, (float)WIN_W, 64 }, 32, TEXT_WHITE);

            if (drawButton(font, { 622, 15, 66, 34 }, isFullscreen ? "WIN" : "FULL", TILE_GRAY, 15, mousePos, anyHover)) {
                ToggleBorderlessWindowed();
            }
            if (drawButton(font, { 700, 15, 110, 34 }, "RANKS", TILE_GRAY, 16, mousePos, anyHover)) {
                previousScreen = Screen::PLAYING;
                screen = Screen::LEADERBOARD;
            }
            if (drawButton(font, { 822, 15, 110, 34 }, "MENU", TILE_GRAY, 16, mousePos, anyHover)) {
                usernameInput = game.getUsername();
                loginError.clear();
                screen = Screen::LOGIN;
            }

            if (toastTimer > 0.0f) {
                Rectangle toastBox = { 175, 69, 310, 28 };
                DrawRectangleRounded(toastBox, 0.35f, 8, { 240, 240, 245, 255 });
                drawCenteredText(font, toastMessage, toastBox, 15, BG_DARK);
            }

            const auto& board = game.getBoard();
            GameStatus status = game.getStatus();

            const float tileSize = 56.0f;
            const float tileGap = 8.0f;
            const float gridStartX = 174.0f;
            const float gridStartY = 104.0f;

            for (int r = 0; r < MAX_ATTEMPTS; r++) {
                for (int c = 0; c < WORD_LENGTH; c++) {
                    Rectangle tile = {
                        gridStartX + c * (tileSize + tileGap),
                        gridStartY + r * (tileSize + tileGap),
                        tileSize,
                        tileSize
                    };

                    if (r < static_cast<int>(board.size())) {
                        DrawRectangleRounded(tile, 0.14f, 8, tileToColor(board[r].colors[c]));
                        char upper = static_cast<char>(toupper(static_cast<unsigned char>(board[r].word[c])));
                        drawCenteredText(font, string(1, upper), tile, 32, TEXT_WHITE);
                    }
                    else if (r == static_cast<int>(board.size()) && status == GameStatus::PLAYING && c < static_cast<int>(currentGuess.size())) {
                        DrawRectangleRounded(tile, 0.14f, 8, BG_DARK);
                        DrawRectangleRoundedLinesEx(tile, 0.14f, 8, 2.0f, BORDER_ACTIVE);
                        char upper = static_cast<char>(toupper(static_cast<unsigned char>(currentGuess[c])));
                        drawCenteredText(font, string(1, upper), tile, 32, TEXT_WHITE);
                    }
                    else {
                        DrawRectangleRounded(tile, 0.14f, 8, BG_DARK);
                        DrawRectangleRoundedLinesEx(tile, 0.14f, 8, 2.0f, BORDER_DIM);
                    }
                }
            }

            auto keyColors = computeKeyColors(board);
            const string kbRows[3] = { "QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM" };
            const float keyW = 46.0f;
            const float keyH = 48.0f;
            const float keyGap = 6.0f;
            const float kbStartY = 506.0f;
            bool canType = (status == GameStatus::PLAYING);

            for (int r = 0; r < 3; r++) {
                float y = kbStartY + r * (keyH + 8.0f);
                float rowStartX = (r == 0) ? 73.0f : (r == 1 ? 99.0f : 151.0f);

                if (r == 2) {
                    if (drawButton(font, { 73.0f, y, 72.0f, keyH }, "ENTER", KEY_DEFAULT, 15, mousePos, anyHover, canType)) {
                        submitCurrentGuess();
                    }
                }

                for (int i = 0; i < static_cast<int>(kbRows[r].size()); i++) {
                    char ch = kbRows[r][i];
                    int idx = ch - 'A';
                    Color kCol = (keyColors[idx] == TileColor::EMPTY) ? KEY_DEFAULT : tileToColor(keyColors[idx]);
                    Rectangle keyRect = { rowStartX + i * (keyW + keyGap), y, keyW, keyH };

                    if (drawButton(font, keyRect, string(1, ch), kCol, 20, mousePos, anyHover, canType)) {
                        if (currentGuess.size() < WORD_LENGTH) {
                            currentGuess += static_cast<char>(tolower(static_cast<unsigned char>(ch)));
                        }
                    }
                }

                if (r == 2) {
                    if (drawButton(font, { 515.0f, y, 72.0f, keyH }, "DEL", KEY_DEFAULT, 16, mousePos, anyHover, canType)) {
                        if (!currentGuess.empty()) currentGuess.pop_back();
                    }
                }
            }

            Rectangle hintCard = { 632, 104, 300, 376 };
            DrawRectangleRounded(hintCard, 0.06f, 10, PANEL_BG);
            DrawRectangleRoundedLinesEx(hintCard, 0.06f, 10, 1.5f, PANEL_BORDER);

            DrawTextEx(font, "HINTS", { 652, 122 }, 22, 1.0f, TEXT_WHITE);
            DrawTextEx(font, "Stuck? Get top word picks", { 652, 148 }, 15, 1.0f, TEXT_MUTED);

            if (drawButton(font, { 652, 178, 260, 42 }, "GET HINT (-25 PTS)", ACCENT_BLUE, 17, mousePos, anyHover, canType)) {
                activeHints = game.requestHints();
                if (activeHints.empty()) {
                    showToast("NO MATCHING WORDS");
                }
            }

            string hintsUsedText = "Hints used: " + to_string(game.getHintsUsed());
            DrawTextEx(font, hintsUsedText.c_str(), { 652, 232 }, 15, 1.0f, TEXT_MUTED);

            if (activeHints.empty()) {
                DrawTextEx(font, "Need help? Click GET HINT\nfor suggested 5-letter words.", { 652, 286 }, 16, 1.0f, BORDER_ACTIVE);
            }
            else {
                for (int i = 0; i < static_cast<int>(activeHints.size()); i++) {
                    Rectangle chip = { 652.0f, 260.0f + i * 41.0f, 260.0f, 35.0f };
                    string label = to_string(i + 1) + ".  " + toUpperStr(activeHints[i]);
                    if (drawButton(font, chip, label, { 42, 43, 48, 255 }, 19, mousePos, anyHover, canType)) {
                        currentGuess = activeHints[i];
                    }
                }
            }

            Rectangle statusCard = { 632, 506, 300, 160 };
            DrawRectangleRounded(statusCard, 0.08f, 10, PANEL_BG);

            if (status == GameStatus::PLAYING) {
                DrawRectangleRoundedLinesEx(statusCard, 0.08f, 10, 1.5f, PANEL_BORDER);
                DrawTextEx(font, "HOW TO PLAY", { 652, 522 }, 17, 1.0f, TEXT_WHITE);
                DrawTextEx(font, "- Type or click keys to guess", { 652, 552 }, 15, 1.0f, TEXT_MUTED);
                DrawTextEx(font, "- Click any hint to fill it in", { 652, 576 }, 15, 1.0f, TEXT_MUTED);
                DrawTextEx(font, "- Fewer tries = higher score", { 652, 600 }, 15, 1.0f, TEXT_MUTED);
                DrawTextEx(font, "- Each hint costs 25 points", { 652, 624 }, 15, 1.0f, TEXT_MUTED);
            }
            else {
                bool won = (status == GameStatus::WON);
                Color accent = won ? TILE_GREEN : LOSS_RED;
                DrawRectangleRoundedLinesEx(statusCard, 0.08f, 10, 2.0f, accent);

                string headline = won ? ("YOU WON! +" + to_string(game.getLastRoundScore()) + " PTS") : "GAME OVER";
                string subline = won
                    ? ("Current Rank: " + rankText)
                    : ("The Word Was: " + toUpperStr(game.getSecretWord()));

                drawCenteredText(font, headline, { 642, 520, 280, 28 }, 22, accent);
                drawCenteredText(font, subline, { 642, 554, 280, 24 }, 18, TEXT_WHITE);

                if (drawButton(font, { 650, 600, 128, 44 }, "PLAY AGAIN", TILE_GREEN, 16, mousePos, anyHover)) {
                    game.startNewRound();
                    currentGuess.clear();
                    activeHints.clear();
                }
                if (drawButton(font, { 786, 600, 128, 44 }, "RANKS", TILE_GRAY, 16, mousePos, anyHover)) {
                    previousScreen = Screen::PLAYING;
                    screen = Screen::LEADERBOARD;
                }
            }
        }
        else if (screen == Screen::LEADERBOARD) {
            Rectangle card = { 180, 60, 600, 600 };
            DrawRectangleRounded(card, 0.05f, 12, PANEL_BG);
            DrawRectangleRoundedLinesEx(card, 0.05f, 12, 1.5f, PANEL_BORDER);

            drawCenteredText(font, "LEADERBOARD", { 180, 80, 600, 34 }, 30, TEXT_WHITE);
            drawCenteredText(font, "Top 10 Highest Scores", { 180, 116, 600, 22 }, 16, TEXT_MUTED);

            DrawTextEx(font, "RANK", { 222, 150 }, 16, 1.0f, TEXT_MUTED);
            DrawTextEx(font, "PLAYER", { 310, 150 }, 16, 1.0f, TEXT_MUTED);
            DrawTextEx(font, "SCORE", { 650, 150 }, 16, 1.0f, TEXT_MUTED);
            DrawLine(210, 174, 750, 174, PANEL_BORDER);

            vector<PlayerRecord> top = game.getTopLeaderboard(TOP_LEADERBOARD_COUNT);
            if (top.empty()) {
                drawCenteredText(font, "No scores yet. Win a round to get ranked!", { 180, 260, 600, 40 }, 20, TEXT_MUTED);
            }
            else {
                for (int i = 0; i < static_cast<int>(top.size()); i++) {
                    Rectangle rowRect = { 210.0f, 184.0f + i * 39.0f, 540.0f, 34.0f };
                    bool isCurrentUser = (top[i].username == game.getUsername());

                    Color rowBg = isCurrentUser ? Color{ 44, 68, 45, 255 } : Color{ 34, 34, 38, 255 };
                    DrawRectangleRounded(rowRect, 0.22f, 6, rowBg);

                    Color rankColor = TEXT_WHITE;
                    if (i == 0) rankColor = GOLD_COL;
                    else if (i == 1) rankColor = SILVER_COL;
                    else if (i == 2) rankColor = BRONZE_COL;

                    string rankNum = "#" + to_string(i + 1);
                    DrawTextEx(font, rankNum.c_str(), { 228, rowRect.y + 7 }, 20, 1.0f, rankColor);
                    DrawTextEx(font, top[i].username.c_str(), { 310, rowRect.y + 7 }, 20, 1.0f, TEXT_WHITE);
                    DrawTextEx(font, to_string(top[i].score).c_str(), { 650, rowRect.y + 7 }, 20, 1.0f, TILE_GREEN);
                }
            }

            DrawLine(210, 582, 750, 582, PANEL_BORDER);

            int myRank = game.getPlayerRank();
            string myRankLabel = "Your Rank (" + game.getUsername() + "): " + (myRank != -1 ? "#" + to_string(myRank) : "Unranked");
            DrawTextEx(font, myRankLabel.c_str(), { 215, 606 }, 18, 1.0f, TEXT_MUTED);

            if (drawButton(font, { 624, 596, 126, 42 }, "BACK", TILE_GRAY, 18, mousePos, anyHover)) {
                screen = previousScreen;
            }
        }
        else if (screen == Screen::CREDITS) {
            Rectangle card = { 160, 56, 640, 608 };
            DrawRectangleRounded(card, 0.05f, 12, PANEL_BG);
            DrawRectangleRoundedLinesEx(card, 0.05f, 12, 1.5f, PANEL_BORDER);

            drawCenteredText(font, "CREDITS", { 160, 76, 640, 34 }, 30, TEXT_WHITE);
            drawCenteredText(font, "Made with C++ & Raylib", { 160, 112, 640, 22 }, 16, TEXT_MUTED);
            DrawLine(190, 144, 770, 144, PANEL_BORDER);

            DrawTextEx(font, "DEVELOPMENT TEAM", { 190, 156 }, 15, 1.0f, TEXT_MUTED);

            for (int i = 0; i < static_cast<int>(credits.size()); i++) {
                Rectangle rowRect = { 190.0f, 182.0f + i * 58.0f, 580.0f, 50.0f };
                DrawRectangleRounded(rowRect, 0.18f, 6, { 34, 34, 38, 255 });

                DrawTextEx(font, credits[i].name.c_str(), { rowRect.x + 18, rowRect.y + 7 }, 20, 1.0f, TEXT_WHITE);
                DrawTextEx(font, credits[i].role.c_str(), { rowRect.x + 18, rowRect.y + 29 }, 14, 1.0f, TEXT_MUTED);

                if (!credits[i].url.empty()) {
                    Rectangle linkBtn = { rowRect.x + rowRect.width - 128, rowRect.y + 8, 114, 34 };
                    if (drawButton(font, linkBtn, credits[i].linkLabel, ACCENT_BLUE, 14, mousePos, anyHover)) {
                        openLinkFast(credits[i].url); // opens link in default browser
                    }
                }
            }

            DrawLine(190, 482, 770, 482, PANEL_BORDER);
            DrawTextEx(font, "LINKS", { 190, 496 }, 15, 1.0f, TEXT_MUTED);

            if (drawButton(font, { 190, 520, 282, 40 }, "GITHUB REPOSITORY", TILE_GRAY, 16, mousePos, anyHover)) {
                openLinkFast(PROJECT_REPO_URL);
            }
            if (drawButton(font, { 488, 520, 282, 40 }, "BUILT WITH RAYLIB", TILE_GRAY, 16, mousePos, anyHover)) {
                openLinkFast("https://www.raylib.com/");
            }

            DrawLine(190, 580, 770, 580, PANEL_BORDER);
            DrawTextEx(font, "WORDLE  v1.0", { 194, 610 }, 16, 1.0f, TEXT_MUTED);

            if (drawButton(font, { 644, 598, 126, 42 }, "BACK", TILE_GRAY, 18, mousePos, anyHover)) {
                screen = Screen::LOGIN;
            }
        }

        EndMode2D();
        SetMouseCursor(anyHover ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_DEFAULT);
        EndDrawing();
    }

    game.saveProgress();
    if (customFontLoaded) UnloadFont(font);
    CloseWindow();
    return 0;
}