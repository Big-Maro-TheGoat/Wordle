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

// Brighter, crisper base theme colors
const Color BG_DARK = { 18, 18, 21, 255 };
const Color PANEL_BG = { 28, 29, 34, 255 };
const Color PANEL_BORDER = { 58, 60, 68, 255 };
const Color BORDER_DIM = { 66, 68, 76, 255 };
const Color BORDER_ACTIVE = { 150, 154, 164, 255 };

// Standard bright tile palette
const Color TILE_GREEN_STD = { 70, 178, 82, 255 };
const Color TILE_YELLOW_STD = { 212, 166, 38, 255 };
const Color TILE_GRAY_STD = { 72, 74, 82, 255 };

// UI accent colors
const Color KEY_DEFAULT = { 126, 130, 138, 255 };
const Color ACCENT_BLUE = { 66, 146, 255, 255 };
const Color LOSS_RED = { 232, 84, 84, 255 };
const Color TEXT_WHITE = { 246, 247, 250, 255 };
const Color TEXT_MUTED = { 162, 166, 174, 255 };
const Color GOLD_COL = { 245, 204, 72, 255 };
const Color SILVER_COL = { 205, 210, 220, 255 };
const Color BRONZE_COL = { 218, 145, 86, 255 };

static Color brighten(Color c, int amount) {
    auto clampByte = [](int v) -> unsigned char {
        return static_cast<unsigned char>(v > 255 ? 255 : (v < 0 ? 0 : v));
        };
    return { clampByte(c.r + amount), clampByte(c.g + amount), clampByte(c.b + amount), c.a };
}

static ColorblindMode nextColorblindMode(ColorblindMode mode) {
    switch (mode) {
    case ColorblindMode::STANDARD:    return ColorblindMode::RED_GREEN;
    case ColorblindMode::RED_GREEN:   return ColorblindMode::BLUE_YELLOW;
    case ColorblindMode::BLUE_YELLOW: return ColorblindMode::MONOCHROME;
    case ColorblindMode::MONOCHROME:  return ColorblindMode::STANDARD;
    }
    return ColorblindMode::STANDARD;
}

static string colorblindModeName(ColorblindMode mode) {
    switch (mode) {
    case ColorblindMode::STANDARD:    return "STANDARD";
    case ColorblindMode::RED_GREEN:   return "RED-GREEN";
    case ColorblindMode::BLUE_YELLOW: return "BLUE-YELLOW";
    case ColorblindMode::MONOCHROME:  return "MONOCHROME";
    }
    return "STANDARD";
}

static Color tileToColor(TileColor tc, ColorblindMode mode) {
    if (tc == TileColor::EMPTY) return BG_DARK;

    if (mode == ColorblindMode::RED_GREEN) {
        if (tc == TileColor::GREEN)  return { 245, 121, 58, 255 };  // Vivid Orange
        if (tc == TileColor::YELLOW) return { 72, 164, 240, 255 };  // Sky Blue
        return { 72, 74, 82, 255 };
    }
    if (mode == ColorblindMode::BLUE_YELLOW) {
        if (tc == TileColor::GREEN)  return { 0, 178, 188, 255 };   // Bright Teal
        if (tc == TileColor::YELLOW) return { 226, 76, 128, 255 };  // Rose Magenta
        return { 72, 74, 82, 255 };
    }
    if (mode == ColorblindMode::MONOCHROME) {
        if (tc == TileColor::GREEN)  return { 232, 235, 242, 255 }; // Bright Light (dark text)
        if (tc == TileColor::YELLOW) return { 130, 134, 146, 255 }; // Mid Gray
        return { 52, 54, 60, 255 };                                 // Dark Charcoal
    }

    // Standard bright palette
    if (tc == TileColor::GREEN)  return TILE_GREEN_STD;
    if (tc == TileColor::YELLOW) return TILE_YELLOW_STD;
    return TILE_GRAY_STD;
}

static Color tileTextColor(TileColor tc, ColorblindMode mode) {
    if (mode == ColorblindMode::MONOCHROME && tc == TileColor::GREEN) {
        return BG_DARK;
    }
    return TEXT_WHITE;
}

static void drawTileShape(Rectangle tile, TileColor tc, Color color, bool compact = false) {
    if (tc == TileColor::EMPTY) return;

    float pad = compact ? 7.5f : 10.5f;
    float r = compact ? 3.4f : 4.8f;
    Vector2 center = { tile.x + tile.width - pad, tile.y + pad };
    float thick = compact ? 1.8f : 2.2f;

    if (tc == TileColor::GREEN) {
        // Checkmark = Correct spot
        Vector2 p1 = { center.x - r, center.y + r * 0.05f };
        Vector2 p2 = { center.x - r * 0.2f, center.y + r * 0.85f };
        Vector2 p3 = { center.x + r * 1.1f, center.y - r * 0.8f };
        DrawLineEx(p1, p2, thick, color);
        DrawLineEx(p2, p3, thick, color);
    }
    else if (tc == TileColor::YELLOW) {
        // Hollow ring = Wrong spot
        DrawRing(center, r - thick * 0.85f, r, 0.0f, 360.0f, 20, color);
    }
    else if (tc == TileColor::GRAY) {
        // Small X = Not in word
        float d = r * 0.72f;
        DrawLineEx({ center.x - d, center.y - d }, { center.x + d, center.y + d }, thick * 0.85f, color);
        DrawLineEx({ center.x + d, center.y - d }, { center.x - d, center.y + d }, thick * 0.85f, color);
    }
}

static void drawLegendIcon(Vector2 center, TileColor tc, Color color) {
    float r = 5.2f;
    float thick = 2.2f;
    if (tc == TileColor::GREEN) {
        DrawLineEx({ center.x - r, center.y + r * 0.05f }, { center.x - r * 0.2f, center.y + r * 0.85f }, thick, color);
        DrawLineEx({ center.x - r * 0.2f, center.y + r * 0.85f }, { center.x + r * 1.1f, center.y - r * 0.8f }, thick, color);
    }
    else if (tc == TileColor::YELLOW) {
        DrawRing(center, r - thick * 0.85f, r, 0.0f, 360.0f, 20, color);
    }
    else if (tc == TileColor::GRAY) {
        float d = r * 0.72f;
        DrawLineEx({ center.x - d, center.y - d }, { center.x + d, center.y + d }, thick * 0.85f, color);
        DrawLineEx({ center.x + d, center.y - d }, { center.x - d, center.y + d }, thick * 0.85f, color);
    }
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

static bool drawButton(Font font, Rectangle rect, const string& label, Color bg, float fontSize, Vector2 mousePos, bool& anyHover, bool enabled = true, Color customTextCol = TEXT_WHITE) {
    bool hovered = enabled && CheckCollisionPointRec(mousePos, rect);
    if (hovered) anyHover = true;

    Color fill = !enabled ? Color{ 44, 45, 50, 255 } : bg;
    if (hovered && enabled) {
        bool veryLight = (bg.r > 210 && bg.g > 210 && bg.b > 210);
        fill = brighten(bg, veryLight ? -20 : 20);
    }
    Color textCol = enabled ? customTextCol : TEXT_MUTED;

    DrawRectangleRounded(rect, 0.2f, 8, fill);
    drawCenteredText(font, label, rect, fontSize, textCol);

    return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

static void drawEvaluatedTile(Font font, Rectangle tile, char letter, TileColor tc, ColorblindMode mode, float fontSize, bool compactShape = false) {
    Color bg = tileToColor(tc, mode);
    Color fg = tileTextColor(tc, mode);
    DrawRectangleRounded(tile, 0.14f, 8, bg);
    drawCenteredText(font, string(1, letter), tile, fontSize, fg);
    if (mode != ColorblindMode::STANDARD) {
        drawTileShape(tile, tc, fg, compactShape);
    }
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

static void drawExampleRow(Font font, float x, float y, const string& word, int highlightIdx, TileColor highlightColor, ColorblindMode mode, const string& desc) {
    const float sz = 38.0f;
    const float gap = 6.0f;
    for (int i = 0; i < 5; i++) {
        Rectangle tile = { x + i * (sz + gap), y, sz, sz };
        if (i == highlightIdx) {
            drawEvaluatedTile(font, tile, word[i], highlightColor, mode, 21.0f, true);
        }
        else {
            DrawRectangleRounded(tile, 0.14f, 8, BG_DARK);
            DrawRectangleRoundedLinesEx(tile, 0.14f, 8, 1.5f, BORDER_DIM);
            drawCenteredText(font, string(1, word[i]), tile, 21.0f, TEXT_WHITE);
        }
    }
    DrawTextEx(font, desc.c_str(), { x + 5 * (sz + gap) + 14.0f, y + 10.0f }, 16.0f, 1.0f, TEXT_WHITE);
}

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    const vector<CreditEntry> credits = {
        { "Marwan",  "Team Lead & Game Design & Interface", "GITHUB", "https://github.com/Big-Maro-TheGoat" },
        { "Mokhtar", "Dictionary & Validation",             "GITHUB", "https://github.com/mo5o" },
        { "Nour",    "Word Matching Engine",                "GITHUB", "https://github.com/Noureldin007" },
        { "Ismail",  "Hint Ranking System",                 "GITHUB", "https://github.com/ismail-boomtakh" },
        { "Ali",     "Rankings & Leaderboard",              "GITHUB", "https://github.com/NulllTone" }
    };
    const string PROJECT_REPO_URL = "https://github.com/Big-Maro-TheGoat/Wordle";

    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(WIN_W, WIN_H, "WORDLE");
    if (FileExists("icon.png")) {
        Image icon = LoadImage("icon.png");
        ImageFormat(&icon, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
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
    ColorblindMode cbMode = ColorblindMode::STANDARD;
    bool showHowToPlay = false;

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
        bool openedModalThisFrame = false;

        if (initialized) {
            if (showHowToPlay) {
                // Drain char queue so typing doesn't leak onto the board/input box
                while (GetCharPressed() > 0) {}
                if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
                    showHowToPlay = false;
                }
            }
            else if (screen == Screen::LOGIN) {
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

        // Prevent click-through/hover on underlying screens when the modal is open
        Vector2 bgMousePos = showHowToPlay ? Vector2{ -10000.0f, -10000.0f } : mousePos;

        BeginDrawing();
        ClearBackground(BG_DARK);
        BeginMode2D(camera);

        if (!initialized) {
            drawCenteredText(font, "ERROR: COULD NOT LOAD words.txt", { 0, 0, (float)WIN_W, (float)WIN_H }, 28, LOSS_RED);
        }
        else if (screen == Screen::LOGIN) {
            if (drawButton(font, { 812, 20, 120, 34 }, isFullscreen ? "WINDOW" : "FULLSCREEN", TILE_GRAY_STD, 15, bgMousePos, anyHover)) {
                ToggleBorderlessWindowed();
            }

            Rectangle card = { 220, 108, 520, 514 };
            DrawRectangleRounded(card, 0.06f, 12, PANEL_BG);
            DrawRectangleRoundedLinesEx(card, 0.06f, 12, 1.5f, PANEL_BORDER);

            // Live logo tiles preview active palette + shapes
            const char logoLetters[6] = { 'W', 'O', 'R', 'D', 'L', 'E' };
            const TileColor logoStates[6] = {
                TileColor::GREEN, TileColor::GRAY, TileColor::YELLOW,
                TileColor::GREEN, TileColor::GRAY, TileColor::GREEN
            };
            for (int i = 0; i < 6; i++) {
                Rectangle tile = { 304.0f + i * 60.0f, 144.0f, 52.0f, 52.0f };
                drawEvaluatedTile(font, tile, logoLetters[i], logoStates[i], cbMode, 30.0f, false);
            }

            drawCenteredText(font, "GUESS THE 5-LETTER WORD IN 6 TRIES", { 220, 210, 520, 24 }, 15, TEXT_MUTED);
            DrawTextEx(font, "PLAYER NAME", { 290, 252 }, 15, 1.0f, TEXT_MUTED);

            Rectangle inputBox = { 290, 276, 380, 50 };
            DrawRectangleRounded(inputBox, 0.16f, 8, BG_DARK);
            DrawRectangleRoundedLinesEx(inputBox, 0.16f, 8, 2.0f, BORDER_ACTIVE);

            bool showCursor = !showHowToPlay && ((static_cast<int>(GetTime() * 2.0) % 2) == 0);
            string displayText = usernameInput + (showCursor ? "|" : "");
            DrawTextEx(font, displayText.c_str(), { inputBox.x + 16, inputBox.y + 13 }, 24, 1.0f, TEXT_WHITE);

            if (!loginError.empty()) {
                drawCenteredText(font, loginError, { 290, 332, 380, 22 }, 15, LOSS_RED);
            }

            Color playBg = tileToColor(TileColor::GREEN, cbMode);
            Color playFg = tileTextColor(TileColor::GREEN, cbMode);
            if (drawButton(font, { 290, 362, 380, 48 }, "PLAY", playBg, 22, bgMousePos, anyHover, true, playFg)) {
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

            // Row 2: How to Play & Leaderboard
            if (drawButton(font, { 290, 422, 184, 44 }, "HOW TO PLAY", ACCENT_BLUE, 16, bgMousePos, anyHover)) {
                showHowToPlay = true;
                openedModalThisFrame = true;
            }
            if (drawButton(font, { 486, 422, 184, 44 }, "LEADERBOARD", TILE_GRAY_STD, 16, bgMousePos, anyHover)) {
                previousScreen = Screen::LOGIN;
                screen = Screen::LEADERBOARD;
            }

            // Row 3: Vision Mode & Credits
            string visionBtnLabel = "VISION: " + colorblindModeName(cbMode);
            if (drawButton(font, { 290, 478, 184, 44 }, visionBtnLabel, TILE_GRAY_STD, 13, bgMousePos, anyHover)) {
                cbMode = nextColorblindMode(cbMode);
            }
            if (drawButton(font, { 486, 478, 184, 44 }, "CREDITS", TILE_GRAY_STD, 16, bgMousePos, anyHover)) {
                screen = Screen::CREDITS;
            }

            drawCenteredText(font, "Press F11 anytime for fullscreen", { 220, 548, 520, 22 }, 14, TEXT_MUTED);
        }
        else if (screen == Screen::PLAYING) {
            DrawRectangle(-2000, 0, WIN_W + 4000, 64, PANEL_BG);
            DrawLine(-2000, 64, WIN_W + 2000, 64, PANEL_BORDER);

            int rank = game.getPlayerRank();
            string rankText = (rank != -1) ? ("#" + to_string(rank)) : "UNRANKED";
            string playerInfo = game.getUsername() + "  |  RANK " + rankText;
            DrawTextEx(font, playerInfo.c_str(), { 28, 23 }, 18, 1.0f, TEXT_MUTED);

            drawCenteredText(font, "WORDLE", { 0, 0, (float)WIN_W, 64 }, 32, TEXT_WHITE);

            if (drawButton(font, { 622, 15, 66, 34 }, isFullscreen ? "WIN" : "FULL", TILE_GRAY_STD, 15, bgMousePos, anyHover)) {
                ToggleBorderlessWindowed();
            }
            if (drawButton(font, { 700, 15, 110, 34 }, "RANKS", TILE_GRAY_STD, 16, bgMousePos, anyHover)) {
                previousScreen = Screen::PLAYING;
                screen = Screen::LEADERBOARD;
            }
            if (drawButton(font, { 822, 15, 110, 34 }, "MENU", TILE_GRAY_STD, 16, bgMousePos, anyHover)) {
                usernameInput = game.getUsername();
                loginError.clear();
                screen = Screen::LOGIN;
            }

            if (toastTimer > 0.0f) {
                Rectangle toastBox = { 175, 69, 310, 28 };
                DrawRectangleRounded(toastBox, 0.35f, 8, { 244, 245, 248, 255 });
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
                        char upper = static_cast<char>(toupper(static_cast<unsigned char>(board[r].word[c])));
                        drawEvaluatedTile(font, tile, upper, board[r].colors[c], cbMode, 32.0f, false);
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
                    if (drawButton(font, { 73.0f, y, 72.0f, keyH }, "ENTER", KEY_DEFAULT, 15, bgMousePos, anyHover, canType)) {
                        submitCurrentGuess();
                    }
                }

                for (int i = 0; i < static_cast<int>(kbRows[r].size()); i++) {
                    char ch = kbRows[r][i];
                    int idx = ch - 'A';
                    TileColor kState = keyColors[idx];
                    Color kCol = (kState == TileColor::EMPTY) ? KEY_DEFAULT : tileToColor(kState, cbMode);
                    Color kTextCol = (kState == TileColor::EMPTY) ? TEXT_WHITE : tileTextColor(kState, cbMode);
                    Rectangle keyRect = { rowStartX + i * (keyW + keyGap), y, keyW, keyH };

                    if (drawButton(font, keyRect, string(1, ch), kCol, 20, bgMousePos, anyHover, canType, kTextCol)) {
                        if (currentGuess.size() < WORD_LENGTH) {
                            currentGuess += static_cast<char>(tolower(static_cast<unsigned char>(ch)));
                        }
                    }

                    if (cbMode != ColorblindMode::STANDARD && kState != TileColor::EMPTY) {
                        drawTileShape(keyRect, kState, kTextCol, true);
                    }
                }

                if (r == 2) {
                    if (drawButton(font, { 515.0f, y, 72.0f, keyH }, "DEL", KEY_DEFAULT, 16, bgMousePos, anyHover, canType)) {
                        if (!currentGuess.empty()) currentGuess.pop_back();
                    }
                }
            }

            // Right top card: Hints with dynamic scaling penalty
            Rectangle hintCard = { 632, 104, 300, 376 };
            DrawRectangleRounded(hintCard, 0.06f, 10, PANEL_BG);
            DrawRectangleRoundedLinesEx(hintCard, 0.06f, 10, 1.5f, PANEL_BORDER);

            DrawTextEx(font, "HINTS", { 652, 122 }, 22, 1.0f, TEXT_WHITE);
            DrawTextEx(font, "Penalty scales with each hint", { 652, 148 }, 15, 1.0f, TEXT_MUTED);

            int nextPen = game.getNextHintPenalty();
            string hintBtnText = (nextPen == 0 && canType)
                ? "HINTS SHOWN (FREE)"
                : ("GET HINT (-" + to_string(nextPen > 0 ? nextPen : HINT_BASE_PENALTY) + " PTS)");

            if (drawButton(font, { 652, 178, 260, 42 }, hintBtnText, ACCENT_BLUE, 16, bgMousePos, anyHover, canType)) {
                activeHints = game.requestHints();
                if (activeHints.empty()) {
                    showToast("NO MATCHING WORDS");
                }
            }

            int totalPen = game.getTotalHintPenalty();
            string hintsUsedText = "Hints used: " + to_string(game.getHintsUsed());
            if (totalPen > 0) hintsUsedText += "  (-" + to_string(totalPen) + " pts)";
            DrawTextEx(font, hintsUsedText.c_str(), { 652, 232 }, 15, 1.0f, TEXT_MUTED);

            if (activeHints.empty()) {
                DrawTextEx(font, "Need help? Click GET HINT\nfor top ranked 5-letter words.\nClick any suggestion to fill it.", { 652, 282 }, 15, 1.0f, BORDER_ACTIVE);
            }
            else {
                for (int i = 0; i < static_cast<int>(activeHints.size()); i++) {
                    Rectangle chip = { 652.0f, 260.0f + i * 41.0f, 260.0f, 35.0f };
                    string label = to_string(i + 1) + ".  " + toUpperStr(activeHints[i]);
                    if (drawButton(font, chip, label, { 46, 48, 55, 255 }, 19, bgMousePos, anyHover, canType)) {
                        currentGuess = activeHints[i];
                    }
                }
            }

            // Right bottom card: Help & Accessibility while playing, Result when round ends
            Rectangle statusCard = { 632, 506, 300, 160 };
            DrawRectangleRounded(statusCard, 0.08f, 10, PANEL_BG);

            if (status == GameStatus::PLAYING) {
                DrawRectangleRoundedLinesEx(statusCard, 0.08f, 10, 1.5f, PANEL_BORDER);
                DrawTextEx(font, "HELP & ACCESSIBILITY", { 652, 520 }, 16, 1.0f, TEXT_WHITE);

                if (drawButton(font, { 652, 548, 260, 42 }, "HOW TO PLAY", ACCENT_BLUE, 16, bgMousePos, anyHover)) {
                    showHowToPlay = true;
                    openedModalThisFrame = true;
                }

                string visionLabel = "VISION: " + colorblindModeName(cbMode);
                if (drawButton(font, { 652, 602, 260, 42 }, visionLabel, TILE_GRAY_STD, 15, bgMousePos, anyHover)) {
                    cbMode = nextColorblindMode(cbMode);
                    showToast("VISION: " + colorblindModeName(cbMode));
                }
            }
            else {
                bool won = (status == GameStatus::WON);
                Color accent = won ? tileToColor(TileColor::GREEN, cbMode) : LOSS_RED;
                DrawRectangleRoundedLinesEx(statusCard, 0.08f, 10, 2.0f, accent);

                string headline = won ? ("YOU WON! +" + to_string(game.getLastRoundScore()) + " PTS") : "GAME OVER";
                string subline = won
                    ? ("Current Rank: " + rankText)
                    : ("The Word Was: " + toUpperStr(game.getSecretWord()));

                drawCenteredText(font, headline, { 642, 520, 280, 28 }, 22, accent);
                drawCenteredText(font, subline, { 642, 554, 280, 24 }, 18, TEXT_WHITE);

                Color playAgainBg = tileToColor(TileColor::GREEN, cbMode);
                Color playAgainFg = tileTextColor(TileColor::GREEN, cbMode);
                if (drawButton(font, { 650, 600, 128, 44 }, "PLAY AGAIN", playAgainBg, 16, bgMousePos, anyHover, true, playAgainFg)) {
                    game.startNewRound();
                    currentGuess.clear();
                    activeHints.clear();
                }
                if (drawButton(font, { 786, 600, 128, 44 }, "RANKS", TILE_GRAY_STD, 16, bgMousePos, anyHover)) {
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
                Color scoreCol = tileToColor(TileColor::GREEN, cbMode);
                for (int i = 0; i < static_cast<int>(top.size()); i++) {
                    Rectangle rowRect = { 210.0f, 184.0f + i * 39.0f, 540.0f, 34.0f };
                    bool isCurrentUser = (top[i].username == game.getUsername());

                    Color rowBg = isCurrentUser ? Color{ 44, 70, 50, 255 } : Color{ 36, 37, 43, 255 };
                    DrawRectangleRounded(rowRect, 0.22f, 6, rowBg);

                    Color rankColor = TEXT_WHITE;
                    if (i == 0) rankColor = GOLD_COL;
                    else if (i == 1) rankColor = SILVER_COL;
                    else if (i == 2) rankColor = BRONZE_COL;

                    string rankNum = "#" + to_string(i + 1);
                    DrawTextEx(font, rankNum.c_str(), { 228, rowRect.y + 7 }, 20, 1.0f, rankColor);
                    DrawTextEx(font, top[i].username.c_str(), { 310, rowRect.y + 7 }, 20, 1.0f, TEXT_WHITE);
                    DrawTextEx(font, to_string(top[i].score).c_str(), { 650, rowRect.y + 7 }, 20, 1.0f, scoreCol);
                }
            }

            DrawLine(210, 582, 750, 582, PANEL_BORDER);

            int myRank = game.getPlayerRank();
            string myRankLabel = "Your Rank (" + game.getUsername() + "): " + (myRank != -1 ? "#" + to_string(myRank) : "Unranked");
            DrawTextEx(font, myRankLabel.c_str(), { 215, 606 }, 18, 1.0f, TEXT_MUTED);

            if (drawButton(font, { 624, 596, 126, 42 }, "BACK", TILE_GRAY_STD, 18, bgMousePos, anyHover)) {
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
                DrawRectangleRounded(rowRect, 0.18f, 6, { 36, 37, 43, 255 });

                DrawTextEx(font, credits[i].name.c_str(), { rowRect.x + 18, rowRect.y + 7 }, 20, 1.0f, TEXT_WHITE);
                DrawTextEx(font, credits[i].role.c_str(), { rowRect.x + 18, rowRect.y + 29 }, 14, 1.0f, TEXT_MUTED);

                if (!credits[i].url.empty()) {
                    Rectangle linkBtn = { rowRect.x + rowRect.width - 128, rowRect.y + 8, 114, 34 };
                    if (drawButton(font, linkBtn, credits[i].linkLabel, ACCENT_BLUE, 14, bgMousePos, anyHover)) {
                        openLinkFast(credits[i].url);
                    }
                }
            }

            DrawLine(190, 482, 770, 482, PANEL_BORDER);
            DrawTextEx(font, "LINKS", { 190, 496 }, 15, 1.0f, TEXT_MUTED);

            if (drawButton(font, { 190, 520, 282, 40 }, "GITHUB REPOSITORY", TILE_GRAY_STD, 16, bgMousePos, anyHover)) {
                openLinkFast(PROJECT_REPO_URL);
            }
            if (drawButton(font, { 488, 520, 282, 40 }, "BUILT WITH RAYLIB", TILE_GRAY_STD, 16, bgMousePos, anyHover)) {
                openLinkFast("https://www.raylib.com/");
            }

            DrawLine(190, 580, 770, 580, PANEL_BORDER);
            DrawTextEx(font, "WORDLE  v1.1", { 194, 610 }, 16, 1.0f, TEXT_MUTED);

            if (drawButton(font, { 644, 598, 126, 42 }, "BACK", TILE_GRAY_STD, 18, bgMousePos, anyHover)) {
                screen = Screen::LOGIN;
            }
        }

        // Visual How to Play Modal Overlay (works over both Login & Playing)
        if (initialized && showHowToPlay) {
            DrawRectangle(-2000, -2000, WIN_W + 4000, WIN_H + 4000, { 0, 0, 0, 185 });

            Rectangle modalCard = { 120, 64, 720, 592 };
            DrawRectangleRounded(modalCard, 0.05f, 12, PANEL_BG);
            DrawRectangleRoundedLinesEx(modalCard, 0.05f, 12, 2.0f, PANEL_BORDER);

            Vector2 modalMouse = openedModalThisFrame ? Vector2{ -10000.0f, -10000.0f } : mousePos;

            drawCenteredText(font, "HOW TO PLAY", { 120, 78, 720, 32 }, 28, TEXT_WHITE);
            drawCenteredText(font, "Guess the hidden 5-letter word in 6 tries", { 120, 110, 720, 20 }, 15, TEXT_MUTED);

            if (drawButton(font, { 788, 78, 34, 34 }, "X", TILE_GRAY_STD, 17, modalMouse, anyHover)) {
                showHowToPlay = false;
            }

            DrawLine(152, 138, 808, 138, PANEL_BORDER);

            // Live visual tile examples (update immediately when vision mode changes)
            drawExampleRow(font, 153, 150, "WEARY", 0, TileColor::GREEN, cbMode, "W is in the word & in the CORRECT spot.");
            drawExampleRow(font, 153, 198, "PILOT", 1, TileColor::YELLOW, cbMode, "I is in the word, but in the WRONG spot.");
            drawExampleRow(font, 153, 246, "VAGUE", 3, TileColor::GRAY, cbMode, "U is NOT in the word in any spot.");

            DrawLine(152, 298, 808, 298, PANEL_BORDER);

            DrawTextEx(font, "SCORING & SCALING HINTS", { 153, 310 }, 16, 1.0f, TEXT_WHITE);
            DrawTextEx(font, "- Win on try 1 for 600 pts (-100 pts per extra guess, minimum 50 pts).", { 153, 336 }, 15, 1.0f, TEXT_MUTED);
            string hintRule = "- Hints scale up: 1st = -" + to_string(HINT_BASE_PENALTY)
                + ", 2nd = -" + to_string(HINT_BASE_PENALTY + HINT_PENALTY_STEP)
                + ", 3rd = -" + to_string(HINT_BASE_PENALTY + 2 * HINT_PENALTY_STEP)
                + " (+" + to_string(HINT_PENALTY_STEP) + " each).";
            DrawTextEx(font, hintRule.c_str(), { 153, 360 }, 15, 1.0f, TEXT_MUTED);
            DrawTextEx(font, "- Re-viewing hints on the same turn is free; click a hint to auto-fill it.", { 153, 384 }, 15, 1.0f, TEXT_MUTED);

            DrawLine(152, 414, 808, 414, PANEL_BORDER);

            DrawTextEx(font, "VISION / COLORBLIND MODES (CLICK TO PREVIEW LIVE)", { 153, 426 }, 15, 1.0f, TEXT_WHITE);

            const ColorblindMode modes[4] = {
                ColorblindMode::STANDARD,
                ColorblindMode::RED_GREEN,
                ColorblindMode::BLUE_YELLOW,
                ColorblindMode::MONOCHROME
            };
            for (int i = 0; i < 4; i++) {
                Rectangle mBtn = { 153.0f + i * 166.0f, 452.0f, 156.0f, 36.0f };
                bool selected = (cbMode == modes[i]);
                Color btnBg = selected ? ACCENT_BLUE : Color{ 46, 48, 55, 255 };
                if (drawButton(font, mBtn, colorblindModeName(modes[i]), btnBg, 14, modalMouse, anyHover)) {
                    cbMode = modes[i];
                }
            }

            // Drawn shape legend for colorblind accessibility
            DrawTextEx(font, "Colorblind shapes:", { 153, 502 }, 14, 1.0f, TEXT_MUTED);
            drawLegendIcon({ 296, 509 }, TileColor::GREEN, TEXT_WHITE);
            DrawTextEx(font, "Correct Spot", { 310, 502 }, 14, 1.0f, TEXT_WHITE);
            drawLegendIcon({ 442, 509 }, TileColor::YELLOW, TEXT_WHITE);
            DrawTextEx(font, "Wrong Spot", { 456, 502 }, 14, 1.0f, TEXT_WHITE);
            drawLegendIcon({ 580, 509 }, TileColor::GRAY, TEXT_WHITE);
            DrawTextEx(font, "Not in Word", { 594, 502 }, 14, 1.0f, TEXT_WHITE);

            DrawLine(152, 532, 808, 532, PANEL_BORDER);
            drawCenteredText(font, "Type or click keys  |  ENTER submit  |  F11 fullscreen  |  ESC close", { 120, 544, 720, 20 }, 14, TEXT_MUTED);

            Color gotItBg = tileToColor(TileColor::GREEN, cbMode);
            Color gotItFg = tileTextColor(TileColor::GREEN, cbMode);
            if (drawButton(font, { 390, 586, 180, 44 }, "GOT IT", gotItBg, 18, modalMouse, anyHover, true, gotItFg)) {
                showHowToPlay = false;
            }

            // Click outside the modal card to close
            if (!openedModalThisFrame && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !CheckCollisionPointRec(mousePos, modalCard)) {
                showHowToPlay = false;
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