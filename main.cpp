#include <iostream>
#include <string>

#include "task.h"

int main() {
    try {
        task::Values values{};
        if (task::askInputSource() == 1) {
            std::cout << "Path to the input file: ";
            std::string path;
            std::getline(std::cin, path);
            values = task::readValuesFromFile(path);
        } else {
            values = task::askValues();
        }

        task::validateValues(values);

        task::printToConsole(values);

        if (task::askSaveResultToFile()) {
            task::saveToFile(values);
            std::cout << "Result saved to `" << task::RESULT_FILE << "`" << std::endl;
        }
    } catch (const task::InvalidInputError& error) {
        std::cout << error.what() << std::endl;
        return 1;
    } catch (const task::InvalidValueOfLoopIterationsError& error) {
        std::cout << error.what() << std::endl;
        return 1;
    } catch (const task::InvalidValueOfStartEndError& error) {
        std::cout << error.what() << std::endl;
        return 1;
    } catch (const task::InvalidValueOfStepError& error) {
        std::cout << error.what() << std::endl;
        return 1;
    }
    return 0;
}
