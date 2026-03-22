
#include "sudoku/sudoku.h"
#include <gtest/gtest.h>
#include <iomanip>

using namespace sudoku;

template <typename T, std::size_t N>
std::ostream& operator<<(std::ostream& os, const std::array<T, N>& arr)
{
    for(std::size_t i = 0; i < N; ++i)
    {
        if(i != 0)
            os << ' ';
        os << std::setfill(' ') << std::setw(3) << arr[i];
    }
    return os;
}

static std::ostream& operator<<(std::ostream& os, const Board& board)
{
    for(RowIdx row = 0; row < NumRows; ++row)
        std::cout << board.GetRow(row) << '\n';
    return os;
}

TEST(FirstTest, DefinitionTests)
{
    EXPECT_EQ(All.count(), 9);
    EXPECT_EQ(Even.count(), 4);
    EXPECT_EQ(Odd.count(), 5);
    EXPECT_EQ(None.count(), 0);
}

TEST(FirstTest, BoxIndex)
{
    for(BoxIdx i = 0; i < NumSquaresPerBox; ++i)
    {
        const auto [row, col] = BoxIdxToRowCol(i);
        const BoxIdx ibox = BoxIndex(row, col);

        std::cout << i << ":\t[" << row << "; " << col << "]: \t" << ibox << std::endl;
        EXPECT_EQ(i, ibox);
    }
}

Board TestBoard()
{
    // a board that does not contain valid sudoku values, just used to check indexing
    Board board;
    for(RowIdx row = 0; row < NumRows; ++row)
        for(ColIdx col = 0; col < NumCols; ++col)
            board.data[BoardIndex(row, col)] = (Square)BoardIndex(row, col);
    return board;
}

TEST(FirstTest, GetRowTest)
{
    const Board board = TestBoard();
    EXPECT_EQ(board.GetRow(0), (Row{0, 1, 2, 3, 4, 5, 6, 7, 8}));
    EXPECT_EQ(board.GetRow(8), (Row{72, 73, 74, 75, 76, 77, 78, 79, 80}));
}

TEST(FirstTest, GetColTest)
{
    const Board board = TestBoard();
    EXPECT_EQ(board.GetCol(0), (Col{0, 9, 18, 27, 36, 45, 54, 63, 72}));
    EXPECT_EQ(board.GetCol(8), (Col{8, 17, 26, 35, 44, 53, 62, 71, 80}));
}

TEST(FirstTest, GetBoxTest)
{
    const Board board = TestBoard();
    std::cout << board << std::endl;

    EXPECT_EQ(board.GetBox(0), (Box{0, 1, 2, 9, 10, 11, 18, 19, 20}));

    EXPECT_EQ(board.GetBox(4), (Box{30, 31, 32, 39, 40, 41, 48, 49, 50}));

    EXPECT_EQ(board.GetBox(8), (Box{60, 61, 62, 69, 70, 71, 78, 79, 80}));
}

TEST(FirstTest, BitsetTest)
{
    EXPECT_EQ(one[0], 1);
    EXPECT_EQ(one[8], 0);

    constexpr Square oneAndTwo = one | two;
    EXPECT_EQ(oneAndTwo, Square(0b11));

    constexpr Square oneAndTwo_minus_one = oneAndTwo & (Square{one}.flip());
    EXPECT_EQ(oneAndTwo_minus_one, two);
}

TEST(FirstTest, ReduceSingle)
{
    constexpr auto a = All;

    constexpr Row row{one, a, two, a, a, a, a, a, a};

    constexpr auto b = Square(All.to_ullong() - one.to_ullong() - two.to_ullong());

    constexpr auto res = ReduceSingle(row);
    constexpr Row ans{one, b, two, b, b, b, b, b, b};

    EXPECT_EQ(res, ans);
}

TEST(FirstTest, ReducePair)
{
    constexpr auto a = All;
    constexpr auto oneOrTwo = (one | two);
    constexpr Row row{oneOrTwo, a, oneOrTwo, a, a, a, a, a, a};

    constexpr auto b = Square(All.to_ullong() - one.to_ullong() - two.to_ullong());

    const auto res = ReducePair(row);
    constexpr Row ans{oneOrTwo, b, oneOrTwo, b, b, b, b, b, b};

    EXPECT_EQ(res, ans);
}

static void PrintBoard(std::ostream& os, const Board& board)
{
    for(RowIdx row = 0; row < NumRows; ++row)
    {
        os << '|';
        for(ColIdx col = 0; col < NumCols; ++col)
        {
            const Square s = board.Get(row, col);
            if(s.count() == 1)
            {
                const auto val = ToValue(s);
                os << std::setfill(' ') << std::setw(2) << val << ' ';
            }
            else
                os << " . ";
        }
        os << "|\n";
    }
}

TEST(FirstTest, FullSolveBeginner)
{
    Board board{};
    board[BoardIndex(0, 0)] = ToSquare(6);
    board[BoardIndex(0, 3)] = ToSquare(1);
    board[BoardIndex(0, 8)] = ToSquare(2);
    //
    board[BoardIndex(1, 0)] = ToSquare(8);
    board[BoardIndex(1, 2)] = ToSquare(1);
    board[BoardIndex(1, 4)] = ToSquare(9);
    //
    board[BoardIndex(2, 1)] = ToSquare(7);
    board[BoardIndex(2, 2)] = ToSquare(5);
    board[BoardIndex(2, 4)] = ToSquare(8);
    board[BoardIndex(2, 5)] = ToSquare(4);
    //
    board[BoardIndex(3, 0)] = ToSquare(4);
    board[BoardIndex(3, 1)] = ToSquare(3);
    board[BoardIndex(3, 4)] = ToSquare(2);
    board[BoardIndex(3, 6)] = ToSquare(5);
    board[BoardIndex(3, 7)] = ToSquare(6);
    board[BoardIndex(3, 8)] = ToSquare(1);
    //
    board[BoardIndex(4, 0)] = ToSquare(5);
    board[BoardIndex(4, 1)] = ToSquare(1);
    board[BoardIndex(4, 2)] = ToSquare(8);
    board[BoardIndex(4, 3)] = ToSquare(7);
    board[BoardIndex(4, 6)] = ToSquare(4);
    board[BoardIndex(4, 8)] = ToSquare(9);
    //
    board[BoardIndex(5, 1)] = ToSquare(9);
    board[BoardIndex(5, 2)] = ToSquare(6);
    board[BoardIndex(5, 3)] = ToSquare(4);
    board[BoardIndex(5, 4)] = ToSquare(1);
    board[BoardIndex(5, 6)] = ToSquare(3);
    //
    board[BoardIndex(6, 4)] = ToSquare(7);
    //
    board[BoardIndex(7, 1)] = ToSquare(6);
    board[BoardIndex(7, 4)] = ToSquare(3);
    board[BoardIndex(7, 5)] = ToSquare(1);
    board[BoardIndex(7, 7)] = ToSquare(5);
    //
    board[BoardIndex(8, 0)] = ToSquare(7);
    board[BoardIndex(8, 2)] = ToSquare(2);
    board[BoardIndex(8, 3)] = ToSquare(5);
    board[BoardIndex(8, 4)] = ToSquare(4);
    board[BoardIndex(8, 6)] = ToSquare(6);
    board[BoardIndex(8, 8)] = ToSquare(3);

    PrintBoard(std::cout, board);

    EXPECT_TRUE(Verify(board));

    const auto iterateReduce = [](const Board& board) -> Board {
        Board res = board;
        while(true)
        {
            const auto board2 = Reduce(res);
            if(board2 == res)
                break;

            res = board2;
        }
        return res;
    };
    std::cout << std::endl;

    const Board reduced = iterateReduce(board);
    PrintBoard(std::cout, reduced);

    EXPECT_TRUE(Verify(reduced));

    EXPECT_TRUE(IsSolution(board, reduced));
}