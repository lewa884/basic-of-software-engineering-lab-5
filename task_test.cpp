#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <cstdio>
#include <fstream>
#include <string>

#include "task.h"

TEST_CASE("calculate_xLessOrEqualZero_returnsZero") {
    CHECK(task::calculate(-5, 3) == doctest::Approx(0));   // factor i = 0 gives 0
    CHECK(task::calculate(0, 4) == doctest::Approx(0));    // boundary x = 0
}

TEST_CASE("calculate_onlySkippedTerm_returnsZero") {
    CHECK(task::calculate(0.5, 1) == doctest::Approx(0));  // only pair (0, 0)
}

TEST_CASE("calculate_x2n2_returns5") {
    CHECK(task::calculate(2, 2) == doctest::Approx(5));    // 2/1 + 2/1 + 2/2
}

TEST_CASE("calculate_x1n3_returns53Over12") {
    CHECK(task::calculate(1, 3) == doctest::Approx(53.0 / 12));
}

TEST_CASE("frange_0to1step025_returnsFiveValues") {
    std::vector<double> values = task::frange(0, 1, 0.25);
    REQUIRE(values.size() == 5);
    CHECK(values[1] == doctest::Approx(0.25));
    CHECK(values[4] == doctest::Approx(1));
}

TEST_CASE("frange_startEqualEnd_returnsOneValue") {
    CHECK(task::frange(2, 2, 1).size() == 1);
}

TEST_CASE("checkValidInput_numbers_returnsValues") {
    task::Values values = task::checkValidInput("1", "2.5", "0.5", "3");
    CHECK(values.start == doctest::Approx(1));
    CHECK(values.end == doctest::Approx(2.5));
    CHECK(values.step == doctest::Approx(0.5));
    CHECK(values.loopIterations == 3);
}

TEST_CASE("checkValidInput_letter_throwsInvalidInputError") {
    CHECK_THROWS_AS(task::checkValidInput("a", "2", "1", "3"), task::InvalidInputError);
}

TEST_CASE("checkValidInput_realN_throwsInvalidInputError") {
    CHECK_THROWS_AS(task::checkValidInput("1", "2", "1", "3.5"), task::InvalidInputError);
}

TEST_CASE("validateValues_nEqualZero_throwsLoopIterationsError") {
    CHECK_THROWS_AS(task::validateValues({1, 2, 1, 0}),
                    task::InvalidValueOfLoopIterationsError);
}

TEST_CASE("validateValues_startGreaterThanEnd_throwsStartEndError") {
    CHECK_THROWS_AS(task::validateValues({5, 1, 1, 3}), task::InvalidValueOfStartEndError);
}

TEST_CASE("validateValues_stepEqualZero_throwsStepError") {
    CHECK_THROWS_AS(task::validateValues({-5, 5, 0, 5}), task::InvalidValueOfStepError);
}

TEST_CASE("validateValues_correctValues_noException") {
    CHECK_NOTHROW(task::validateValues({-5, 5, 1, 3}));
}

TEST_CASE("saveToFile_twoValues_twoLines") {
    const std::string path = "test_result.txt";
    task::saveToFile({1, 2, 1, 2}, path);
    std::ifstream file(path);
    std::string first, second;
    std::getline(file, first);
    std::getline(file, second);
    file.close();
    std::remove(path.c_str());
    CHECK(first == "x = 1; y = 2.500000");
    CHECK(second == "x = 2; y = 5.000000");
}

TEST_CASE("readValuesFromFile_fourValues_returnsValues") {
    const std::string path = "test_input.txt";
    std::ofstream("test_input.txt") << "-2 2 1 3";
    task::Values values = task::readValuesFromFile(path);
    std::remove(path.c_str());
    CHECK(values.start == doctest::Approx(-2));
    CHECK(values.end == doctest::Approx(2));
    CHECK(values.loopIterations == 3);
}
