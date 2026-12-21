#include "ConstantGenerator.h"
#include "Exercise.h"
#include "IStreamGenerator.h"
#include "Matrix.h"
#include "RandomGenerator.h"
#include "Task1.h"
#include "Task2.h"
#include "ZeroGenerator.h"

#include <gtest/gtest.h>

#include <climits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

using namespace miit::algebra;

static_assert(std::is_abstract_v<Generator>);
static_assert(std::is_abstract_v<Exercise>);
static_assert(std::is_base_of_v<Generator, RandomGenerator>);
static_assert(std::is_base_of_v<Generator, IStreamGenerator>);
static_assert(std::is_base_of_v<Generator, ZeroGenerator>);
static_assert(std::is_base_of_v<Generator, ConstantGenerator>);
static_assert(std::is_base_of_v<Exercise, Task1>);
static_assert(std::is_base_of_v<Exercise, Task2>);

TEST(MatrixTests, DefaultConstructorAndIndexing) {
    const Matrix<int> empty{};
    EXPECT_EQ(empty.rows(), 0U);
    EXPECT_EQ(empty.columns(), 0U);

    Matrix<int> matrix{2, 2, 7};
    EXPECT_EQ(matrix.size(), 4U);
    matrix(0, 1) = 9;
    EXPECT_EQ(matrix[1], 9);
    EXPECT_THROW(matrix(2, 0), std::out_of_range);
    EXPECT_EQ(matrix.toString(), "7 9\n7 7");
}

TEST(MatrixTests, CopyAndMoveKeepValues) {
    Matrix<int> original{2, 2, 4};
    original(0, 1) = 7;
    Matrix<int> copy{original};
    copy(0, 1) = 9;
    EXPECT_EQ(original(0, 1), 7);

    Matrix<int> assigned{};
    assigned = original;
    EXPECT_EQ(assigned.toString(), "4 7\n4 4");
    Matrix<int> moved{std::move(copy)};
    EXPECT_EQ(copy.rows(), 0U);
    EXPECT_EQ(moved(0, 1), 9);
    assigned = std::move(moved);
    EXPECT_EQ(assigned(0, 1), 9);
}

TEST(MatrixTests, ShiftOperatorsAddAndRemoveRows) {
    Matrix<int> matrix{};
    matrix << std::vector<int>{1, 2} << std::vector<int>{3, 4};
    EXPECT_EQ(matrix.toString(), "1 2\n3 4");

    std::vector<int> row{};
    matrix >> row;
    EXPECT_EQ(row, (std::vector<int>{3, 4}));
    EXPECT_EQ(matrix.toString(), "1 2");
    EXPECT_THROW((matrix << std::vector<int>{5}), std::invalid_argument);
    matrix >> row;
    EXPECT_THROW((matrix >> row), std::out_of_range);
}

TEST(GeneratorTests, FourWaysToFill) {
    Matrix<int> matrix{2, 2};
    const ZeroGenerator zero{};
    const ConstantGenerator constant{13};
    matrix.fill(constant);
    EXPECT_EQ(matrix.toString(), "13 13\n13 13");
    matrix.fill(zero);
    EXPECT_EQ(matrix.toString(), "0 0\n0 0");

    const RandomGenerator random{-2, 3};
    for (int i = 0; i < 100; ++i) {
        const int value = random.generate();
        EXPECT_GE(value, -2);
        EXPECT_LE(value, 3);
    }
    EXPECT_THROW(RandomGenerator(3, 2), std::invalid_argument);

    std::istringstream input{"5 -7 2 0"};
    const IStreamGenerator keyboard{input};
    matrix.fill(keyboard);
    EXPECT_EQ(matrix.toString(), "5 -7\n2 0");
}

TEST(ExerciseTests, Task1ReplacesFirstMinimumByAbsoluteValue) {
    std::istringstream input{"-3 5 -2 -1 -5 -4 1 7 6"};
    const IStreamGenerator generator{input};
    Task1 task{3, 3, generator};
    task.solve();
    EXPECT_EQ(task.matrix().toString(), "-3 0 0\n0 -5 -4\n1 7 6");
}

TEST(ExerciseTests, Task1HandlesSmallestInt) {
    std::istringstream input{std::to_string(INT_MIN) + " -1"};
    const IStreamGenerator generator{input};
    Task1 task{2, 1, generator};
    task.solve();
    EXPECT_EQ(task.matrix()(0, 0), INT_MIN);
    EXPECT_EQ(task.matrix()(1, 0), 0);
}

TEST(ExerciseTests, Task2RemovesColumnsAndKeepsOrder) {
    std::istringstream input{"5 1 2 7 8 9 3 4 2"};
    const IStreamGenerator generator{input};
    Task2 task{3, 3, generator};
    task.solve();
    EXPECT_EQ(task.matrix().columns(), 2U);
    EXPECT_EQ(task.matrix().toString(), "1 2\n8 9\n4 2");
}

TEST(ExerciseTests, Task2CanRemoveEveryColumn) {
    std::istringstream input{"3 4 1 2"};
    const IStreamGenerator generator{input};
    Task2 task{2, 2, generator};
    task.solve();
    EXPECT_EQ(task.matrix().rows(), 2U);
    EXPECT_EQ(task.matrix().columns(), 0U);
}
