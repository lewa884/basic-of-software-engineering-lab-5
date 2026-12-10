// Variant 11.
//   y = product of (i^3 + i) for i = 0..n-1,                  if x <= 0
//   y = sum of x / (i + j) for i = 0..n-1 and j = 0..n-1,     if x > 0
// The term with i = j = 0 is skipped for x > 0 because it divides by zero.
#include "task.h"

#include <cmath>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace task {

namespace {

const char* const INPUT_ERROR =
    "Error! `start`, `end`, `step` must be numbers and `n` must be an integer.";

double parseDouble(const std::string& text) {
    std::size_t position = 0;
    double value = 0.0;
    try {
        value = std::stod(text, &position);
    } catch (const std::exception&) {
        throw InvalidInputError(INPUT_ERROR);
    }
    if (position != text.size() || !std::isfinite(value))
        throw InvalidInputError(INPUT_ERROR);
    return value;
}

int parseInt(const std::string& text) {
    std::size_t position = 0;
    int value = 0;
    try {
        value = std::stoi(text, &position);
    } catch (const std::exception&) {
        throw InvalidInputError(INPUT_ERROR);
    }
    if (position != text.size())
        throw InvalidInputError(INPUT_ERROR);
    return value;
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line))
        throw InvalidInputError("Error! Unexpected end of input.");
    return line;
}

}  // namespace

double calculate(double x, int n) {
    if (x <= 0) {
        double y = 1.0;
        for (int i = 0; i < n; i++)
            y *= static_cast<double>(i) * i * i + i;
        return y;
    }

    double y = 0.0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i + j == 0)
                continue;
            y += x / (i + j);
        }
    }
    return y;
}

std::vector<double> frange(double start, double end, double step) {
    if (step <= 0)
        throw InvalidValueOfStepError("Error! Variable `step` must be greater than 0.");
    std::vector<double> values;
    for (int k = 0; start + k * step <= end + 1e-12; k++)
        values.push_back(start + k * step);
    return values;
}

std::string formatRow(double x, double y) {
    std::ostringstream row;
    row << "x = " << std::setprecision(10) << x
        << "; y = " << std::fixed << std::setprecision(6) << y;
    return row.str();
}

void printToConsole(const Values& values, std::ostream& out) {
    for (double x : frange(values.start, values.end, values.step))
        out << formatRow(x, calculate(x, values.loopIterations)) << std::endl;
}

void saveToFile(const Values& values, const std::string& path) {
    std::ofstream file(path);
    if (!file)
        throw InvalidInputError("Error! Cannot write to the file `" + path + "`.");
    for (double x : frange(values.start, values.end, values.step))
        file << formatRow(x, calculate(x, values.loopIterations)) << "\n";
}

Values checkValidInput(const std::string& start, const std::string& end,
                       const std::string& step, const std::string& loopIterations) {
    return Values{parseDouble(start), parseDouble(end), parseDouble(step),
                  parseInt(loopIterations)};
}

Values askValues() {
    std::cout << "Please, enter number values for variables:" << std::endl;
    std::string start = readLine("start: ");
    std::string end = readLine("end: ");
    std::string step = readLine("step: ");
    std::string loopIterations = readLine("n: ");
    return checkValidInput(start, end, step, loopIterations);
}

Values readValuesFromFile(const std::string& path) {
    std::ifstream file(path);
    if (!file)
        throw InvalidInputError("Error! Cannot open the file `" + path + "`.");
    std::vector<std::string> parts;
    std::string part;
    while (file >> part)
        parts.push_back(part);
    if (parts.size() != 4)
        throw InvalidInputError(
            "Error! The file must contain exactly 4 values: start end step n.");
    return checkValidInput(parts[0], parts[1], parts[2], parts[3]);
}

void validateValues(const Values& values) {
    if (values.loopIterations < 1)
        throw InvalidValueOfLoopIterationsError(
            "Error! Number of loop iterations `n` must be 1 or greater.");

    if (values.start > values.end)
        throw InvalidValueOfStartEndError(
            "Error! Variable `start` must not be greater than `end`.");

    // Good code
    // if (values.step <= 0)
    // Bad code
    if (values.step < 0)
        throw InvalidValueOfStepError("Error! Variable `step` must be greater than 0.");
}

int askInputSource() {
    std::string answer = readLine(
        "Input data from keyboard or from file? Type: `0` - keyboard, `1` - file: ");
    if (answer != "0" && answer != "1")
        throw InvalidInputError("Error! Type `0` or `1` to choose the input source.");
    return answer == "1" ? 1 : 0;
}

bool askSaveResultToFile() {
    std::string answer =
        readLine("Do you want to save result to file? Type: `0` - No, `1` - Yes: ");
    if (answer == "0")
        return false;
    if (answer == "1")
        return true;
    throw InvalidInputError("Error! Type `0` or `1` for save result to file.");
}

}  // namespace task
