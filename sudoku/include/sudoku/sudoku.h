// sudoku.h : Include file for standard system include files,
// or project specific include files.

#pragma once

#include <array>
#include <bitset>
#include <cassert>
#include <cstdint>
#include <stdexcept>
#include <tuple>

namespace sudoku
{

using Square = std::bitset<9>;

static constexpr Square one = 0b1;
static constexpr Square two = 0b10;
static constexpr Square three = 0b100;
static constexpr Square four = 0b1000;
static constexpr Square five = 0b10000;
static constexpr Square six = 0b100000;
static constexpr Square seven = 0b1000000;
static constexpr Square eight = 0b10000000;
static constexpr Square nine = 0b100000000;

constexpr Square ToSquare(const std::uint64_t val)
{
    switch(val)
    {
    case 1:
        return one;
    case 2:
        return two;
    case 3:
        return three;
    case 4:
        return four;
    case 5:
        return five;
    case 6:
        return six;
    case 7:
        return seven;
    case 8:
        return eight;
    case 9:
        return nine;
    default:
        throw std::runtime_error("incorrect value");
    }
}

constexpr std::uint64_t ToValue(const Square square)
{
    switch(square.to_ullong())
    {
    case one.to_ullong():
        return 1;
    case two.to_ullong():
        return 2;
    case three.to_ullong():
        return 3;
    case four.to_ullong():
        return 4;
    case five.to_ullong():
        return 5;
    case six.to_ullong():
        return 6;
    case seven.to_ullong():
        return 7;
    case eight.to_ullong():
        return 8;
    case nine.to_ullong():
        return 9;
    default:
        throw std::runtime_error("incorrect value");
    }
}

static constexpr Square All = (one | two | three | four | five | six | seven | eight | nine);
static constexpr Square Even = (two | four | six | eight);
static constexpr Square Odd = (one | three | five | seven | nine);
static constexpr Square None = 0;

using RowIdx = uint64_t;
using ColIdx = uint64_t;
using BoxIdx = uint64_t;
using BoardIdx = uint64_t;

static constexpr RowIdx NumRows = 9;
static constexpr ColIdx NumCols = 9;

static constexpr RowIdx NumRowsPerBox = 3;
static constexpr ColIdx NumColsPerBox = 3;

static constexpr BoxIdx NumBoxesPerRow = 3;
static constexpr BoxIdx NumBoxesPerCol = 3;
static constexpr BoxIdx NumBoxes = NumBoxesPerRow * NumBoxesPerCol;

static constexpr BoardIdx NumSquares = NumRows * NumCols;
static constexpr uint64_t NumSquaresPerBox = NumRowsPerBox * NumColsPerBox;

using Row = std::array<Square, NumCols>;
using Col = std::array<Square, NumRows>;
using Box = std::array<Square, NumSquaresPerBox>;

constexpr BoardIdx BoardIndex(const RowIdx row, const ColIdx col)
{
    assert(row < NumRows && col < NumCols);
    return (NumCols * row) + col;
}

constexpr std::pair<RowIdx, ColIdx> BoardIdxToRowCol(const BoardIdx idx)
{
    assert(idx < NumRows * NumCols);
    const RowIdx row = idx / NumCols;
    const ColIdx col = idx - (row * NumCols);
    return {row, col};
}

constexpr BoxIdx BoxIndex(const RowIdx row, const ColIdx col)
{
    assert(row < NumRowsPerBox && col < NumColsPerBox);
    return (NumColsPerBox * row) + col;
}

constexpr std::pair<RowIdx, ColIdx> BoxIdxToRowCol(const BoxIdx idx)
{
    assert(idx < 9);
    const RowIdx row = idx / NumColsPerBox;
    const ColIdx col = idx - (row * NumColsPerBox);
    return {row, col};
}

// todo: move to tools or something
template <size_t N, class T>
constexpr std::array<T, N> make_array(const T& v)
{
    std::array<T, N> ret;
    ret.fill(v);
    return ret;
}

struct Board
{
    std::array<Square, NumSquares> data = make_array<NumSquares>(All);

    constexpr Square Get(const RowIdx row, const ColIdx col) const { return data[BoardIndex(row, col)]; }
    constexpr Square Get(const BoardIdx idx) const { return data[idx]; }
    constexpr void Set(const BoardIdx idx, const Square val) { data[idx] = val; }
    constexpr Square& operator[](const BoardIdx idx) { return data[idx]; }

    constexpr Row GetRow(const RowIdx i) const
    {
        Row row;
        for(ColIdx col = 0; col < NumCols; ++col)
            row[col] = data[BoardIndex(i, col)];
        return row;
    }

    constexpr Col GetCol(const ColIdx i) const
    {
        assert(i < NumCols);
        Col col{};
        for(RowIdx row = 0; row < NumRows; ++row)
            col[row] = data[BoardIndex(row, i)];
        return col;
    }

    constexpr Box GetBox(const BoxIdx i) const
    {
        Box box;
        const auto [boxrow, boxcol] = BoxIdxToRowCol(i);
        for(RowIdx row = 0; row < NumRowsPerBox; ++row)
        {
            for(ColIdx col = 0; col < NumColsPerBox; ++col)
            {
                const auto idx = BoardIndex((boxrow * 3) + row, (boxcol * 3) + col);
                box[BoxIndex(row, col)] = data[idx];
            }
        }
        return box;
    }

    constexpr void SetRow(const Row& row, const RowIdx i)
    {
        for(ColIdx col = 0; col < NumCols; ++col)
            data[BoardIndex(i, col)] = row[col];
    }
    constexpr void SetCol(const Col& col, const ColIdx i)
    {
        assert(i < NumCols);
        for(RowIdx row = 0; row < NumRows; ++row)
            data[BoardIndex(row, i)] = col[row];
    }
    constexpr void SetBox(const Box& box, const BoxIdx i)
    {
        // todo: fix for when number of boxes per row is not the same anymore
        // as the number of rows per box (and same for cols)

        const auto [boxrow, boxcol] = BoxIdxToRowCol(i);
        for(RowIdx row = 0; row < NumRowsPerBox; ++row)
        {
            for(ColIdx col = 0; col < NumColsPerBox; ++col)
            {
                const auto idx = BoardIndex((boxrow * 3) + row, (boxcol * 3) + col);
                data[idx] = box[BoxIndex(row, col)];
            }
        }
    }
};

inline bool operator==(const Board& left, const Board& right) { return left.data == right.data; }

// make this a template so non-9x9 sudoku can also be solved
template <uint64_t N>
constexpr std::array<Square, N> ReduceSingle(const std::array<Square, N>& arr)
{
    std::array<Square, N> res = arr;
    for(std::size_t i = 0; i < N; ++i)
    {
        if(arr[i].count() == 1)
        {
            const Square valInverted = Square{arr[i]}.flip();
            for(std::size_t j = 0; j < N; ++j)
                if(i != j)
                    res[j] = (res[j] & valInverted);
        }
    }
    return res;
}

// make this a template so non-9x9 sudoku can also be solved
template <uint64_t N>
constexpr std::array<Square, N> Reduce(const std::array<Square, N>& arr)
{
    return ReduceSingle(arr); // todo: implement full reduce
}

constexpr Board RowReduce(const Board& board)
{
    Board res{};
    for(RowIdx i = 0; i < NumRows; ++i)
        res.SetRow(Reduce(board.GetRow(i)), i);
    return res;
}

constexpr Board ColReduce(const Board& board)
{
    Board res{};
    for(ColIdx i = 0; i < NumCols; ++i)
        res.SetCol(Reduce(board.GetCol(i)), i);
    return res;
}

constexpr Board BoxReduce(const Board& board)
{
    Board res{};
    for(BoxIdx i = 0; i < NumBoxes; ++i)
        res.SetBox(Reduce(board.GetBox(i)), i);
    return res;
}

constexpr Board Reduce(const Board& board)
{
    const Board rowReduced = RowReduce(board);
    const Board colReduced = ColReduce(rowReduced);
    return BoxReduce(colReduced);
}

} // namespace sudoku
