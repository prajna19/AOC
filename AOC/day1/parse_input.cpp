#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <numeric> // For std::accumulate, etc.
#include <algorithm> // For std::sort, std::min, std::max, etc.
// Add other necessary headers as needed (e.g., <map>, <set>, <queue>)

// Function to load the input data
std::vector<std::string> loadInput(const std::string& filename) {
    std::vector<std::string> lines;
    std::ifstream file(filename);
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            lines.push_back(line);
        }
        file.close();
    } else {
        std::cerr << "Unable to open file: " << filename << std::endl;
    }
    return lines;
}

// Function to solve Part One
long long solvePartOne(const std::vector<std::string>& input) {
    long long result = 0;
    long long pos = 50;
    for (const std::string& line : input) {
        if(line.empty()) continue;

        char dir = line[0];
        long long num = std::stoll(line.substr(1));
        if(dir=='L'){
            pos = (pos - num + 100) % 100;
        } else if (dir=='R'){
            pos = (pos + num) % 100;
        }
        if (pos==0){
            result++;
        }
    }
    return result;
}
long long solvePartTwo(const std::vector<std::string>& input) {
    long long wraps = 0;
    long long pos = 50;
    
    for (const std::string& line : input) {
        if(line.empty()) continue;
        char dir = line[0];
        long long num = std::stoll(line.substr(1));
        
        long long start = pos;
        wraps += num/100;
        num = num%100;
        if (dir == 'R') {
            pos = (start + num);
            if (pos > 100) {
                wraps += 1;
                pos = pos % 100;
            }
            else if(pos==100)
                pos=0;
        }
        else {
            pos= (start - num);
            if (pos < 0) {
                wraps += 1;
                pos = pos + 100;
            }
            if(start ==0)
                wraps--;
            
        }
        if(pos==0)
            wraps++;
    }
    return wraps;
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