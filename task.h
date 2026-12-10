#ifndef TASK_H
#define TASK_H

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace task {

struct InvalidInputError : std::runtime_error {
    using std::runtime_error::runtime_error;
};
struct InvalidValueOfLoopIterationsError : std::runtime_error {
    using std::runtime_error::runtime_error;
};
struct InvalidValueOfStartEndError : std::runtime_error {
    using std::runtime_error::runtime_error;
};
struct InvalidValueOfStepError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

const std::string RESULT_FILE = "calculation_result.txt";

struct Values {
    double start;
    double end;
    double step;
    int loopIterations;
};

double calculate(double x, int n);
std::vector<double> frange(double start, double end, double step);
std::string formatRow(double x, double y);
void printToConsole(const Values& values, std::ostream& out = std::cout);
void saveToFile(const Values& values, const std::string& path = RESULT_FILE);

Values checkValidInput(const std::string& start, const std::string& end,
                       const std::string& step, const std::string& loopIterations);
Values askValues();
Values readValuesFromFile(const std::string& path);
void validateValues(const Values& values);
int askInputSource();
bool askSaveResultToFile();

}  // namespace task

#endif  // TASK_H
