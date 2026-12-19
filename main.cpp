#include "raylib.h"
#include <string>

// Grid & palette scale: 24x24 grid with 9 distinct colors (0..8)
const int GRID_ROWS = 24;
const int GRID_COLS = 24;
const int NUM_COLORS = 9;

// Window dimensions
const int WIN_W = 1120;
const int WIN_H = 740;

// Map integer color code (0..8) to Raylib Color using switch
Color GetPaletteColor(int code) {
    switch (code) {
        case 0: return {14, 19, 36, 255};    // Deep Night Sky
        case 1: return {214, 58, 72, 255};   // Cap Crimson
        case 2: return {247, 236, 212, 255}; // Cap Spots Cream
        case 3: return {224, 194, 152, 255}; // Stem Warm Sand
        case 4: return {122, 72, 42, 255};   // Door Oak Brown
        case 5: return {252, 196, 54, 255};  // Window Gold
        case 6: return {46, 158, 92, 255};   // Grass Emerald
        case 7: return {138, 146, 162, 255}; // Path Stone Gray
        case 8: return {110, 224, 245, 255}; // Starlight Cyan
        default: return MAGENTA;
    }
}

// Dynamically count pixels per color code by scanning the 2D array
void CountPixels(const int grid[GRID_ROWS][GRID_COLS], int counts[NUM_COLORS]) {
    for (int c = 0; c < NUM_COLORS; c++) {
        counts[c] = 0;
    }

    for (int r = 0; r < GRID_ROWS; r++) {
        for (int c = 0; c < GRID_COLS; c++) {
            int code = grid[r][c];
            if (code >= 0 && code < NUM_COLORS) {
                counts[code] = counts[code] + 1;
            }
        }
    }
}

// Count how many distinct color codes appear at least once
int CountColorsUsed(const int counts[NUM_COLORS]) {
    int used = 0;
    for (int c = 0; c < NUM_COLORS; c++) {
        if (counts[c] > 0) {
            used = used + 1;
        }
    }
    return used;
}

// Sum all non-background pixels (codes 1..NUM_COLORS-1)
int CountArtworkPixels(const int counts[NUM_COLORS]) {
    int artPixels = 0;
    for (int c = 1; c < NUM_COLORS; c++) {
        artPixels = artPixels + counts[c];
    }
    return artPixels;
}

int main() {
    // Metadata & gallery strings
    std::string artTitle = "ENCHANTED MUSHROOM COTTAGE";
    std::string artTheme = "Theme: Fantasy Pixel Gallery (24x24 Advanced Palette)";
    std::string studentName = "Student Name";
    std::string rollNo = "24F-0000";
    std::string section = "BSCS-1A";
    std::string cardLabel = "Card #01";

    // 1D string array for color names matching codes 0..8
    std::string colorNames[NUM_COLORS] = {
        "Deep Night Sky",
        "Cap Crimson",
        "Cap Spots Cream",
        "Stem Warm Sand",
        "Door Oak Brown",
        "Window Gold",
        "Grass Emerald",
        "Path Stone Gray",
        "Starlight Cyan"
    };

    // Original 24x24 pixel artwork (codes 0..8)
    int artGrid[GRID_ROWS][GRID_COLS] = {
        {0,0,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,8,0,0,0,0},
        {0,0,0,0,0,8,0,0,0,0,0,0,0,0,0,0,0,8,0,0,0,0,8,0},
        {0,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,0,0,0,0,0,8,0,0,0},
        {0,0,0,0,0,0,0,1,1,1,1,2,2,1,1,1,1,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,1,1,2,2,1,2,2,1,1,1,1,1,0,0,0,0,0,0},
        {0,0,0,0,0,1,1,1,2,2,1,1,1,1,2,2,1,1,1,0,0,0,0,0},
        {0,0,0,0,1,1,1,1,1,1,1,1,1,1,2,2,1,1,1,1,0,0,0,0},
        {0,0,0,1,1,2,2,1,1,1,2,2,1,1,1,1,1,1,1,1,1,0,0,0},
        {0,0,0,1,1,2,2,1,1,1,2,2,1,1,1,2,2,1,1,1,1,0,0,0},
        {0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,2,2,1,1,1,1,1,0,0},
        {0,0,1,1,1,1,1,2,2,1,1,1,1,2,2,1,1,1,1,1,1,1,0,0},
        {0,0,1,1,1,1,1,2,2,1,1,1,1,2,2,1,1,1,1,1,1,1,0,0},
        {0,0,0,0,0,0,0,3,3,3,3,3,3,3,3,3,3,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,3,3,3,3,3,3,3,3,3,3,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,3,3,5,5,3,3,4,4,3,3,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,3,3,5,5,3,3,4,4,3,3,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,3,3,3,3,3,3,4,4,3,3,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,3,3,3,3,3,3,4,4,3,3,0,0,0,0,0,0,0},
        {6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6},
        {6,6,6,6,6,6,6,6,6,6,6,6,6,7,7,6,6,6,6,6,6,6,6,6},
        {6,6,6,6,6,6,6,6,6,6,6,6,7,7,7,6,6,6,6,6,6,6,6,6},
        {6,6,6,6,6,6,6,6,6,6,6,7,7,7,7,7,6,6,6,6,6,6,6,6},
        {6,6,6,6,6,6,6,6,6,6,7,7,7,7,7,7,7,6,6,6,6,6,6,6}
    };

    // Dynamic statistics arrays and totals
    int pixelCounts[NUM_COLORS];
    CountPixels(artGrid, pixelCounts);
    int totalCells = GRID_ROWS * GRID_COLS;
    int artworkPixels = CountArtworkPixels(pixelCounts);
    int colorsUsed = CountColorsUsed(pixelCounts);

    InitWindow(WIN_W, WIN_H, "PF GUI Assignment - Pixel Art Gallery Card");
    SetTargetFPS(60);

    // 5-Box Card Layout coordinates
    Color bgNavy = {11, 15, 28, 255};
    Color panelBg = {18, 24, 43, 255};
    Color borderColor = {72, 98, 148, 255};
    Color accentCyan = {92, 214, 242, 255};
    Color textLight = {236, 242, 252, 255};
    Color textMuted = {152, 168, 198, 255};
    Color gridLineColor = {32, 42, 68, 255};

    // Box 1: Outer Frame & Margins
    Rectangle outerBox = {20.0f, 20.0f, (float)(WIN_W - 40), (float)(WIN_H - 40)};

    // Box 2: Header Box (Top)
    Rectangle headerBox = {38.0f, 38.0f, (float)(WIN_W - 76), 82.0f};

    // Box 5: Footer Box (Bottom)
    Rectangle footerBox = {38.0f, (float)(WIN_H - 94), (float)(WIN_W - 76), 56.0f};

    // Middle area height between Header and Footer
    float middleTop = headerBox.y + headerBox.height + 16.0f;
    float middleHeight = footerBox.y - middleTop - 16.0f;

    // Box 3: Pixel Art Canvas Box (Left)
    Rectangle canvasBox = {38.0f, middleTop, 565.0f, middleHeight};

    // Box 4: Color Legend & Stats Box (Right)
    float rightX = canvasBox.x + canvasBox.width + 16.0f;
    float rightW = (outerBox.x + outerBox.width - 18.0f) - rightX;
    Rectangle legendBox = {rightX, middleTop, rightW, middleHeight};

    // Cell size inside canvas box
    int cellSize = 18;
    int gridPixelW = GRID_COLS * cellSize;
    int gridPixelH = GRID_ROWS * cellSize;
    int gridStartX = (int)(canvasBox.x + (canvasBox.width - gridPixelW) / 2.0f);
    int gridStartY = (int)(canvasBox.y + 44.0f + (canvasBox.height - 56.0f - gridPixelH) / 2.0f);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(bgNavy);

        // 1. Outer Frame
        DrawRectangleLinesEx(outerBox, 2.0f, borderColor);

        // 2. Header Box
        DrawRectangleRec(headerBox, panelBg);
        DrawRectangleLinesEx(headerBox, 2.0f, borderColor);
        DrawText(artTitle.c_str(), (int)headerBox.x + 20, (int)headerBox.y + 14, 28, textLight);
        DrawText(artTheme.c_str(), (int)headerBox.x + 20, (int)headerBox.y + 48, 18, accentCyan);

        // 3. Pixel Art Canvas Box
        DrawRectangleRec(canvasBox, panelBg);
        DrawRectangleLinesEx(canvasBox, 2.0f, borderColor);
        DrawText("24x24 PIXEL ART CANVAS", (int)canvasBox.x + 18, (int)canvasBox.y + 14, 18, accentCyan);

        // Render 24x24 grid cell-by-cell using nested loops + switch mapper
        for (int r = 0; r < GRID_ROWS; r++) {
            for (int c = 0; c < GRID_COLS; c++) {
                int x = gridStartX + c * cellSize;
                int y = gridStartY + r * cellSize;
                Color cellColor = GetPaletteColor(artGrid[r][c]);
                DrawRectangle(x, y, cellSize, cellSize, cellColor);
                DrawRectangleLines(x, y, cellSize, cellSize, gridLineColor);
            }
        }
        DrawRectangleLines((int)gridStartX - 1, (int)gridStartY - 1, gridPixelW + 2, gridPixelH + 2, accentCyan);

        // 4. Color Legend & Stats Box
        DrawRectangleRec(legendBox, panelBg);
        DrawRectangleLinesEx(legendBox, 2.0f, borderColor);
        DrawText("COLOR LEGEND & STATS", (int)legendBox.x + 20, (int)legendBox.y + 14, 18, accentCyan);

        int legendStartY = (int)legendBox.y + 48;
        int rowStep = 34;

        for (int i = 0; i < NUM_COLORS; i++) {
            int rowY = legendStartY + i * rowStep;
            Color swColor = GetPaletteColor(i);

            // Swatch
            DrawRectangle((int)legendBox.x + 20, rowY, 22, 22, swColor);
            DrawRectangleLines((int)legendBox.x + 20, rowY, 22, 22, textLight);

            // Code + Name
            std::string labelText = std::to_string(i) + " - " + colorNames[i];
            DrawText(labelText.c_str(), (int)legendBox.x + 52, rowY + 3, 17, textLight);

            // Dynamic pixel count
            std::string countText = std::to_string(pixelCounts[i]) + " px";
            int countWidth = MeasureText(countText.c_str(), 17);
            DrawText(countText.c_str(), (int)(legendBox.x + legendBox.width - 20 - countWidth), rowY + 3, 17, accentCyan);
        }

        // Divider & Summary Stats
        int dividerY = legendStartY + NUM_COLORS * rowStep + 10;
        DrawLine((int)legendBox.x + 20, dividerY, (int)(legendBox.x + legendBox.width - 20), dividerY, borderColor);

        std::string totalLine = "Total Cells: " + std::to_string(totalCells);
        std::string artLine = "Artwork Pixels (1-8): " + std::to_string(artworkPixels);
        std::string usedLine = "Colors Used: " + std::to_string(colorsUsed) + " (Codes 0-" + std::to_string(NUM_COLORS - 1) + ")";

        DrawText(totalLine.c_str(), (int)legendBox.x + 20, dividerY + 14, 17, textMuted);
        DrawText(artLine.c_str(), (int)legendBox.x + 20, dividerY + 38, 17, textMuted);
        DrawText(usedLine.c_str(), (int)legendBox.x + 20, dividerY + 62, 17, textMuted);

        // 5. Footer Box
        DrawRectangleRec(footerBox, panelBg);
        DrawRectangleLinesEx(footerBox, 2.0f, borderColor);

    std::string footerLeft = "Student: bilal shah  |  Roll No: 260201032  |  Section: bscs07A";
        DrawText(footerLeft.c_str(), (int)footerBox.x + 20, (int)footerBox.y + 18, 18, textLight);

        int cardW = MeasureText(cardLabel.c_str(), 18);
        DrawText(cardLabel.c_str(), (int)(footerBox.x + footerBox.width - 20 - cardW), (int)footerBox.y + 18, 18, accentCyan);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
