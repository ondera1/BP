#ifndef UTILITIES_H
#define UTILITIES_H

#include <vector>
#include <string>

/**
 * @brief Utility functions for string manipulation.
 * 
 * This header file contains utility functions for string manipulation.
 */
namespace Utilities {

    /**
     * @brief Parses a string into a vector of substrings using a delimiter.
     * 
     * @param input The string to be parsed.
     * @param delimiter The character used as the delimiter for parsing.
     * @return A vector containing the substrings parsed from the input string.
     */
    std::vector<std::string> parseString(const std::string input, char delimiter);

} // namespace Utilities

#endif //UTILITIES_H
