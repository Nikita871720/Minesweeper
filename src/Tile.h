#pragma once

// The GUI uses QPushButton directly; Tile class reserved for game logic extension
struct Tile {
    bool revealed = false;
    bool flagged = false;
};
