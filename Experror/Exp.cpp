/***********************************
* Автор: Прохоров В.В.             *
* Название: Исключения             *
* Вариант: 22                      *
***********************************/

#include <iostream>
#include <fstream>
#include <stdexcept>
#include <string>

using namespace std;

const int minTemp = -60;
const int maxTemp = 60;
const int minDays = 1;
const int maxDays = 100;

int parseInteger(const string& text) {
    if (text.empty()) {
        throw invalid_argument("Empty string instead of a number");
    }

    size_t pos = 0;
    while (pos < text.size() && text[pos] == ' ') {
        ++pos;
    }

    if (pos == text.size()) {
        throw invalid_argument("String contains only spaces");
    }

    size_t used = 0;
    int value;
    try {
        value = stoi(text.substr(pos), &used);
    }
    catch (const invalid_argument&) {
        throw invalid_argument("Invalid number format: \"" + text + "\"");
    }
    catch (const out_of_range&) {
        throw invalid_argument("Number is out of int range: \"" + text + "\"");
    }

    if (pos + used != text.size()) {
        throw invalid_argument("Extra characters after the number: \"" + text + "\"");
    }

    return value;
}

int checkTemperature(int temperature, int lineNumber) {
    if (temperature < minTemp || temperature > maxTemp) {
        throw out_of_range(
            "Line " + to_string(lineNumber) +
            ": temperature " + to_string(temperature) +
            " is out of range [" + to_string(minTemp) + "; " +
            to_string(maxTemp) + "]");
    }
    return temperature;
}

void readTemperatures(const string& fileName, int& temperature, int& frostDays) {
    ifstream file(fileName);

    if (!file.is_open()) {
        throw runtime_error("Failed to open file: " + fileName);
    }

    temperature = 0;
    frostDays = 0;
    int count = 0;
    string line;

    while (getline(file, line)) {
        ++count;

        if (count > maxDays) {
            throw runtime_error(
                "File contains more than " + to_string(maxDays) + " lines");
        }

        if (line.empty()) {
            throw invalid_argument(
                "Line " + to_string(count) + ": empty line");
        }

        int temp = parseInteger(line);
        checkTemperature(temp, count);

        if (count == 1) {
            temperature = temp;
        }
        else if (temp < temperature) {
            temperature = temp;
        }

        if (temp < 0) {
            ++frostDays;
        }
    }

    if (file.bad()) {
        throw runtime_error("Error reading file: " + fileName);
    }

    if (count < minDays) {
        throw runtime_error("File is empty: " + fileName);
    }
}

int main() {
    try {
        string fileName;
        if (!getline(cin, fileName) || fileName.empty()) {
            throw runtime_error("File name is not specified");
        }

        int temperature = 0;
        int frostDays = 0;

        readTemperatures(fileName, temperature, frostDays);

        cout << "Minimum temperature: " << temperature << " C\n";
        cout << "Frosty days: " << frostDays << "\n";

    }
    catch (const invalid_argument& error) {
        cerr << "Invalid number format: " << error.what() << '\n';
        return 1;
    }
    catch (const out_of_range& error) {
        cerr << "Invalid value: " << error.what() << '\n';
        return 1;
    }
    catch (const exception& error) {
        cerr << "Failed to perform operation: " << error.what() << '\n';
        return 1;
    }

    return 0;
}