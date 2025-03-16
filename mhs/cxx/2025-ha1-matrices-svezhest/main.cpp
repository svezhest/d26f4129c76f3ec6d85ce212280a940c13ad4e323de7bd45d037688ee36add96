#include "matrices.hpp"
#include <iostream>
#include <string>

bool isOperation(const std::string &arg) {
    return arg == "--add" || arg == "--mult";
}

int main(int argc, char **argv) {
    if (argc < 2) {
        std::cerr << "Error: No input files provided.\n";
        return 1;
    }

    Matrix result;
    if (!readMatrixFromFile(argv[1], result)) {
        return 1;
    }

    for (int i = 2; i < argc; i += 2) {
        if (i + 1 >= argc) {
            std::cerr << "Error: Expected operation followed by matrix file.\n";
            return 1;
        }

        std::string opStr(argv[i]);
        std::string nextFilename(argv[i + 1]);

        if (!isOperation(opStr)) {
            std::cerr << "Error: Unknown operation '" << opStr << "'\n";
            return 1;
        }

        Matrix nextMatrix;
        if (!readMatrixFromFile(nextFilename.c_str(), nextMatrix)) {
            std::cerr << "Error while reading file '" << nextFilename << "'\n";
            return 1;
        }

        Matrix newResult;
        bool success = false;
        if (opStr == "--add") {
            success = addMatrices(result, nextMatrix, newResult);
        } else if (opStr == "--mult") {
            success = multiplyMatrices(result, nextMatrix, newResult);
        }

        if (!success) {
            std::cerr << "Error during matrix operation.\n";
            return 1;
        }

        result = std::move(newResult);
    }

    printMatrix(result);
    return 0;
}
