#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"  // <- теперь корректный путь
#include "../src/Board.h"

TEST_CASE("Board placement has correct number of mines") {
    Board b(5,5,5);
    int count = 0;
    for (int r = 0; r < b.rows(); ++r)
        for (int c = 0; c < b.cols(); ++c)
            if (b.isMine(r,c)) ++count;
    CHECK(count == 5);
}

TEST_CASE("Neighbor counts are consistent") {
    Board b(3,3,1);
    int mines = 0;
    int mr=-1, mc=-1;

    for (int r=0; r<b.rows(); ++r) 
        for (int c=0; c<b.cols(); ++c) 
            if (b.isMine(r,c)) { mines++; mr=r; mc=c; }

    REQUIRE(mines == 1);
    CHECK(mr != -1);

    // Проверяем соседей
    for (int dr=-1; dr<=1; ++dr)
        for (int dc=-1; dc<=1; ++dc) {
            int rr = mr + dr;
            int cc = mc + dc;
            if (rr<0 || cc<0 || rr>=b.rows() || cc>=b.cols()) continue;
            if (dr==0 && dc==0) continue;
            CHECK(b.neighborMines(rr,cc) >= 1);
        }
}
