#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <numeric> // For std::accumulate, etc.
#include <algorithm> // For std::sort, std::min, std::max, etc.
// Add other necessary headers as needed (e.g., <map>, <set>, <queue>)

// Function to load the input data
std::vector<std::string> loadInput(const std::string& filename) {
    std::vector<std::string> elements;
    std::ifstream file(filename);
    if (file.is_open()) {
        std::string fullContent = "";
        std::string line;
        
        // Read all lines and concatenate them
        while (std::getline(file, line)) {
            fullContent += line;
        }
        
        // Split by comma
        size_t pos = 0;
        size_t commaPos = 0;
        while ((commaPos = fullContent.find(',', pos)) != std::string::npos) {
            std::string element = fullContent.substr(pos, commaPos - pos);
            // Only add non-empty elements
            if (!element.empty()) {
                elements.push_back(element);
            }
            pos = commaPos + 1;
        }
        // Add the last element if non-empty
        std::string lastElement = fullContent.substr(pos);
        if (!lastElement.empty()) {
            elements.push_back(lastElement);
        }
        
        file.close();
    } else {
        std::cerr << "Unable to open file: " << filename << std::endl;
    }
    return elements;
}

// Function to solve Part One
long long solvePartOne(const std::vector<std::string>& input) {
    long long invalid_num = 0;
    for (const std::string& element : input) {
        if (element.empty()) continue;
        std::cout<<"element: "<<element<<std::endl;
        size_t dashPos = element.find('-');
        if (dashPos != std::string::npos && dashPos > 0) {
            std::string aStr = element.substr(0, dashPos);
            std::string bStr = element.substr(dashPos + 1);
            
            if (aStr.empty() || bStr.empty()) continue;
            
            long long a = std::stoll(aStr);
            long long b = std::stoll(bStr);
            int len1 = aStr.length()/2;
            int len2 = bStr.length()/2+1;
            if (len1 == 0)
                len1 =1;
            long long c = std::stoll(aStr.substr(0, len1));
            
            long long d = std::stoll(bStr.substr(0, len2));
            
            for(long long i=c; i<=d; i++){
                long long val = i*pow(10, std::to_string(i).length())+i;
                
                if (val >=a && val<=b) {
                    invalid_num+= val;
                    //std::cout<<"val: "<<val<<", a: "<<a<<", b: "<<b<<std::endl;
                }
                if(val>b)
                    break;
            }
        }
    }
    return invalid_num;
}
long long solvePartTwo(const std::vector<std::string>& input) {
    long long invalid_sum = 0;

    for (const std::string& element : input) {
        if (element.empty()) continue;

        size_t dashPos = element.find('-');
        if (dashPos == std::string::npos) continue;

        long long a = std::stoll(element.substr(0, dashPos));
        long long b = std::stoll(element.substr(dashPos + 1));

        for (long long x = a; x <= b; x++) {
            std::string s = std::to_string(x);
            int n = s.length();
            bool invalid = false;

            for (int j = 1; j <= n / 2 && !invalid; j++) {
                if (n % j != 0) continue;

                std::string prefix = s.substr(0, j);
                int repeats = n / j;

                std::string built;
                built.reserve(n);
                for (int k = 0; k < repeats; k++)
                    built += prefix;

                if (built == s) {
                    invalid = true;
                    invalid_sum += x;
                }
            }
        }
    }

    return invalid_sum;
}
int main() {
    // Load input for the current day
    std::string inputFilename = "input.txt"; // Or "dayX_input.txt"
    std::vector<std::string> inputData = loadInput(inputFilename);

    if (inputData.empty()) {
        return 1; // Exit if input loading failed
    }

    // Solve and print Part One
    long long partOneResult = solvePartOne(inputData);
    std::cout << "Part One: " << partOneResult << std::endl;

    // Solve and print Part Two
    long long partTwoResult = solvePartTwo(inputData);
    std::cout << "Part Two: " << partTwoResult << std::endl;

    return 0;
}